#include "Entity.h"

MK::Entity::Entity()
{

}

MK::Entity::~Entity()
{

}

void MK::Entity::SetName(const std::wstring& name)
{
	m_name = name;
}

void MK::Entity::Init() {}
void MK::Entity::Update() {}
void MK::Entity::LateUpdate() {}
void MK::Entity::Render(Renderer&) {}
