#include "Renderer.h"
#include "ImageDecoder.h"
#include "TextureImpl.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <map>
#include <tuple>
#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d3dcompiler.h>
#include <dwrite.h>
#include <dxgi1_2.h>
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "dxgi.lib")

using Microsoft::WRL::ComPtr;

namespace
{
	struct Vertex
	{
		float position[2];		//화면 좌표 (-1 ~ 1)
		float uv[2];
		float color[4];			//알파가 미리 곱해진 색
		float local[2];			//사각형 중심에서의 거리 (픽셀)
		float halfSize[2];		//사각형 크기의 절반 (픽셀)
	};

	constexpr UINT MaxQuads = 2048;

	//회전한 카드의 가장자리가 계단처럼 보이지 않도록, 경계 픽셀은 덮인 만큼만 칠한다.
	const char* const ShaderSource = R"(
Texture2D image : register(t0);
SamplerState imageSampler : register(s0);

struct Data
{
	float4 position : SV_POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR0;
	float2 local : TEXCOORD1;
	nointerpolation float2 halfSize : TEXCOORD2;
};

Data VS(float2 position : POSITION, float2 uv : TEXCOORD0, float4 color : COLOR0,
	float2 local : TEXCOORD1, float2 halfSize : TEXCOORD2)
{
	Data output;
	output.position = float4(position, 0.0f, 1.0f);
	output.uv = uv;
	output.color = color;
	output.local = local;
	output.halfSize = halfSize;
	return output;
}

float4 PS(Data input) : SV_TARGET
{
	float2 coverage = saturate(input.halfSize + 0.5f - abs(input.local));
	return image.Sample(imageSampler, input.uv) * input.color * (coverage.x * coverage.y);
}
)";

	DWRITE_TEXT_ALIGNMENT ToHorizontal(MK::TextAlign align)
	{
		switch (align)
		{
		case MK::TextAlign::Center: return DWRITE_TEXT_ALIGNMENT_CENTER;
		case MK::TextAlign::End: return DWRITE_TEXT_ALIGNMENT_TRAILING;
		default: return DWRITE_TEXT_ALIGNMENT_LEADING;
		}
	}

	DWRITE_PARAGRAPH_ALIGNMENT ToVertical(MK::TextAlign align)
	{
		switch (align)
		{
		case MK::TextAlign::Center: return DWRITE_PARAGRAPH_ALIGNMENT_CENTER;
		case MK::TextAlign::End: return DWRITE_PARAGRAPH_ALIGNMENT_FAR;
		default: return DWRITE_PARAGRAPH_ALIGNMENT_NEAR;
		}
	}
}

struct MK::Renderer::Impl
{
	ComPtr<ID3D11Device> device;
	ComPtr<ID3D11DeviceContext> context;
	ComPtr<IDXGISwapChain1> swapChain;
	ComPtr<ID3D11RenderTargetView> renderTarget;

	ComPtr<ID3D11VertexShader> vertexShader;
	ComPtr<ID3D11PixelShader> pixelShader;
	ComPtr<ID3D11InputLayout> inputLayout;
	ComPtr<ID3D11Buffer> vertexBuffer;
	ComPtr<ID3D11Buffer> indexBuffer;
	ComPtr<ID3D11BlendState> blendState;
	ComPtr<ID3D11RasterizerState> rasterizerState;
	ComPtr<ID3D11SamplerState> sampler;
	ComPtr<ID3D11ShaderResourceView> whiteTexture;	//단색 사각형용 1x1 흰색

	ComPtr<ID2D1DeviceContext> textContext;
	ComPtr<ID2D1Bitmap1> textTarget;
	ComPtr<ID2D1SolidColorBrush> textBrush;
	ComPtr<IDWriteFactory> writeFactory;
	std::map<std::tuple<std::wstring, float, bool>, ComPtr<IDWriteTextFormat>> textFormats;

