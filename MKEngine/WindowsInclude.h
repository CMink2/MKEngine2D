//엔진 내부 .cpp 전용. 공개 헤더에서 include하면 windows.h가 게임까지 새어 나간다.
#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
