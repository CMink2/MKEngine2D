// GameEngineDemo.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "GameEngineDemo.h"
#include "..//MK_Code//Application.h"

#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, //현재 윈도우의 핸들
                     _In_opt_ HINSTANCE hPrevInstance,  //이전 윈도우의 핸들
                     _In_ LPWSTR    lpCmdLine, //문자열 명령
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_GAMEENGINEDEMO, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    //애플리케이션 참조 확인.
    Application app;

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_GAMEENGINEDEMO));

    MSG msg;
       

	//메세지 기반 동작에서는 메세지가 없으면 대기한다.... GetMessage 함수는 메세지 큐에 메세지가 없으면 대기하고, 메세지가 있으면 메세지를 가져와서 msg 구조체에 넣는다.
    // 그럼... 안되는뎅 게임은 멈추면 안된다.
	// PeekMessage 함수를 사용하면 메세지가 없으면 대기하지 않고 바로 false를 반환한다. 그래서 게임은 멈추지 않고 계속 돌아간다.
    // 기본 메시지 루프입니다:
    /*while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }*/

    while (true)
    {
        //메세지가 있는 경우 메세지를 가져온다.
		//PM_REMOVE : 메시지를 제거하고 가져온다. (메세지 큐에 메세지가 남아있는 경우)
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            //종료인 경우 반복문 빠져나감.
            if (msg.message == WM_QUIT)
            {
                break;
            }

            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else 
        {
			app.test();
			//메세지가 없는 경우 게임 로직을 처리한다.
        }
    }

    return (int) msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_GAMEENGINEDEMO));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_GAMEENGINEDEMO);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 메뉴 선택을 구문 분석합니다:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;

            //네놈이 그리기 툴이구나!
			//BeginPaint 함수는 그리기 시작을 알리는 함수로, 그리기 영역을 초기화하고 HDC를 반환합니다.
            HDC hdc = BeginPaint(hWnd, &ps);

            //동적 할당으로 생성된 Brush다 그래서 반드시 사용 후에 지워줘야 한다.
			HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0)); //빨간색 브러시 생성 (배경 색)

			HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, hBrush); //브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)

			HPEN hPen = CreatePen(PS_SOLID, 5, RGB(0, 255, 0)); //초록색 펜 생성 (선 색)

			HPEN oldPen = (HPEN)SelectObject(hdc, hPen); //펜 선택 (이거 반환값이 있다. 이전 펜을 반환한다.)

            //DC란 화면에 출력에 필요한 모든 정보를 가지는 구조체이다.
            //GDI 모듈에 의해 관리된다.
			//폰트, 굵기, 색상, 펜, 브러시 등과 같은 출력에 필요한 정보들을 가지고 있다.

			Rectangle(hdc, 100, 100, 200, 200); //사각형 그리기

            SelectObject(hdc, oldBrush); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)

            SelectObject(hdc, oldPen); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
			//사용한 브러시 삭제
			DeleteObject(hBrush);

			//사용한 펜 삭제
			DeleteObject(hPen);

            Ellipse(hdc, 100, 100, 200, 200); //사각형 그리기
            // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
