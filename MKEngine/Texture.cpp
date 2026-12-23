#include "TextureImpl.h"

MK::Texture::Texture(std::unique_ptr<Impl> impl, int width, int height)
	: m_impl(std::move(impl)), m_width(width), m_height(height)
{
}

MK::Texture::~Texture() = default;
