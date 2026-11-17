#include "Storage.h"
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

		size_t idArrStatic[staticSize]{ 1,2,3,4,5,6,7,8,9,10 };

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

		size_t countArrStatic[staticSize]{ 500, 500, 500, 500, 500, 500, 500, 500, 500, 500};
		double priceArrStatic[staticSize]{ 100., 200., 300., 400., 400., 500, 300., 400, 500., 50000. };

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

void ShowStorage(int mode)
{
	if (mode == 0)
	{
		system("cls");

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\t" << L"Цена\n\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] << L"\t" << priceArr[i] << std::endl;
		}

		system("pause");
	}
	else if (mode == 1)
	{
		system("cls");

		std::wcout << L"Попоолнение склада\n\n\n";

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] << std::endl;
		}
		std::wcout << std::endl << std::endl;
		std::wcout << L"Заполненость склада: " << currentStorageSize << L"из " << maxStorageSize << std::endl << std::endl;
	}
	else if (mode == 2)
	{
		system("cls");

		std::wcout << L"Списание склада\n\n\n";

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] << std::endl;
		}
		std::wcout << std::endl << std::endl;
		std::wcout << L"Заполненость склада: " << currentStorageSize << L"из " << maxStorageSize << std::endl << std::endl;
	}
	else if (mode == 3)
	{
		system("cls");

		std::wcout << L"Изменение цены\n\n\n";

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t" << L"Кол-во\n";

		for (size_t i = 0; i < sizeSt; ++i)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(20) << nameArr[i] << L"\t\t\t" << counterArr[i] << std::endl;
		}
		std::wcout << std::endl << std::endl;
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

			if (id < 0 || id > sizeSt - 1)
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
							std::wcout << nameArr[id] << L"\t" << counterArr[id] << L"------> " << counterArr[id] + count << std::endl << std::endl << L"Подтвердить\n1 - ДА\n2 - НЕТ\nВВОД: ";

							GetLine(choose);

							if (choose == L"1" )
							{
								std::wcout << "Товар успешно списан" << nameArr[id] << L"\n";
								counterArr[id] -= count;
								currentStorageSize -= count;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << "Отмена пополнения " << nameArr[id] << L"\n";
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

			}
		}
		else
		{
			Err();
		}
	}
}

void RemvoProduct()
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

			if (id < 0 || id > sizeSt - 1)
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
							std::wcout << nameArr[id] << L"\t" << counterArr[id] << L"------> " << counterArr[id] + count << std::endl << std::endl << L"Подтвердить\n1 - ДА\n2 - НЕТ\nВВОД: ";

							GetLine(choose);

							if (choose == L"1")
							{
								std::wcout << "Товар успешно пополнен" << nameArr[id] << L"\n";
								counterArr[id] += count;
								currentStorageSize += count;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << "Отмена пополнения " << nameArr[id] << L"\n";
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

			if (id < 0 || id > sizeSt - 1)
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
							std::wcout << nameArr[id] << L"\t" << priceArr[id] << L"------> " << priceArr[id] + price << std::endl << std::endl << L"Подтвердить\n1 - ДА\n2 - НЕТ\nВВОД: ";

							GetLine(choose);

							if (choose == L"1")
							{
								std::wcout << "Успешное изменение цены" << nameArr[id] << L"\n";
								priceArr[id] -= price;

								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << "Отмена пополнения " << nameArr[id] << L"\n";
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

			}
		}
		else
		{
			Err();
		}
	}
}