	std::vector<Vertex> vertices;						//아직 GPU로 보내지 않은 사각형들
	ID3D11ShaderResourceView* batchTexture = nullptr;	//vertices가 쓰는 텍스처
	ComPtr<ID3D11ShaderResourceView> batchTextureOwner;	//그리기 전에 텍스처가 해제되지 않게 잡아 둔다
	UINT usedQuads = 0;									//정점 버퍼에서 이미 쓴 칸
	bool drawingText = false;
	bool deviceLost = false;

	float gameWidth = 0.0f;
	float gameHeight = 0.0f;
	D3D11_VIEWPORT viewport = {};
	float viewScale = 1.0f;		//게임 1칸이 실제 몇 픽셀인지

	bool CreateDevice();
	bool CreateSwapChain(HWND hwnd);
	bool CreatePipeline();
	bool CreateText();
	bool CreateTargets();
	ComPtr<ID3D11ShaderResourceView> CreateView(const void* pixels, UINT width, UINT height);
	IDWriteTextFormat* GetTextFormat(const TextStyle& style);

	void AddQuad(ID3D11ShaderResourceView* texture, const Rect& rect, const Placement& placement, const Color& color);
	void FlushQuads();
	void BeginText();
	void EndText();
};

bool MK::Renderer::Impl::CreateDevice()
{
	auto create = [this](D3D_DRIVER_TYPE type, UINT flags)
	{
		const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0 };
		return SUCCEEDED(D3D11CreateDevice(nullptr, type, nullptr, flags, levels, ARRAYSIZE(levels),
			D3D11_SDK_VERSION, device.ReleaseAndGetAddressOf(), nullptr, context.ReleaseAndGetAddressOf()));
	};

	//BGRA는 Direct2D가 같은 화면에 글자를 그리려면 필요하다.
	const UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#ifdef _DEBUG
	//디버그 레이어는 Windows의 '그래픽 도구'가 설치된 PC에서만 켜진다.
	if (create(D3D_DRIVER_TYPE_HARDWARE, flags | D3D11_CREATE_DEVICE_DEBUG))
	{
		return true;
	}
#endif
	//그래픽 카드를 쓸 수 없으면 CPU로 그린다.
	return create(D3D_DRIVER_TYPE_HARDWARE, flags) || create(D3D_DRIVER_TYPE_WARP, flags);
}

bool MK::Renderer::Impl::CreateSwapChain(HWND hwnd)
{
	ComPtr<IDXGIDevice1> dxgiDevice;
	ComPtr<IDXGIAdapter> adapter;
	ComPtr<IDXGIFactory2> factory;
	if (FAILED(device.As(&dxgiDevice)) || FAILED(dxgiDevice->GetAdapter(&adapter)) || FAILED(adapter->GetParent(IID_PPV_ARGS(&factory))))
	{
		return false;
	}
	//입력이 화면에 늦게 나타나지 않도록 미리 쌓아 두는 프레임을 줄인다.
	dxgiDevice->SetMaximumFrameLatency(1);

	DXGI_SWAP_CHAIN_DESC1 desc = {};	//크기 0은 창 크기를 따른다.
	desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	desc.BufferCount = 2;
	desc.Scaling = DXGI_SCALING_STRETCH;
	desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
	if (FAILED(factory->CreateSwapChainForHwnd(device.Get(), hwnd, &desc, nullptr, nullptr, &swapChain)))
	{
		return false;
	}
	//Alt+Enter로 DXGI가 마음대로 전체 화면으로 바꾸지 않게 한다.
	factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
	return true;
}

