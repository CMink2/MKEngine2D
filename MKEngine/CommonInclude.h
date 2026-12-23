//공용으로 사용되는 Include들 정리한 헤더파일.
#pragma once
#include <Windows.h>
#include <memory> // std::unique_ptr 추가
#include <vector>
#include <string> // std::wstring, std::to_wstring 추가

// png 그리기 추가.
#include <gdiplus.h>
//라이브러리 추가
#pragma comment(lib, "gdiplus.lib")