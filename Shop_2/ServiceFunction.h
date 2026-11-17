#ifndef _SERVICE_FUNCTION_H_
#define _SERVICE_FUNCTION_H_

#include <string>
#include <iostream>

void GetLine(std::wstring& str);

inline void Err()
{
	std::wcout << L"Некоректный ввод" << std::endl;
}

extern bool bIsStorageCreated;

template<typename T>
void FillArray(T* array, T* staticArray, size_t size)
{
	for (size_t i = 0; i < size; ++i)
	{
		array[i] = staticArray[i];
	}
}

bool IsNumber(const std::wstring& string);

#endif // !_SERVICE_FUNCTION_H_