bool MK::Renderer::Impl::CreatePipeline()
{
	ComPtr<ID3DBlob> vsCode;
	ComPtr<ID3DBlob> psCode;
	const size_t length = std::strlen(ShaderSource);
	if (FAILED(D3DCompile(ShaderSource, length, "Sprite", nullptr, nullptr, "VS", "vs_4_0", 0, 0, &vsCode, nullptr))
		|| FAILED(D3DCompile(ShaderSource, length, "Sprite", nullptr, nullptr, "PS", "ps_4_0", 0, 0, &psCode, nullptr))
		|| FAILED(device->CreateVertexShader(vsCode->GetBufferPointer(), vsCode->GetBufferSize(), nullptr, &vertexShader))
		|| FAILED(device->CreatePixelShader(psCode->GetBufferPointer(), psCode->GetBufferSize(), nullptr, &pixelShader)))
	{
		return false;
	}

	const D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(Vertex, position), D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(Vertex, uv), D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(Vertex, color), D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 1, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(Vertex, local), D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 2, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(Vertex, halfSize), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	if (FAILED(device->CreateInputLayout(layout, ARRAYSIZE(layout), vsCode->GetBufferPointer(), vsCode->GetBufferSize(), &inputLayout)))
	{
		return false;
	}

	D3D11_BUFFER_DESC vertexDesc = {};
	vertexDesc.ByteWidth = MaxQuads * 4 * sizeof(Vertex);
	vertexDesc.Usage = D3D11_USAGE_DYNAMIC;
	vertexDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	//사각형 하나 = 삼각형 두 개.
	std::vector<unsigned short> indices;
	indices.reserve(MaxQuads * 6);
	for (UINT i = 0; i < MaxQuads; i++)
	{
		for (UINT corner : { 0, 1, 2, 2, 1, 3 })
		{
			indices.push_back((unsigned short)(i * 4 + corner));
		}
	}
	D3D11_BUFFER_DESC indexDesc = {};
	indexDesc.ByteWidth = (UINT)(indices.size() * sizeof(unsigned short));
	indexDesc.Usage = D3D11_USAGE_IMMUTABLE;
	indexDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	D3D11_SUBRESOURCE_DATA indexData = {};
	indexData.pSysMem = indices.data();

	D3D11_BLEND_DESC blendDesc = {};
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;	//알파를 미리 곱했으므로 ONE
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	D3D11_RASTERIZER_DESC rasterizerDesc = {};
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.DepthClipEnable = TRUE;

	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	if (FAILED(device->CreateBuffer(&vertexDesc, nullptr, &vertexBuffer))
		|| FAILED(device->CreateBuffer(&indexDesc, &indexData, &indexBuffer))
		|| FAILED(device->CreateBlendState(&blendDesc, &blendState))
		|| FAILED(device->CreateRasterizerState(&rasterizerDesc, &rasterizerState))
		|| FAILED(device->CreateSamplerState(&samplerDesc, &sampler)))
	{
		return false;
	}

	const unsigned int white = 0xFFFFFFFF;
	whiteTexture = CreateView(&white, 1, 1);
	vertices.reserve(MaxQuads * 4);
	return whiteTexture != nullptr;
}

bool MK::Renderer::Impl::CreateText()
{
	ComPtr<IDXGIDevice> dxgiDevice;
	ComPtr<ID2D1Factory1> factory;
	ComPtr<ID2D1Device> textDevice;
	if (FAILED(device.As(&dxgiDevice))
		|| FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory.GetAddressOf()))
		|| FAILED(factory->CreateDevice(dxgiDevice.Get(), &textDevice))
		|| FAILED(textDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &textContext))
		|| FAILED(textContext->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White), &textBrush))
		|| FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(writeFactory.GetAddressOf()))))
	{
		return false;
	}
	//ClearType은 회전하거나 반투명한 글자에서 색이 번져 보인다.
	textContext->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
	return true;
}

