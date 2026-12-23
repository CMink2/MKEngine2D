#include "ImageDecoder.h"
#include "WindowsInclude.h"
#include <wincodec.h>
#include <wrl/client.h>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")

using Microsoft::WRL::ComPtr;

bool MK::DecodeImage(const std::wstring& path, DecodedImage& result)
{
	ComPtr<IWICImagingFactory> factory;
	ComPtr<IWICBitmapDecoder> decoder;
	ComPtr<IWICBitmapFrameDecode> frame;
	ComPtr<IWICFormatConverter> converter;

	if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory)))
		|| FAILED(factory->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder))
		|| FAILED(decoder->GetFrame(0, &frame))
		|| FAILED(factory->CreateFormatConverter(&converter))
		//투명한 가장자리에 엉뚱한 색이 번지지 않도록 알파를 미리 곱한 형식으로 바꾼다.
		|| FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom)))
	{
		return false;
	}

	UINT width = 0;
	UINT height = 0;
	//D3D11 텍스처의 최대 크기는 한 변 16384.
	if (FAILED(converter->GetSize(&width, &height)) || width == 0 || height == 0 || width > 16384 || height > 16384)
	{
		return false;
	}

	const UINT stride = width * 4;
	result.pixels.resize((size_t)stride * height);
	if (FAILED(converter->CopyPixels(nullptr, stride, (UINT)result.pixels.size(), result.pixels.data())))
	{
		return false;
	}

	result.width = width;
	result.height = height;
	return true;
}
