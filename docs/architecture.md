# 구조

첫 게임은 로그라이크 카드 게임이다. 엔진은 다른 게임에도 쓸 수 있게 게임을 모르는 상태로 유지한다.

## 프로젝트

| 폴더 | 종류 | 내용 |
|---|---|---|
| `MKEngine/` | 정적 라이브러리 | 루프, 입력, 시간, Scene, GameObject, Component, 그리기 |
| `CardGame/` | 실행 파일 | 창 생성, 게임의 Scene과 오브젝트, 이미지 |

의존 방향은 `CardGame → MKEngine` 하나뿐이다. 엔진은 게임 파일을 include하지 않는다.
게임은 엔진 헤더를 `#include "MKEngine/Scene.h"`처럼 폴더 이름까지 적는다.

## 시작과 종료 순서

1. `Application::Init`: COM, 렌더러, 시간, 입력을 준비한다. 실패하면 false.
2. `LoadScene` (게임): `SceneManager::CreateScene`으로 Scene을 등록한다. 생성자에서 이미지를 읽으므로 1번 다음이어야 한다.
3. `SceneManager::Start(첫 Scene 이름)`: 모든 Scene을 Init하고 첫 Scene으로 들어간다.
4. 메시지가 없을 때마다 `Application::Run`을 부른다.
5. `Application::Release`: Scene, 텍스처 목록, 렌더러 순으로 해제한다.

## 그리기

- 그림은 Direct3D 11, 글자는 Direct2D/DirectWrite로 같은 화면에 그린다. 부른 순서대로 위에 쌓인다.
- 좌표는 창 크기와 상관없이 게임 해상도(1600x900) 기준이다. 비율이 다르면 남는 곳은 검게 둔다.
- 오브젝트는 `Render(Renderer&)`에서 `DrawSprite`, `DrawRect`, `DrawString`을 부른다.
  `Rect`는 오브젝트 기준 좌표, `Placement`는 위치·회전·크기다. 같은 `Placement`로 그리면 한 덩어리로 움직인다.
- 같은 텍스처를 이어서 그리면 한 번에 묶인다. 그림과 글자를 번갈아 그리면 묶음이 끊긴다.
- 이미지는 `TextureManager::Load`로 불러온다. 같은 경로는 한 장만 올려 함께 쓴다.
- `windows.h`와 DirectX 헤더는 `.cpp`와 내부 전용 헤더(`WindowsInclude.h`, `TextureImpl.h`)에만 넣는다.

## 새 Scene 추가

1. `CardGame/`에 `Scene`을 상속한 클래스를 만든다.
2. `CardGame/SceneLoader.cpp`의 `LoadScene`에 등록한다.

이미지 경로는 작업 폴더(`CardGame/`) 기준이다. Visual Studio에서 실행하면 자동으로 맞는다.

## 남은 분리 작업

- `LayerType`의 `Player`, `Monster`는 게임 개념인데 아직 엔진(`Layer.h`)에 있다.
