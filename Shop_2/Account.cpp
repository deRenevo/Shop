#include "Account.h"

#include "Windows.h"
#include <cwctype>
#include <iomanip>

size_t UserSize = 3;
size_t CurrentId = 0;
std::wstring CurrentStatus = std::wstring();

std::wstring* LoginArray = new std::wstring[UserSize]{ L"Admin", L"User 1", L"User 2" };
std::wstring* PassArray = new std::wstring[UserSize]{ L"Admin", L"User 1", L"User 2" };
std::wstring* StatusArray = new std::wstring[UserSize]{ L"SuperAdmin", L"Admin", L"User" };;

size_t* UserId = new size_t[UserSize]{ 0, 1, 2 };
extern double* selesArr = new double{};
extern double* fineArr = new double{};

std::size_t MaxLogin = 12;
std::size_t MinLogin = 5;
std::size_t MaxPass = 16;
std::size_t MinPass = 8;

bool bIsSetCreated = false;

std::unordered_set<wchar_t> LoginSymbols;
std::unordered_set<wchar_t> PassSymbols;

void ShowUsers(int mode)
{
	if (mode == 0)
	{
		system("cls");

		std::wcout << L"ID\t" << std::left << std::setw(MaxLogin) << L"LЛогин\t" << std::setw(MaxPass) << L"Пароль\t" << std::setw(StatusArray[0].size() + 2) << L"Роль" << L"Продажи\t\t" << L"Штрафы\n\n";

		std::wcout << L"\n\n";
		system("pouse");
	}
}

void ChangeAccounts()
{
	if (!bIsSetCreated)
	{
		CreateSet();
	}

	std::wstring choose;

	while (true)
	{
		system("cls");

		std::wcout << L"Редактор аккаунтов\n";
		std::wcout << L"1. Создать новый акк\n";
		std::wcout << L"2. Показать всех сотрудников\n";
		std::wcout << L"3. Изменить пароль\n";
		std::wcout << L"4. Изменить уровень доступа\n";
		std::wcout << L"5. Редактировать штрафы и премии\n";
		std::wcout << L"5. Удалить акк\n";
		std::wcout << L"0. Выход\n";

		GetLine(choose);
		if (choose == L"1")
		{

		}
		else if (choose == L"2")
		{

		}
		else if (choose == L"3")
		{

		}
		else if (choose == L"4")
		{

		}
		else if (choose == L"5")
		{

		}
		else if (choose == L"6")
		{

		}
		else if (choose == L"7")
		{

		}
		else if (choose == L"0")
		{
			break;
		}
		else
		{

		}
	}
}

void CreateNewAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;

	while (true)
	{
		system("cls");

		std::wcout << "Логин или \"exit\": ";
		GetLine(chooseLogin);

		if (chooseLogin == L"exit" || chooseLogin == L"Exit")
		{
			std::wcout << L"Выход";
			Sleep(1600);
			return;
		}

		if (CheckLogin(chooseLogin))
		{
			break;
		}
	}

	while (true)
	{
		system("cls");

		std::wcout << "Логин или \"exit\": ";
		GetLine(choosePass);

		if (chooseLogin == L"exit" || choosePass == L"Exit")
		{
			std::wcout << L"Выход";
			Sleep(1600);
			return;
		}

		if (CheckLogin(choosePass))
		{
			break;
		}
	}


	std::wstring chooseSatus;
	while (true)
	{
		system("cls");

		std::wcout << "Роль или \"exit\": ";
		std::wcout << "1 - Сотркудник ";
		std::wcout << "2 - Админ \n";
		GetLine(choose);

		if (chooseLogin == L"exit" || choosePass == L"Exit")
		{
			std::wcout << L"Выход";
			Sleep(1600);
			return;
		}

		if (choose == L"1")
		{
			std::wcout << L"User";
			break;
		}
		else if (choose == L"2")
		{
			std::wcout << L"введите пароль админа";
			GetLine(choose);

			if (choose == PassArray[0])
			{
				chooseStatus = L"Admin";
			}
		}
	}

	std::wstring chooseSatus;
	while (true)
	{
		system("cls");

		std::wcout << "Логин: " << chooseLogin << std::endl;
		std::wcout << "Пароль: " << choosePass << std::endl;
		std::wcout << "Роль: " << chooseStatus << std::endl;
		std::wcout << L"Подтвердить\n 1 - Да \n 2 - Нет";

		GetLine(choose);

		if (choose == L"1")
		{
			std::wcout << L"Создание";

			for (size_t i = 0; i < 3; ++i)
			{
				Sleep(650);
				std::wcout << L": ";
			}

			Sleep(650);

			ArrPushBack(UserId, UserSize);
			ArrPushBack(LoginArray, UserSize);
			ArrPushBack(PassArray, UserSize);
			ArrPushBack(StatusArray, UserSize);
			ArrPushBack(fineArr, UserSize);
			ArrPushBack(salesArr, UserSize);
			++UserSize;

			std::wcout << L"Успешно\n";
			Sleep(1500);
			break;
		}
		else if (choose == L"2")
		{
			std::wcout << L"Отмена";
			Sleep(1600);
			break;
		}
		else
		{
			Err();
		}
	}
}

bool CheckLogin(const std::wstring& string)
{
	if (string.size() < MinLogin || string.size() > MaxLogin)
	{
		std::wcout << "Ошибка длинны\n";

		Sleep(1500);
		return false;
	}

	if (!IsNotSame(string, LoginArray, UserSize))
	{
		std::wcout << L"Такой пользователь уже есть\n";
		Sleep(150);
		return false;
	}
	int count = 0;
	for (size_t i = 0; i < string.size(); ++i)
	{
		if (!LoginSymbols.count(string[i]))
		{
			std::wcout << L"Некорректные символы\n";
			Sleep(1500);
			return false;
		}

		if (!std::iswdigit(string[i]) && count < 5)
		{
			++count;
		}
	}

	if (count >= 4)
	{
		return true;
	}
	else
	{
		std::wcout << L"Тут что то должно быть\n";
		Sleep(1500);
		return false;
	}
}

bool CheckPass(const std::wstring& string)
{
	if (string.size() < MaxPass || string.size() > MaxPass)
	{
		std::wcout << "Ошибка длинны\n";

		Sleep(1500);
		return false;
	}

	int symbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;
	for (size_t i = 0; i < string.size(); ++i)
	{
		if (!LoginSymbols.count(string[i]))
		{
			std::wcout << L"Некорректные символы\n";
			Sleep(1500);
			return false;
		}

		if (!std::iswdigit(string[i]) && numberCount < 2)
		{
			++numberCount;
		}
		else if (string[i] >= L'A' and string[i <= L'Z'] && letterCapCount < 1)
		{
			++letterCapCount;
		}
		else if (string[i] >= L'a' and string[i <= L'z'] && letterCount < 4)
		{
			++letterCount;
		}
		else
		{
			++symbolCount;
		}
	}


	if (symbolCount > 0 && letterCount > 3 && letterCapCount > 0 && numberCount > 0)
	{
		return true;
	}

	wprintf(L"Некорректный пароль\n");
	wprintf(L"Усложните символы \n");
	return false;
}

void CreateSet()
{
	for (wchar_t i = L'0'; i <= L'9'; ++i)
	{
		LoginSymbols.insert(i);
	}

	for (wchar_t i = L'A'; i <= L'Z'; ++i)
	{
		LoginSymbols.insert(i);
	}

	for (wchar_t i = L'a'; i <= L'z'; ++i)
	{
		LoginSymbols.insert(i);
	}

	for (wchar_t i = L'!'; i <= L'~'; ++i)
	{
		LoginSymbols.insert(i);
	}

	bIsSetCreated = true;
}
