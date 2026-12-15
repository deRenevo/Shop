#include "Storage.h"
#include "Account.h"

#include <iomanip>
#include <Windows.h>

size_t sizeSt = 0;

size_t* idArr = nullptr;
std::wstring* nameArr = nullptr;
size_t* counterArr = nullptr;
double* priceArr = nullptr;

size_t maxStorageSize = SIZE_MAX;
size_t currentStorageSize = 0;

double maxPrice = static_cast<double>(UINT_MAX);

void CreateStorage(int mode)
{
	if (mode == 0 && !bIsStorageCreated)
	{
		const size_t staticSize = 10;

		size_t idArrStatic[staticSize]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

		std::wstring nameArrStatic[staticSize]
		{
			L"Токен Алиса AI",
			L"Токен Алиса AI PRO",
			L"Токен Алиса AI SUPER",
			L"Токен Deep Seak V3",
			L"Токен Deep Seak V4",
			L"Токен Deep Seak V5",
			L"Токен Гига Чат V2",
			L"Токен Гига Чат V3",
			L"Chat GPT PRO",
			L"Chat GPT5 PRO",
		};

		size_t countArrStatic[staticSize]{500, 500, 500, 500, 500, 500, 500, 500, 500, 500};
		double priceArrStatic[staticSize]{100., 200., 300., 400., 400., 500, 300., 400, 500., 50000.};

		sizeSt = staticSize;
		idArr = new size_t[sizeSt];
		nameArr = new std::wstring[sizeSt];
		counterArr = new std::size_t[sizeSt];
		priceArr = new double[sizeSt];

		FillArray(idArr, idArrStatic, staticSize);
		FillArray(nameArr, nameArrStatic, staticSize);
		FillArray(counterArr, countArrStatic, staticSize);
		FillArray(priceArr, priceArrStatic, staticSize);

		for (const auto i : countArrStatic)
		{
			currentStorageSize += i;
		}

		bIsStorageCreated = true;
	}
	else if (mode == 1)
	{
	}
	else
	{
		std::wcout << L"Склад уже создан\n\n";
	}
}

void CreateCustomStorage()
{
	bIsStorageCreated = true;

	std::wstring Choose;

	while (true)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
		wprintf(L"Создание склада\n1-Добавить товар\n2-Выйти\nВвод: ");
		GetLine(Choose);
		if (Choose == L"1")
		{
			AddNewProduct();
		}
		else if (Choose == L"2")
		{
			break;
		}
		else
		{
			Err();
		}
	}
}

void ShowStorage(int mode)
{
	if (mode == 0)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\t" << L"Цена\n\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] <<
				L"\t" << priceArr[i] << '\n';
		}
	}
	else if (mode == 1)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

		std::wcout << L"Попоолнение склада\n\n\n";

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] <<
				'\n';
		}
		std::wcout << '\n' << '\n';
		std::wcout << L"Заполненость склада: " << currentStorageSize << L"из " << maxStorageSize << '\n' <<
			'\n';
	}
	else if (mode == 2)
	{
		system("cls");

		std::wcout << L"Списание склада\n\n\n";

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] <<
				'\n';
		}
		std::wcout << '\n' << '\n';
		std::wcout << L"Заполненость склада: " << currentStorageSize << L"из " << maxStorageSize << '\n' <<
			'\n';
	}
	else if (mode == 3)
	{
		system("cls");

		std::wcout << L"Изменение цены\n\n\n";

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] <<
				'\n';
		}
		std::wcout << '\n' << '\n';
	}
	else if (mode == 4)
	{
		system("cls");

		std::wcout << L"Попоолнение склада\n\n\n";

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << '\n';
		}
		std::wcout << '\n' << '\n';
		std::wcout << L"Заполненость склада: " << currentStorageSize << L"из " << maxStorageSize << '\n' <<
			'\n';
	}
	else
	{
		std::wcerr << "Error" << '\n';
	}
}

void AddProduct()
{
	std::wstring chooseId, chooseCount, choose;
	int id = 0;
	size_t count = 0;

	while (true)
	{
		ShowStorage(1);
		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		GetLine(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение опреции пополения товаров\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;

			if (id < 0 || static_cast<size_t>(id) >= sizeSt)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите колчиство товара для пополнеия: ";
				GetLine(chooseCount);

				if (IsNumber(chooseCount))
				{
					count = std::stoull(chooseCount);

					if (count < 0 || count > currentStorageSize)
					{
						std::wcout << L"Некорректное количество\n\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							system("cls");
							std::wcout << nameArr[id] << L"\t" << counterArr[id] << L"------> " << counterArr[id] +
								count << '\n' << '\n' << L"Подтвердить\n1 - ДА\n2 - НЕТ\nВВОД: ";

							GetLine(choose);

							if (choose == L"1")
							{
								std::wcout << "Товар успешно списан" << nameArr[id] << L"\n";
								counterArr[id] -= count;
								currentStorageSize -= count;
								Sleep(1500);
								break;
							}
							if (choose == L"2")
							{
								std::wcout << "Отмена пополнения " << nameArr[id] << L"\n";
								Sleep(1500);
								break;
							}

							{
								Err();
							}
						}
					}
				}
			}
		}
		else
		{
			Err();
		}
	}
}

