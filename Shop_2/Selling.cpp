#include "Selling.h"

#include "Windows.h"
#include <iomanip>
#include "Account.h"

std::size_t checkSize = 0;
std::size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
std::size_t* countArrCheck = nullptr;
double*iceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.;
double nonCashIncome = 0.;
double cashBox = rand() % 60000 + 6000;

void Sleing()
{
	std::wstring ChooseId, ChooseCount, Choose, ChooseMoney;
	bool bIsSelingBegin = false;
	int id = 0, cardChance = 0, sleepTimer = 0;
	std::size_t Count{};
	double totalSum = 0, Money;

	while (true)
	{
		system("cls");

		ShowStorage();

		std::wcout << L"Введите ID товара для покупки или exit";


		GetLine(ChooseId);


		if ((ChooseId == L"Exit" || ChooseId == L"exit") && !bIsSelingBegin)
		{
			std::wcout << L"Завершение\n\n";
			Sleep(1600);
			return;
		}
		else if (ChooseId == L"Exit" || ChooseId == L"exit")
		{
			while (true)
			{
				system("cls");
				PrintCheck(totalSum);
				std::wcout << L"Подтвердить покупку\n1-Да\n2-Добавить еще\n0-Выход\n";

				GetLine(Choose);

				if (Choose == L"1")
				{
					while (true)
					{
						system("cls");
						PrintCheck(totalSum);
						std::wcout << L"Выбор оплаты \n1-Нал\n2-Без Нал\n3-Вернуться\n";
						GetLine(Choose);

						if (Choose == L"1")
						{
							std::wcout << L"Ввидите сумму\n";
							GetLine(ChooseMoney);

							if (IsNumber(ChooseMoney))
							{
								Money = std::stod(ChooseMoney);
								if (Money < totalSum)
								{
									std::wcout << L"Деняг нема\n";
									Sleep(1600);
								}
								else if (Money - totalSum > cashBox)
								{
									std::wcout << L"Нема здачи\n";
									Sleep(1600);
								}
								else
								{
									std::wcout << L"Прянто: " << Money << " Сдача: " << Money - totalSum;
									system("pause");

									for (size_t i = 0; i < checkSize; ++i)
									{
										currentStorageSize -= countArrCheck[i];
									}
									CheckArrDeleter();
									return;
								}
							}
						}
						else if (Choose == L"2")
						{
							cardChance = rand() % 100 + 1;
							sleepTimer = 100;


							std::wcout << L"Карту приложи\n";
							system("pause");

							if (cardChance <= 99)
							{
								for (size_t i = 5; i > 0; --i)
								{
									Beep(i * 160, 500);
									std::wcout << i << " ";
									Sleep(sleepTimer);
									sleepTimer -= 20;
								}

								std::wcout << L"Карта говно давай заного\n";
							}
							else
							{
								for (size_t i = 5; i < 0; --i)
								{
									Beep(i * 160, 500);
									std::wcout << i << " ";
									Sleep(sleepTimer);
									sleepTimer -= 20;
								}

								std::wcout << L"Успешно\n";
								Sleep(1400);
								nonCashIncome += totalSum;
								salesArr[CurrentId] += totalSum;

								for (size_t i = 0; i < checkSize; ++i)
								{
									currentStorageSize -= countArrCheck[i];
								}

								CheckArrDeleter();
								return;
							}
						}
						else if (Choose == L"3")
						{
							break;
						}
						else if (Choose == L"/free" && CurrentStatus == L"Super Admun")
						{
							std::wcout << L"Оплачено\n";
							Sleep(1600);

							for (size_t i = 0; i < checkSize; ++i)
							{
								currentStorageSize -= countArrCheck[i];
							}
							CheckArrDeleter();
							return;
						}
						else
						{
							Err();
						}
					}
				}
				else if (Choose == L"2")
				{
					break;
				}
				else if (Choose == L"3")
				{
					for (std::size_t i = 0; i < checkSize; ++i)
					{
/*						int it = IsNotSame(idArrCheck[i], idArr, sizeSt);

						if (it == -1)
						{
							ArrPushBack(idArr, sizeSt);
							ArrPushBack(nameArr, sizeSt);
							ArrPushBack(counterArr, sizeSt);
							ArrPushBack(priceArr, sizeSt);


							idArr[sizeSt] = idArrCheck[i];
							nameArr[sizeSt] = nameArrCheck[i];
							counterArr[sizeSt] = countArrCheck[i];
							priceArr[sizeSt] = priceArrCheck[i];

							++sizeSt;
						}
						else
						{
							counterArr[it] += countArrCheck[i];
							Count += counterArr[i];
						}*/

						counterArr[idArrCheck[i] - 1] += countArrCheck[i];
					}

					CheckArrDeleter();

					std::wcout << L"Отмена\n";
					Sleep(1600);
					return;
				}
				else
				{
					Err();
				}
			}
		}
		else if (IsNumber(ChooseId))
		{
			id = std::stoi(ChooseId);

			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара или 0 для выхода\n";

				GetLine(ChooseCount);

				if (!IsNumber(ChooseCount))
				{
					Err();
					Sleep(1600);
					continue;
				}
				else
				{
					Count = std::stoull(ChooseCount);
					int CheckId = IsNotSame(id, idArrCheck, checkSize);

					std::wcout << L"ID: " << CheckId;
					system("stpo");

					if (CheckId == -1)
					{
						ArrPushBack(idArrCheck, checkSize);
						ArrPushBack(nameArrCheck, checkSize);
						ArrPushBack(priceArrCheck, checkSize);
						ArrPushBack(countArrCheck, checkSize);
						ArrPushBack(totalPriceArrCheck, checkSize);

						idArrCheck[checkSize] = idArr[id];
						nameArrCheck[checkSize] = nameArr[id];
						countArrCheck[checkSize] = Count;
						priceArrCheck[checkSize] = priceArr[id];
						totalPriceArrCheck[checkSize] = Count * priceArr[id];

						counterArr[id] -= Count;
						totalSum += Count * priceArr[id];

						++checkSize;
					}
					else
					{
						countArrCheck[CheckId] += Count;
						totalPriceArrCheck[CheckId] += Count * priceArr[id];
						counterArr[id] -= Count;
						totalSum += Count * priceArr[id];
					}

					std::wcout << L"Товар добавлен\n";
					Sleep(1600);
					if (!bIsSelingBegin)
					{
						bIsSelingBegin = true;
					}
				}
			}
		}
	}
}

void PrintCheck(const double& totalSum)
{
	std::wcout << L"№ ID\t" << std::left << std::setw(50) << L"Название товара\t\t" << L"Цена за ед\t" << L"Кол-во\t\t" << L"Итого\n\n";

	for (std::size_t i = 0; i < checkSize; ++i)
	{
		std::wcout << i + 1 << L" " << idArrCheck[i] << " " << std::left << std::setw(40) << nameArrCheck[i] << L"\t" << std::fixed << std::setprecision(2) << priceArrCheck[i] << L"\t\t" << countArrCheck[i] << L"\t\t" << totalPriceArrCheck[i] << L"\n";
	}

	system("pause");
}

void CheckArrDeleter()
{
	delete[] idArrCheck;
	delete[] nameArrCheck;
	delete[] countArrCheck;
	delete[] priceArrCheck;
	delete[] totalPriceArrCheck;

	
	idArrCheck = nullptr;
	nameArrCheck = nullptr;
	countArrCheck = nullptr;
	priceArrCheck = nullptr;
	totalPriceArrCheck = nullptr;
}
