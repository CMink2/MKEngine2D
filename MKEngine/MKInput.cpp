#include "MKInput.h"
#include "WindowsInclude.h"
namespace MK
{
	//초기화 해주기.
	std::vector<MKInput::Key> MKInput::mKeys = {}; //키보드의 입력을 저장할 벡터

	int ASCII[(int)KeyCode::End] = {
		'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P',
		'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L',
		'Z', 'X', 'C', 'V', 'B', 'N', 'M', 
		VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT
	};

	MKInput::MKInput()
	{
		//생성자 코드 작성
	}
	MKInput::~MKInput()
	{
		//소멸자 코드 작성
	}
	void MKInput::Init()
	{
		CreateKey();
	}
	void MKInput::Update()
	{
		//키보드 입력 업데이트 코드 작성
		UpdateKeys();
	}

	bool MKInput::GetKeyDown(KeyCode keyCode)
	{
		//키보드가 눌렸는지 여부를 반환하는 코드 작성
		return mKeys[(int)keyCode].state == KeyState::Down;
	}

	bool MKInput::GetKeyUp(KeyCode keyCode)
	{
		//키보드가 떼어졌는지 여부를 반환하는 코드 작성
		return mKeys[(int)keyCode].state == KeyState::Up;
	}

	bool MKInput::GetKey(KeyCode keyCode)
	{
		//키보드가 눌려있는지 여부를 반환하는 코드 작성
		return mKeys[(int)keyCode].state == KeyState::Hold || mKeys[(int)keyCode].state == KeyState::Down;
	}

	void MKInput::CreateKey()
	{
		//키보드 입력을 저장할 구조체를 생성하는 코드 작성
		mKeys.resize((int)KeyCode::End);
		for (int i = 0; i < (int)KeyCode::End; i++)
		{
			Key key = {};
			key.keyCode = (KeyCode)i;
			key.state = KeyState::None;
			key.isPressed = false;
			mKeys[i] = key;
		}
	}

	//키보드 눌렸는지 여부를 판단하는 함수.
	bool MKInput::IsKeyDown(KeyCode& keyCode)
	{
		//키보드가 눌렸는지 여부를 반환하는 코드 작성
		return GetAsyncKeyState(ASCII[(int)keyCode]) & 0x8000;
	}

	//KeyDown 판단함수
	void MKInput::UpdateKeyDown(KeyCode& keyCode)
	{
		if(mKeys[(int)keyCode].isPressed)
		{
			mKeys[(int)keyCode].state = KeyState::Hold;
		}
		else
		{
			mKeys[(int)keyCode].state = KeyState::Down;
		}

		mKeys[(int)keyCode].isPressed = true;
	}

	//KeyUp 판단함수
	void MKInput::UpdateKeyUp(KeyCode& keyCode)
	{
		if (mKeys[(int)keyCode].isPressed)
		{
			mKeys[(int)keyCode].state = KeyState::Up;
		}
		else
		{
			mKeys[(int)keyCode].state = KeyState::None;
		}
		mKeys[(int)keyCode].isPressed = false;
	}

	//키보드 상태를 업데이트하는 함수.
	void MKInput::UpdateKeyState(KeyCode& keyCode)
	{
		if (IsKeyDown(keyCode))
		{
			UpdateKeyDown(keyCode);
		}
		else
		{
			UpdateKeyUp(keyCode);
		}
	}

	//모든 키보드 상태를 업데이트하는 함수.
	void MKInput::UpdateKeys()
	{
		for (int i = 0; i < mKeys.size(); i++)
		{
			UpdateKeyState(mKeys[i].keyCode);
		}
	}
}