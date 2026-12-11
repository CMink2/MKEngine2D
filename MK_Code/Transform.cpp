#include "Transform.h"

MK::Transform::Transform()
{
}

MK::Transform::~Transform()
{
}

void MK::Transform::SetPosition(float x, float y)
{
	m_position.Set(x, y);
}

void MK::Transform::Init()
{
	m_position = Vector(0.0f, 0.0f);
}
