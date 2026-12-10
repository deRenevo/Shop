#include "ServiceFunction.h"
#include <Windows.h>
#include <cwctype>

bool bIsStorageCreated = false;

void GetLine(std::wstring& str)
{
	std::getline(std::wcin, str, L'\n');
}

bool IsNumber(const std::wstring& string)
{
	if (string.size() <= 0 || string.size() >= 10)
	{
		std::wcout << L"Ошибка длины\n";
		Sleep(1500);
		return false;
	}


	for (size_t i = 0; i < string.size(); ++i)
	{
		if (!std::iswdigit(string[i]))
		{
			std::wcout << L"Некоректно введненные данные\n\n\n";
			Sleep(1500);
			return false;
		}
	}

	return true;
}

bool IsNotSame(const std::wstring& string, std::wstring* nameArray, size_t size)
{
	for (size_t i = 0; i < size; ++i)
	{
		if (string == nameArray[i])
		{
			return false;
		}
	}

	return true;
}

int IsNotSame(const int& id, std::size_t* idCkeckArray, std::size_t size)
{

	for (size_t i = 0; i < size; ++i)
	{
		if (id == idCkeckArray[i] - 1)
		{
			return i;
		}
	}

	return -1;
}
