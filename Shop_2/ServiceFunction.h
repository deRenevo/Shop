#ifndef _SERVICE_FUNCTION_H_
#define _SERVICE_FUNCTION_H_

#include <string>
#include <iostream>
#include <unordered_set>

template<typename T>
void FillArray(T* array, T* staticArray, size_t size)
{
	for (size_t i = 0; i < size; ++i)
	{
		array[i] = staticArray[i];
	}
}

template<typename T>
void ArrPushBack(T*& arr, size_t size)
{
	++size;
	T* newArr = new T[size];

	for (size_t i = 0; i < (size - 1); ++i)
	{
		newArr[i] = arr[i];
	}

	std::swap(newArr, arr);
	delete[] newArr;
}

template<typename T>
void ArrayDeleteByIndex(T*& arr, size_t size, size_t index)
{
	--size;
	T* newArr = new T[size];

	for (size_t i = 0, j = 0; i < size; ++i, ++j)
	{
		if (j == index)
		{
			++j;
		}

		newArr[i] = arr[j];
	}

	std::swap(newArr, arr);
	delete[] newArr;
}


void GetLine(std::wstring& str);

inline void Err()
{
	std::wcout << L"Некоректный ввод" << std::endl;
}

extern bool bIsStorageCreated;

bool IsNumber(const std::wstring& string);
bool IsNotSame(const std::wstring& chooseString, std::wstring* nameArray, size_t size);
int IsNotSame(const int& id, std::size_t* idCkeckArray, std::size_t size);

#endif // !_SERVICE_FUNCTION_H_