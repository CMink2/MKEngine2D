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
