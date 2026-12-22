#include "Vector.h"

MK::Vector::Vector()
{

}

MK::Vector::Vector(float x, float y)
{
	m_x = x;
	m_y = y;
}

MK::Vector::~Vector()
{
}

void MK::Vector::Set(float x, float y)
{
	m_x = x;
	m_y = y;
}


