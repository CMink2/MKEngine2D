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

1. `Application::Init`: GDI+, 백버퍼, 시간, 입력을 준비한다.
2. `LoadScene` (게임): `SceneManager::CreateScene`으로 Scene을 등록한다. 생성자에서 이미지를 읽으므로 1번 다음이어야 한다.
3. `SceneManager::Start(첫 Scene 이름)`: 모든 Scene을 Init하고 첫 Scene으로 들어간다.
4. 메시지가 없을 때마다 `Application::Run`을 부른다.
5. `Application::Release`: Scene을 모두 해제한 뒤 GDI+를 종료한다.

## 새 Scene 추가

1. `CardGame/`에 `Scene`을 상속한 클래스를 만든다.
2. `CardGame/SceneLoader.cpp`의 `LoadScene`에 등록한다.

이미지 경로는 작업 폴더(`CardGame/`) 기준이다. Visual Studio에서 실행하면 자동으로 맞는다.

## 남은 분리 작업

- `LayerType`의 `Player`, `Monster`는 게임 개념인데 아직 엔진(`Layer.h`)에 있다.
- `HDC`, `HWND`가 엔진 공개 헤더에 드러나 있다. DirectX 렌더러로 바꿀 때 함께 숨긴다.
