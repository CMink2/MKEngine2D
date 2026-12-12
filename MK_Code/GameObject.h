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

	private:
		SpriteRenderer m_spriteRenderer;
		Transform m_transform;
	};
}
