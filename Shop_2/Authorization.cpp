#include "Authorization.h"
#include "Selling.h"

bool Login()
{
	std::wstring Login, Pass;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\n\n\t\t\tДоброго. \n\n\n\n\t\t\t67-орочка\n\n\n";
		std::wcout << L"Введите логин или \"exit\" для выхода: ";
		GetLine(Login);

		if (Login == L"exit" || Login == L"Exit")
		{
			return false;
		}
		else
		{
			std::wcout << L"Введите пароль: ";
			GetLine(Pass);

			for (size_t i = 0; i < UserSize; ++i)
			{
				if (Login == LoginArray[i] && Pass == PassArray[i])
				{
					std::wcout << L"Добро пожаловать: " << LoginArray[i] << std::endl;
					std::wcout << L"Уровень доступа: " << StatusArray[i] << std::endl;
					CurrentId = UserId[i];
					CurrentStatus = StatusArray[i];
					return true;
				}
			}

			std::wcout << L"Неверно давай по новой" << std::endl << std::endl;
			Sleep(1500);
		}
	}

	return false;
}

void Start()
{
	while (true)
	{
		if (Login())
		{
			if (CurrentStatus == L"SuperAdmin")
			{
				while (true)
				{
					system("cls");

					wprintf(L"Создать кастомный склад?\n1-Да\n2-Используется дефлот\nВвод: ");

					std::wstring choose;

					GetLine(choose);

					if (choose == L"1")
					{
						CreateCustomStorage();
						break;
					}
					else if (choose == L"2")
					{
						CreateStorage();
						break;
					}
					else
					{
						Err();
						continue;
					}
				}

				SuperAdminMenu();
			}
			else if (CurrentStatus == L"Admin")
			{
				std::wcout << L"Admin" << std::endl;
			}
			else if (CurrentStatus == L"User")
			{
				std::wcout << L"User" << std::endl;
			}
			else
			{
				std::wcerr << L"\n\LOGIN ERROR\n\n";
			}
		}
		else
		{
			std::wcout << L"Всего доброго!" << std::endl;
			Sleep(1500);
			break;
		}
	}
}


void SuperAdminMenu()
{
	while (true)
	{
		system("cls");

		std::wcout << L"1 - Начать продажу" << std::endl;
		std::wcout << L"2 - Показать склад" << std::endl;
		std::wcout << L"3 - Пополнить товары" << std::endl;
		std::wcout << L"4 - Списать товары" << std::endl;
		std::wcout << L"5 - Изменить цены" << std::endl;
		std::wcout << L"6 - Изменить склад" << std::endl;
		std::wcout << L"7 - Изменить сотрудников" << std::endl;
		std::wcout << L"8 - Отчет о прибыли" << std::endl;
		std::wcout << L"8 - Выход" << std::endl;
		std::wcout << L"0 - Ввод: " << std::endl;

		std::wstring choose;
		GetLine(choose);

		if (choose == L"1")
		{
			Sleing();
		}
		else if (choose == L"2")
		{
			ShowStorage();
			system("pause");
		}
		else if (choose == L"3")
		{
			AddProduct();
		}
		else if (choose == L"4")
		{
			RemoveProduct();
		}
		else if (choose == L"5")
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

		}
		else if (L"0")
		{
			return;
		}
		else
		{
			Err();
		}
	}
}