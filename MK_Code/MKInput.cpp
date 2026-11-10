#include "MKInput.h"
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
		//키보드 입력 초기화 코드 작성
		mKeys.resize((int)KeyCode::End);
		for (int i = 0; i < (int)KeyCode::End; i++)
		{
			Key key = {};
			key.keyCode = (KeyCode)i;
			key.state = KeyState::None;
			key.isPressed = false;
			mKeys.push_back(key);
		}
	}
	void MKInput::Update()
	{
		//키보드 입력 업데이트 코드 작성
		for (int i = 0; i < mKeys.size(); i++)
		{
			// 키가 눌렸는지 아닌지 확인.
			if (GetAsyncKeyState(ASCII[i]) & 0x8000)
			{
				//처음 눌린 경우.
				if (!mKeys[i].isPressed)
				{
					mKeys[i].state = KeyState::Down;
				}
				// 이미 눌려있는 경우.
				else
				{
					mKeys[i].state = KeyState::Hold;
				}

				mKeys[i].isPressed = true;
			}
			else
			{
				//키가 떼어진 경우.
				if (mKeys[i].isPressed)
				{
					mKeys[i].state = KeyState::Up;
				}
				//키가 눌려있지 않았던 경우
				else
				{
					mKeys[i].state = KeyState::None;
				}

				mKeys[i].isPressed = false;
			}
		}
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
}