void RemoveProduct()
{
	std::wstring chooseId, chooseCount, choose;
	int id = 0;
	size_t count = 0;

	while (true)
	{
		ShowStorage(1);
		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		GetLine(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение опреции пополения товаров\n\n";
			Sleep(1500);
			return;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;

			if (id < 0 || static_cast<size_t>(id) >= sizeSt)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите колчиство товара для пополнеия: ";
				GetLine(chooseCount);

				if (IsNumber(chooseCount))
				{
					count = std::stoull(chooseCount);

					if (count < 0 || count > maxStorageSize - currentStorageSize)
					{
						std::wcout << L"Некорректное количество\n\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							system("cls");
							std::wcout << nameArr[id] << L"\t" << counterArr[id] << L"------> " << counterArr[id] +
								count << '\n' << '\n' << L"Подтвердить\n1 - ДА\n2 - НЕТ\nВВОД: ";

							GetLine(choose);

							if (choose == L"1")
							{
								std::wcout << "Товар успешно пополнен" << nameArr[id] << L"\n";
								counterArr[id] += count;
								currentStorageSize += count;
								Sleep(1500);
								break;
							}
							if (choose == L"2")
							{
								std::wcout << "Отмена пополнения " << nameArr[id] << L"\n";
								Sleep(1500);
								break;
							}

							Err();
						}
					}
				}
			}
		}
	}
}

void DeleteProduct()
{
	std::wstring chooseId, pass;
	int id;

	while (true)
	{
		system("cls");

		ShowStorage(4);

		std::wcout << L"Введите ID товараи или \"exit\"";
		GetLine(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Выход";
			Sleep(1600);
			return;
		}
		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Подтвердите удаления товара ведя пароль супер админа: ";
				GetLine(pass);

				if (pass == PassArray[0])
				{
					std::wcout << L"Loading";

					for (size_t i = 0; i < 3; ++i)
					{
						Sleep(600);
						std::wcout << L".";
					}
					Sleep(650);

					currentStorageSize -= counterArr[id];

					ArrayDeleteByIndex(idArr, sizeSt, id);
					ArrayDeleteByIndex(nameArr, sizeSt, id);
					ArrayDeleteByIndex(counterArr, sizeSt, id);
					ArrayDeleteByIndex(priceArr, sizeSt, id);

					--sizeSt;

					for (size_t i = id; i < sizeSt; i++)
					{
						idArr[i] = i + 1;
					}

					Sleep(1600);
					continue;
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void ChangePrice()
{
	std::wstring chooseId, choosePrice, choose;
	int id = 0;
	double price = 0;

	while (true)
	{
		ShowStorage(1);
		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		GetLine(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение опреции пополения товаров\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;

			if (id < 0 || static_cast<size_t>(id) >= sizeSt)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите колчиство товара для пополнеия: ";
				GetLine(choosePrice);

				if (IsNumber(choosePrice))
				{
					price = std::stod(choosePrice);

					if (price < 0 || price > maxPrice)
					{
						std::wcout << L"Некорректное цена!\n\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							system("cls");
							std::wcout << nameArr[id] << L"\t" << priceArr[id] << L"------> " << priceArr[id] + price <<
								'\n' << '\n' << L"Подтвердить\n1 - ДА\n2 - НЕТ\nВВОД: ";

							GetLine(choose);

							if (choose == L"1")
							{
								std::wcout << "Успешное изменение цены" << nameArr[id] << L"\n";
								priceArr[id] -= price;

								Sleep(1500);
								break;
							}

							if (choose == L"2")
							{
								std::wcout << "Отмена пополнения " << nameArr[id] << L"\n";
								Sleep(1500);
								break;
							}

							Err();
						}
					}
				}
			}
		}
		else
		{
			Err();
		}
	}
}

void ChangeStorage()
{
	while (true)
	{
		system("cls");

		std::wcout << L"===========Редактирование склада" << '\n' << '\n';

		std::wcout << L"1 - Добавить товар" << '\n';
		std::wcout << L"2 - Изменить название" << '\n';
		std::wcout << L"3 - Удалить товар" << '\n';
		std::wcout << L"4 - Изменить лимиты" << '\n';
		std::wcout << L"0 - Выход" << '\n';

		std::wstring choose;
		GetLine(choose);

		if (choose == L"1")
		{
			AddNewProduct();
		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ChangeProductName();
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			DeleteProduct();
		}
		else if (choose == L"0")
		{
			return;
		}
		else
		{
			Err();
		}
	}
}

void ChangeProductName()
{
	std::wstring chooseName, chooseCount, choosePrice, choose, chooseId;
	std::size_t id;

	while (true)
	{
		system("cls");

		ShowStorage(4);

		std::wcout << L"Введите название нового товара или \"exit\" для выхода: ";

		GetLine(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена" << '\n' << '\n';
			Sleep(1500);
			return;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;

			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите новое название: ";
				GetLine(chooseName);

				if (chooseName.size() < 3 || chooseName.size() > 40)
				{
					std::wcout << L"Ошибка длинны названия\n";
					Sleep(1600);
					continue;
				}
				if (IsNotSame(chooseName, nameArr, sizeSt))
				{
					break;
				}
				else
				{
					std::wcout << L"Данный товар уже есть\n\n";
				}
			}
		}
	}
}

