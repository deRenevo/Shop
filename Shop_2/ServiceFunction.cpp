#include "ServiceFunction.h"

bool bIsStorageCreated = false;

void GetLine(std::wstring& str)
{
	std::getline(std::wcin, str, L'\n');
}
