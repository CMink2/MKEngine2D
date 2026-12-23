#include "ErrorMessage.h"
#include "WindowsInclude.h"

void MK::ShowError(const std::wstring& message, const std::wstring& title)
{
	MessageBoxW(nullptr, message.c_str(), title.c_str(), MB_OK | MB_ICONERROR);
}
