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
double* salesArr = new double[] {0, 0, 0};
double* fineArr = new double[] {0, 0, 0};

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

		for (size_t i = 0; i < UserSize; ++i)
		{
			std::wcout << UserId[i] << L"\t" << std::left << std::setw(MaxLogin) << LoginArray[i] << L"\t" << std::setw(MaxPass) << PassArray[i] << L"\t" <<
				std::setw(StatusArray[0].size() + 2) << StatusArray[i] << L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] << L"\t\t" << fineArr[i] << L"\n";
		}

		std::wstring string;
		GetLine(string);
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
			CreateNewAccount();
		}
		else if (choose == L"2")
		{
			ShowUsers();
		}
		else if (choose == L"3")
		{
			ChangePass();
		}
		else if (choose == L"4")
		{
			ChangeStatus();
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

void ChangePass()
{
	std::wstring chooseId, choose, currectPass, veryfyPass, newPass;
	int id = 0;
	while (true)
	{
		if (CurrentStatus == L"SuperAdmin")
		{
			ShowUsers();
		}
		else if (CurrentStatus == L"Admin")
		{
			ShowUsers(1);
		}
		else
		{
			std::wcerr << L"Error\n\n\n\n";
		}

		std::wcout << L"Введите id пользователя или exit\n";
		GetLine(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			wprintf(L"Выход\n");
			Sleep(1500);
			return;
		}

		if (CurrentStatus == L"SuperAdmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);

			if (id < 0 || id > UserSize - 1)
			{
				Err();
				continue;
			}
		}
		else if (CurrentStatus == L"Admin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);

			if (id < 1 || id > UserSize - 1)
			{
				Err();
				continue;
			}
		}
		else
		{
			continue;
		}

		system("cls");
		std::wcout << L"Страый проль\n";
		GetLine(currectPass);
		std::wcout << L"Новый проль\n";
		GetLine(newPass);
		std::wcout << L"Повторите\n";
		GetLine(veryfyPass);

		if (currectPass == PassArray[id] && veryfyPass == newPass)
		{
			while (true)
			{
				system("cls");

				std::wcout << PassArray[id] << L"---->" << newPass << std::endl;
				std::wcout << L"Подтвердите\n1-да\n2-нет\n";
				GetLine(choose);

				if (choose == L"1")
				{
					PassArray[id] = newPass;
					std::wcout << L"Успешно\n";
					Sleep(1500);
					break;

				}
				else if (choose == L"2")
				{
					std::wcout << L"Завершение\n";
					break;
				}
				else
				{
					Err();
					continue;
				}
			}
			break;
		}

	}
}

void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	int id;

	while (true)
	{
		if (CurrentStatus != L"SuperAdmin")
		{
			wprintf(L"Ошибка статуса");
			Sleep(1200);
			return;
		}

		ShowUsers(1);

		wprintf(L"ВВедите ID или exit");
		GetLine(chooseId);

		if (chooseId == L"Exit" || chooseId == L"exit")
		{
			break;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);

			while (true)
			{
				system("cls");
				std::wcout << L"Ведите роль\n1-Стортудник\n2-Админ\n";
				GetLine(choose);

				if (choose == L"1")
				{
					chooseStatus = L"Стортудник";
				}
				else if (choose == L"2")
				{
					chooseStatus = L"Админ";
				}
				else
				{
					Err();
				}
			}

			while (true)
			{
				system("cls");

				std::wcout << StatusArray[id] << L"---->" << chooseStatus;
				std::wcout << L"Подтвердите\n1-да\n2-нет\n";
				GetLine(choose);

				if (choose == L"1")
				{
					StatusArray[id] = chooseStatus;
					std::wcout << L"Успешно\n";
					Sleep(1500);
					break;

				}
				else if (choose == L"2")
				{
					std::wcout << L"Завершение\n";
					break;
				}
				else
				{
					Err();
					continue;
				}
			}

		}
		else
		{
			Err();
			break;
		}
	}
}

void CreateNewAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;

	while (true)
	{
		system("cls");

		std::wcout << L"Логин или \"exit\": ";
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

		std::wcout << L"Пароль или \"exit\": ";
		GetLine(choosePass);

		if (choosePass == L"exit" || choosePass == L"Exit")
		{
			std::wcout << L"Выход";
			Sleep(1600);
			return;
		}

		if (CheckPass(choosePass))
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
	if (string.size() < MinPass || string.size() > MaxPass)
	{
		std::wcout << L"Ошибка длинны\n";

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

void ChangeFine()
{
	std::wstring chooseId, choose, chooseFine;
	int id;

	double fine = 0.;

	while (true)
	{
		if (CurrentStatus != L"SuperAdmin")
		{
			wprintf(L"Ошибка статуса");
			Sleep(1200);
			return;
		}

		ShowUsers(1);

		wprintf(L"ВВедите ID или exit");
		GetLine(chooseId);

		if (chooseId == L"Exit" || chooseId == L"exit")
		{
			std::wcout << L"Отмена";
			break;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);

			while (true)
			{
				system("cls");
				std::wcout << L"Введите штраф\nВвод";
				GetLine(choose);

				if (IsNumber(choose))
				{
					fine = std::stod(choose);
				}

				while (true)
				{
					std::wcout << L"Подтвердите\n1.Да\n2.Отмена \nВвод:";

					GetLine(choose);

					if (choose == L"1")
					{
						break;
					}

					if (choose == L"2")
					{
						return;
					}

					Err();
				}
			}

			fineArr[id] += fine;
		}
		else
		{
			Err();
			break;
		}
	}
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

void DeleteAccount()
{
	std::wstring chooseId, choose, pass, verifyPass;
	int id;

	while (true)
	{
		ShowUsers();
		std::wcout << L"Введите id или exit\n";
		GetLine(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Выход";
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > UserSize - 1)
			{
				Err();
			}
			else if (CurrentStatus == L"Admin" || StatusArray[id] == L"Admin")
			{
				Err();
				Sleep(1600);
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Подтвердите удаление пользователя " << LoginArray[id];
					std::wcout << L"Ведите пароль или exit \n";
					GetLine(pass);
					if (pass == L"Exit" || pass == L"exit")
					{
						wprintf(L"Выход");
						return;
					}



					if (pass == PassArray[CurrentId] && pass == verifyPass)
					{
						wprintf(L"Удаление пользвателя");

						Sleep(600);

						ArrayDeleteByIndex(UserId, UserSize, id);
						ArrayDeleteByIndex(LoginArray, UserSize, id);
						ArrayDeleteByIndex(PassArray, UserSize, id);
						ArrayDeleteByIndex(StatusArray, UserSize, id);
						ArrayDeleteByIndex(fineArr, UserSize, id);
						ArrayDeleteByIndex(salesArr, UserSize, id);
						UserSize--;

						for (size_t i = 0; i < UserSize; i++)
						{
							UserId[i] = i;
						}

						if (id < CurrentId)
						{
							CurrentId--;
						}

						wprintf(L"Акк удален\n");
						Sleep(1600);
						break;
					}
					else
					{
						Err();
					}
				}
			}
		}
	}
}