bool MK::Renderer::Impl::CreateTargets()
{
	ComPtr<ID3D11Texture2D> backBuffer;
	ComPtr<IDXGISurface> surface;
	if (FAILED(swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer)))
		|| FAILED(device->CreateRenderTargetView(backBuffer.Get(), nullptr, &renderTarget))
		|| FAILED(backBuffer.As(&surface)))
	{
		return false;
	}

	const D2D1_BITMAP_PROPERTIES1 properties = D2D1::BitmapProperties1(
		D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
		D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
	if (FAILED(textContext->CreateBitmapFromDxgiSurface(surface.Get(), &properties, &textTarget)))
	{
		return false;
	}
	textContext->SetTarget(textTarget.Get());

	//게임 화면을 창 가운데에 비율대로 맞춘다.
	D3D11_TEXTURE2D_DESC desc = {};
	backBuffer->GetDesc(&desc);
	viewScale = std::min(desc.Width / gameWidth, desc.Height / gameHeight);
	viewport.Width = gameWidth * viewScale;
	viewport.Height = gameHeight * viewScale;
	viewport.TopLeftX = std::floor((desc.Width - viewport.Width) / 2.0f);
	viewport.TopLeftY = std::floor((desc.Height - viewport.Height) / 2.0f);
	viewport.MaxDepth = 1.0f;
	return true;
}

ComPtr<ID3D11ShaderResourceView> MK::Renderer::Impl::CreateView(const void* pixels, UINT width, UINT height)
{
	//큰 그림을 작게 그려도 깨지지 않도록 축소본(밉맵)을 함께 만든다.
	D3D11_TEXTURE2D_DESC desc = {};
	desc.Width = width;
	desc.Height = height;
	desc.MipLevels = 0;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
	desc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;

	ComPtr<ID3D11Texture2D> texture;
	ComPtr<ID3D11ShaderResourceView> view;
	if (FAILED(device->CreateTexture2D(&desc, nullptr, &texture))
		|| FAILED(device->CreateShaderResourceView(texture.Get(), nullptr, &view)))
	{
		return nullptr;
	}
	context->UpdateSubresource(texture.Get(), 0, nullptr, pixels, width * 4, 0);
	context->GenerateMips(view.Get());
	return view;
}

IDWriteTextFormat* MK::Renderer::Impl::GetTextFormat(const TextStyle& style)
{
	ComPtr<IDWriteTextFormat>& format = textFormats[std::make_tuple(style.font, style.size, style.bold)];
	if (format == nullptr)
	{
		writeFactory->CreateTextFormat(style.font.c_str(), nullptr,
			style.bold ? DWRITE_FONT_WEIGHT_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
			DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, style.size, L"ko-kr", &format);
	}
	return format.Get();
}

void MK::Renderer::Impl::AddQuad(ID3D11ShaderResourceView* texture, const Rect& rect, const Placement& placement, const Color& color)
{
	const float pixelScale = placement.scale * viewScale;
	const float halfWidth = rect.width * pixelScale / 2.0f;
	const float halfHeight = rect.height * pixelScale / 2.0f;
	if (halfWidth <= 0.0f || halfHeight <= 0.0f || color.a <= 0.0f)
	{
		return;
	}

	//글자 위에 그림이 올라오면 글자부터 마무리해야 순서가 맞는다.
	EndText();
	if (texture != batchTexture || vertices.size() >= MaxQuads * 4)
	{
		FlushQuads();
		batchTexture = texture;
		batchTextureOwner = texture;
	}

	const float radian = placement.rotation * 3.14159265f / 180.0f;
	const float cosine = std::cos(radian);
	const float sine = std::sin(radian);
	const float centerX = (rect.x + rect.width / 2.0f) * pixelScale;
	const float centerY = (rect.y + rect.height / 2.0f) * pixelScale;

	for (int corner = 0; corner < 4; corner++)
	{
		const float sideX = (corner & 1) ? 1.0f : -1.0f;
		const float sideY = (corner & 2) ? 1.0f : -1.0f;
		//가장자리를 부드럽게 처리할 수 있게 반 픽셀 크게 그린다.
		const float localX = sideX * (halfWidth + 0.5f);
		const float localY = sideY * (halfHeight + 0.5f);
		const float x = centerX + localX;
		const float y = centerY + localY;
		const float pixelX = placement.position.GetX() * viewScale + x * cosine - y * sine;
		const float pixelY = placement.position.GetY() * viewScale + x * sine + y * cosine;

		Vertex vertex = {};
		vertex.position[0] = pixelX / viewport.Width * 2.0f - 1.0f;
		vertex.position[1] = 1.0f - pixelY / viewport.Height * 2.0f;
		vertex.uv[0] = 0.5f + localX / (halfWidth * 2.0f);
		vertex.uv[1] = 0.5f + localY / (halfHeight * 2.0f);
		vertex.color[0] = color.r * color.a;
		vertex.color[1] = color.g * color.a;
		vertex.color[2] = color.b * color.a;
		vertex.color[3] = color.a;
		vertex.local[0] = localX;
		vertex.local[1] = localY;
		vertex.halfSize[0] = halfWidth;
		vertex.halfSize[1] = halfHeight;
		vertices.push_back(vertex);
	}
}

