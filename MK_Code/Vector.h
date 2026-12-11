#pragma once
namespace MK
{
	class Vector
	{
	public:
		Vector();
		Vector(float x, float y);
		~Vector();

		void Set(float x, float y);
		float GetX() const { return m_x; }
		float GetY() const { return m_y; }
	private:
		float m_x = 0.0f; // X component of the vector
		float m_y = 0.0f; // Y component of the vector
	};
}


