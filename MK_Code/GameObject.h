#pragma once
#include "MKInput.h"
#include "MKTime.h"
#include "CommonInclude.h"
#include "Entity.h"
#include "Transform.h"
#include "SpriteRenderer.h"

namespace MK
{
	class GameObject :public Entity
	{
	public:
		GameObject();
		~GameObject();
		virtual void Init() override;
		virtual void Update() override;
		virtual void LateUpdate() override;
		virtual void Render(HDC hdc) override;

		Transform& GetTransform() { return m_transform; }
		SpriteRenderer& GetSpriteRenderer() { return m_spriteRenderer; }

		void SetWidth(float width) { m_width = width; }
		void SetHeight(float height) { m_height = height; }

		float GetWidth() { return m_width; }
		float GetHeight() { return m_height; }

	private:
		SpriteRenderer m_spriteRenderer;
		Transform m_transform;

		float m_width;
		float m_height;
	};
}