void MK::Renderer::Impl::FlushQuads()
{
	if (vertices.empty())
	{
		return;
	}

	const UINT quadCount = (UINT)vertices.size() / 4;
	//GPU가 읽는 중인 칸은 건드리지 않고 뒤에 이어 쓴다. 자리가 모자라면 새 버퍼를 받는다.
	D3D11_MAP mapType = D3D11_MAP_WRITE_NO_OVERWRITE;
	if (usedQuads == 0 || usedQuads + quadCount > MaxQuads)
	{
		mapType = D3D11_MAP_WRITE_DISCARD;
		usedQuads = 0;
	}

	D3D11_MAPPED_SUBRESOURCE mapped = {};
	if (SUCCEEDED(context->Map(vertexBuffer.Get(), 0, mapType, 0, &mapped)))
	{
		std::memcpy(static_cast<Vertex*>(mapped.pData) + usedQuads * 4, vertices.data(), vertices.size() * sizeof(Vertex));
		context->Unmap(vertexBuffer.Get(), 0);

		//Direct2D와 장치를 같이 쓰므로 상태를 매번 다시 지정한다.
		const UINT stride = sizeof(Vertex);
		const UINT offset = 0;
		context->IASetInputLayout(inputLayout.Get());
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		context->IASetVertexBuffers(0, 1, vertexBuffer.GetAddressOf(), &stride, &offset);
		context->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
		context->VSSetShader(vertexShader.Get(), nullptr, 0);
		context->PSSetShader(pixelShader.Get(), nullptr, 0);
		context->PSSetShaderResources(0, 1, &batchTexture);
		context->PSSetSamplers(0, 1, sampler.GetAddressOf());
		context->RSSetState(rasterizerState.Get());
		context->RSSetViewports(1, &viewport);
		context->OMSetBlendState(blendState.Get(), nullptr, 0xFFFFFFFF);
		context->OMSetRenderTargets(1, renderTarget.GetAddressOf(), nullptr);
		context->DrawIndexed(quadCount * 6, 0, (INT)(usedQuads * 4));
		usedQuads += quadCount;
	}
	vertices.clear();
}

void MK::Renderer::Impl::BeginText()
{
	if (drawingText)
	{
		return;
	}
	//글자 아래에 깔릴 그림을 먼저 그린다.
	FlushQuads();
	textContext->BeginDraw();
	textContext->SetTransform(D2D1::Matrix3x2F::Identity());
	textContext->PushAxisAlignedClip(D2D1::RectF(viewport.TopLeftX, viewport.TopLeftY,
		viewport.TopLeftX + viewport.Width, viewport.TopLeftY + viewport.Height), D2D1_ANTIALIAS_MODE_ALIASED);
	drawingText = true;
}

void MK::Renderer::Impl::EndText()
{
	if (!drawingText)
	{
		return;
	}
	textContext->PopAxisAlignedClip();
	if (textContext->EndDraw() == D2DERR_RECREATE_TARGET)
	{
		deviceLost = true;
	}
	drawingText = false;
}

MK::Renderer::Renderer()
	: m_impl(std::make_unique<Impl>())
{
}

MK::Renderer::~Renderer() = default;