void ChangeMaxStorageLimits()
{
	std::wstring ChooseSize, Choose;
	std::size_t Size = 0;

	while (true)
	{
		system("cls");

		if (CurrentStatus != L"SuperAdmin")
		{
			wprintf(L"Ошибка статуса");
			Sleep(1200);
			return;
		}

		std::wcout << L"Текущий размер склада: " << maxStorageSize;
		std::wcout << L"Введите нвоый лемит или exit: ";

		GetLine(ChooseSize);

		if (ChooseSize == L"exit" || ChooseSize == L"Exit")
		{
			return;
		}

		if (IsNumber(ChooseSize))
		{
			Size = std::stoull(ChooseSize);

			if (Size < currentStorageSize)
			{
				Err();
				continue;
			}

			maxStorageSize = Size;

			std::wcout << L"Успешно\n";
			std::wcout << L"Ожидание ответа сервера...\n";
			Sleep(5000000);
			return;
		}
	}
}


void AddNewProduct()
{
	std::wstring chooseName, chooseCount, choosePrice, choose;
	size_t count;
	double price;

	while (true)
	{
		while (true)
		{
			system("cls");

			std::wcout << L"Введите название нового товара или \"exit\" для выхода: ";

			GetLine(chooseName);

			if (chooseName == L"exit" || chooseName == L"Exit")
			{
				std::wcout << L"Отмена" << '\n' << '\n';
				Sleep(1500);
				return;
			}
			if (chooseName.size() < 3 || chooseName.size() > 40)
			{
				std::wcout << L"Ошибка длины название товара" << '\n' << '\n';
				Sleep(1500);
				continue;
			}
			if (IsNotSame(chooseName, nameArr, sizeSt))
			{
				break;
			}
			else
			{
				std::wcout << L"Данный товар уже есть на складе" << '\n' << '\n';
				continue;
			}
		}

		while (true)
		{
			system("cls");

			std::wcout << L"Введите количство нового товара или \"exit\" для выхода: ";

			GetLine(chooseCount);
			if (chooseCount == L"exit" || chooseCount == L"Exit")
			{
				std::wcout << L"Отмена" << '\n' << '\n';
				Sleep(1500);
				return;
			}
			if (IsNumber(chooseCount))
			{
				count = std::stoull(chooseCount);

				if (count < 0 || count > maxStorageSize - currentStorageSize)
				{
					std::wcout << L"Некорректное количество\n\n\n";
					std::wcout << L"Заполненость склада: " << currentStorageSize << L"из " << maxStorageSize <<
						'\n' << '\n';
					Sleep(2000);
				}
				else
				{
					break;
				}
			}
		}

		while (true)
		{
			system("cls");

			std::wcout << L"Введите цену нового товара или \"exit\" для выхода: ";

			GetLine(choosePrice);
			if (choosePrice == L"exit" || choosePrice == L"Exit")
			{
				std::wcout << L"Отмена" << '\n' << '\n';
				Sleep(1500);
				return;
			}
			if (IsNumber(choosePrice))
			{
				price = std::stoull(choosePrice);

				if (price < 0)
				{
					std::wcout << L"Некорректное значение,\n\n\n";
					Sleep(2000);
				}
				else
				{
					break;
				}
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Новый товар: " << chooseName << '\n';
			std::wcout << L"Кол-во: " << chooseCount << '\n';
			std::wcout << L"цена: " << std::fixed << std::setprecision << choosePrice << '\n';
			std::wcout << L"Подтвердить: \n1 - да\n2 - нет" << '\n';

			GetLine(choose);

			if (choose == L"1")
			{
				ArrPushBack(idArr, sizeSt);
				ArrPushBack(nameArr, sizeSt);
				ArrPushBack(counterArr, sizeSt);
				ArrPushBack(priceArr, sizeSt);

				++sizeSt;
				idArr[sizeSt - 1] = sizeSt;
				nameArr[sizeSt - 1] = chooseName;
				counterArr[sizeSt - 1] = count;
				priceArr[sizeSt - 1] = price;
				currentStorageSize += count;

				std::wcout << L"Успешно" << '\n';
				return;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена" << '\n' << '\n';
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}
