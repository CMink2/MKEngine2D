//엔진 내부 전용.
#pragma once
#include "WindowsInclude.h"
#include "Texture.h"
#include <d3d11.h>
#include <wrl/client.h>

struct MK::Texture::Impl
{
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> view;
};
