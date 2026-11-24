#include "Account.h"

#include "Windows.h"

extern size_t UserSize = 3;
extern size_t CurrentId = 0;
extern std::wstring CurrentStatus = std::wstring();

extern std::wstring* LoginArray = new std::wstring[UserSize]{L"Admin", L"User 1", L"User 2"};
extern std::wstring* PassArray = new std::wstring[UserSize]{L"Admin", L"User 1", L"User 2"};
extern std::wstring* StatusArray = new std::wstring[UserSize]{ L"SuperAdmin", L"Admin", L"User" };;

extern size_t* UserId = new size_t[UserSize]{ 0, 1, 2 };

void ChangeAccounts()
{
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

		if ()
		{
			break;
		}
	}
}
