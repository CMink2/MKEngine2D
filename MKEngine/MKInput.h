#pragma once
#include "CommonInclude.h"
namespace MK
{
	enum class KeyState
	{
		None = 0,
		Down = 1,
		Up = 2,
		Hold = 3
	};

	enum class KeyCode 
	{
		Q, W, E, R, T, Y, U, I, O, P, 
		A, S, D, F, G, H, J, K, L, 
		Z, X, C, V, B, N, M, //영문자
		Up, Down, Left, Right, //방향키
		End
	};

	class MKInput
	{
	public:
		//키보드의 입력을 저장할 구조체.
		struct Key 
		{
			KeyCode keyCode; //키보드의 키 코드
			KeyState state; //키보드의 상태
			bool isPressed; //키보드가 눌려있는지 여부
		};
		MKInput();
		~MKInput();

		static void Init(); //키보드 입력 초기화 함수
		static void Update(); //키보드 입력 업데이트 함수

		static bool GetKeyDown(KeyCode keyCode); //키보드가 눌렸는지 여부를 반환하는 함수
		static bool GetKeyUp(KeyCode keyCode); //키보드가 떼어졌는지 여부를 반환하는 함수
		static bool GetKey(KeyCode keyCode); //키보드가 눌려있는지 여부를 반환하는 함수
		

	private:

		static std::vector<Key> mKeys; //키보드의 입력을 저장할 벡터
		static void CreateKey();
		static void UpdateKeyState(KeyCode& keyCode);
		static bool IsKeyDown(KeyCode& keyCode);
		static void UpdateKeyDown(KeyCode& keyCode);
		static void UpdateKeyUp(KeyCode& keyCode);
		static void UpdateKeys();
	};
}

