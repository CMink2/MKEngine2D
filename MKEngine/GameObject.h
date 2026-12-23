#pragma once
#include "MKInput.h"
#include "MKTime.h"
#include "CommonInclude.h"
#include "Entity.h"
#include "Transform.h"
#include "SpriteRenderer.h"
#include <type_traits>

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
		virtual void Render(Renderer& renderer) override;

        // 기존 AddComponent 함수 선언을 아래와 같이 수정
        template <typename T>
        T* AddComponent()
        {
            static_assert(std::is_base_of<Component, T>::value, "T must inherit from Component");
            T* component = new T();
            component->SetGameObject(this);
            m_components.push_back(component);
            return component;
        }

		template <typename T>
		T* GetComponent()
		{
			for (Component* comp : m_components)
			{
				// 실제 타입이 T인지 확인. 맞으면 T*, 아니면 nullptr이 나온다.
				T* result = dynamic_cast<T*>(comp);
				// 찾았으면 바로 돌려준다.
				if (result != nullptr)
				{
					return result;
				}
			}
			// 끝까지 못 찾았으면 nullptr.
			return nullptr;
		}

		void SetWidth(float width) { m_width = width; }
		void SetHeight(float height) { m_height = height; }

		float GetWidth() { return m_width; }
		float GetHeight() { return m_height; }

	private:
		//컴포넌트를 Vector로 관리.
		std::vector<Component*> m_components;

		float m_width;
		float m_height;
	};
}
