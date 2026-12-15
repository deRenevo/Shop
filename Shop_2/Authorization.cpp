#include "Authorization.h"
#include "Selling.h"

bool Login()
{
	std::wstring Login, Pass;

	while (true)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
		std::wcout << L"\n\n\n\n\t\t\tДоброго. \n\n\n\n\t\t\t67-орочка\n\n\n";
		std::wcout << L"Введите логин или \"exit\" для выхода: ";
		GetLine(Login);

		if (Login == L"exit" || Login == L"Exit")
		{
			return false;
		}

		std::wcout << L"Введите пароль: ";
		GetLine(Pass);

		for (size_t i = 0; i < UserSize; ++i)
		{
			if (Login == LoginArray[i] && Pass == PassArray[i])
			{
				std::wcout << L"Добро пожаловать: " << LoginArray[i] << '\n';
				std::wcout << L"Уровень доступа: " << StatusArray[i] << '\n';
				CurrentId = UserId[i];
				CurrentStatus = StatusArray[i];
				return true;
			}
		}

		std::wcout << L"Неверно давай по новой" << '\n' << '\n';
		Sleep(1500);
	}
}

void Start()
{
	while (true)
	{
		if (Login())
		{
			if (CurrentStatus == L"SuperAdmin")
			{
				if (!bIsStorageCreated)
				{
					while (true)
					{
						system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

						wprintf(L"Создать кастомный склад?\n1-Да\n2-Используется дефлот\nВвод: ");

						std::wstring Choose;

						GetLine(Choose);

						if (Choose == L"1")
						{
							CreateCustomStorage();
							break;
						}

						if (Choose == L"2")
						{
							CreateStorage();
							break;
						}

						Err();
					}
				}

				SuperAdminMenu();
			}
			else if (CurrentStatus == L"Admin")
			{
				Admin();
			}
			else if (CurrentStatus == L"User")
			{
				User();
			}
			else
			{
				std::wcerr << L"\nLOGIN ERROR\n\n";
			}
		}
		else
		{
			if (Logout())
			{
				break;
			}
		}
	}
}


void SuperAdminMenu()
{
	while (true)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

		std::wcout << L"1 - Начать продажу" << '\n';
		std::wcout << L"2 - Показать склад" << '\n';
		std::wcout << L"3 - Пополнить товары" << '\n';
		std::wcout << L"4 - Списать товары" << '\n';
		std::wcout << L"5 - Изменить цены" << '\n';
		std::wcout << L"6 - Изменить склад" << '\n';
		std::wcout << L"7 - Изменить сотрудников" << '\n';
		std::wcout << L"8 - Отчет о прибыли" << '\n';
		std::wcout << L"8 - Выход" << '\n';
		std::wcout << L"0 - Ввод: " << '\n';

		std::wstring choose;
		GetLine(choose);

		if (choose == L"1" && sizeSt > 0)
		{
			Selling();
		}
		else if (choose == L"2")
		{
			ShowStorage();
			system("pause"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			AddProduct();
		}
		else if (choose == L"4" && sizeSt > 0)
		{
			RemoveProduct();
		}
		else if (choose == L"5" && sizeSt > 0)
		{
			ChangePrice();
		}
		else if (choose == L"6")
		{
			ChangeStorage();
		}
		else if (choose == L"7")
		{
			ChangeAccounts();
		}
		else if (choose == L"8")
		{
			ShowIncome();
		}
		else
		{
			Err();
		}
	}
}

void Admin()
{
	while (true)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

		std::wcout << L"1 - Начать продажу" << '\n';
		std::wcout << L"2 - Показать склад" << '\n';
		std::wcout << L"3 - Пополнить товары" << '\n';
		std::wcout << L"4 - Списать товары" << '\n';
		std::wcout << L"5 - Изменить сотрудников" << '\n';
		std::wcout << L"6 - Отчет о прибыли" << '\n';
		std::wcout << L"0 - Выход" << '\n';
		std::wcout << L"Ввод: " << '\n';

		std::wstring choose;
		GetLine(choose);

		if (choose == L"1" && sizeSt > 0)
		{
			Selling();
		}
		else if (choose == L"2")
		{
			ShowStorage();
			system("pause"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			AddProduct();
		}
		else if (choose == L"4" && sizeSt > 0)
		{
			RemoveProduct();
		}
		else if (choose == L"5")
		{
			ChangeAccounts();
		}
		else if (choose == L"6")
		{
			ShowIncome();
		}
		else
		{
			Err();
		}
	}
}

void User()
{
}

bool Logout()
{	
	std::wstring Choose;

	while (true)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

		std::wcout << L"Для выхода введите пароль или exit для возврата\nВвод: ";

		GetLine(Choose);

		if (Choose == L"exit" || Choose == L"Exit")
		{
			return false;
		}

		if (Choose == PassArray[CurrentId] || Choose == PassArray[0])
		{
			std::wcout << L"Всего доброго!" << '\n';
			Sleep(1500);
			return true;
		}

		Err();
	}

	return false;
}