bool MK::Renderer::Init(void* windowHandle, int gameWidth, int gameHeight)
{
	m_impl->gameWidth = (float)gameWidth;
	m_impl->gameHeight = (float)gameHeight;
	return m_impl->CreateDevice()
		&& m_impl->CreateSwapChain(static_cast<HWND>(windowHandle))
		&& m_impl->CreatePipeline()
		&& m_impl->CreateText()
		&& m_impl->CreateTargets();
}

bool MK::Renderer::Resize(int windowWidth, int windowHeight)
{
	//화면을 가리키는 것을 모두 놓아야 크기를 바꿀 수 있다.
	m_impl->textContext->SetTarget(nullptr);
	m_impl->textTarget.Reset();
	m_impl->renderTarget.Reset();
	m_impl->context->ClearState();
	m_impl->context->Flush();

	return SUCCEEDED(m_impl->swapChain->ResizeBuffers(0, (UINT)windowWidth, (UINT)windowHeight, DXGI_FORMAT_UNKNOWN, 0))
		&& m_impl->CreateTargets();
}

void MK::Renderer::BeginFrame()
{
	const float black[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	m_impl->context->ClearRenderTargetView(m_impl->renderTarget.Get(), black);
}

bool MK::Renderer::EndFrame()
{
	m_impl->EndText();
	m_impl->FlushQuads();
	m_impl->batchTexture = nullptr;
	m_impl->batchTextureOwner.Reset();

	//1 = 모니터 주사율에 맞춘다.
	const HRESULT result = m_impl->swapChain->Present(1, 0);
	if (result == DXGI_STATUS_OCCLUDED)
	{
		//창이 가려지면 Present가 기다리지 않으므로 CPU를 다 쓰지 않게 쉰다.
		Sleep(10);
	}
	return SUCCEEDED(result) && !m_impl->deviceLost;
}

void MK::Renderer::DrawSprite(const Texture& texture, const Rect& rect, const Placement& placement, const Color& tint)
{
	m_impl->AddQuad(texture.m_impl->view.Get(), rect, placement, tint);
}

void MK::Renderer::DrawRect(const Rect& rect, const Placement& placement, const Color& color)
{
	m_impl->AddQuad(m_impl->whiteTexture.Get(), rect, placement, color);
}

void MK::Renderer::DrawString(const std::wstring& text, const Rect& rect, const Placement& placement, const TextStyle& style)
{
	IDWriteTextFormat* format = m_impl->GetTextFormat(style);
	if (text.empty() || format == nullptr)
	{
		return;
	}
	format->SetTextAlignment(ToHorizontal(style.horizontal));
	format->SetParagraphAlignment(ToVertical(style.vertical));

	m_impl->BeginText();
	const float scale = placement.scale * m_impl->viewScale;
	m_impl->textContext->SetTransform(
		D2D1::Matrix3x2F::Scale(scale, scale)
		* D2D1::Matrix3x2F::Rotation(placement.rotation)
		* D2D1::Matrix3x2F::Translation(
			placement.position.GetX() * m_impl->viewScale + m_impl->viewport.TopLeftX,
			placement.position.GetY() * m_impl->viewScale + m_impl->viewport.TopLeftY));
	m_impl->textBrush->SetColor(D2D1::ColorF(style.color.r, style.color.g, style.color.b, style.color.a));
	m_impl->textContext->DrawText(text.c_str(), (UINT32)text.length(), format,
		D2D1::RectF(rect.x, rect.y, rect.x + rect.width, rect.y + rect.height), m_impl->textBrush.Get());
}

std::shared_ptr<MK::Texture> MK::Renderer::CreateTexture(const std::wstring& path)
{
	DecodedImage image;
	if (!DecodeImage(path, image))
	{
		return nullptr;
	}

	std::unique_ptr<Texture::Impl> impl = std::make_unique<Texture::Impl>();
	impl->view = m_impl->CreateView(image.pixels.data(), image.width, image.height);
	if (impl->view == nullptr)
	{
		return nullptr;
	}
	//생성자가 private이라 make_shared를 쓸 수 없다.
	return std::shared_ptr<Texture>(new Texture(std::move(impl), (int)image.width, (int)image.height));
}
