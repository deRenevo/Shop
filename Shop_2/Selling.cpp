#include "Selling.h"

#include "Windows.h"
#include <iomanip>
#include "Account.h"

std::size_t CheckSize = 0;
std::size_t* IdArrCheck = nullptr;
std::wstring* NameArrCheck = nullptr;
std::size_t* CountArrCheck = nullptr;
double* PriceArrCheck = nullptr;
double* TotalPriceArrCheck = nullptr;

double CashIncome = 0.;
double NonCashIncome = 0.;
double CashBox = rand() % 60000 + 6000;

void Selling()
{
	std::wstring ChooseId;
	std::wstring ChooseCount;
	std::wstring Choose;
	std::wstring ChooseMoney;
	bool bIsSellingBegin = false;
	int Id = 0;
	double TotalSum = 0;

	while (true)
	{
		system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

		ShowStorage();

		std::wcout << L"Введите ID товара для покупки или exit";


		GetLine(ChooseId);


		if ((ChooseId == L"Exit" || ChooseId == L"exit") && !bIsSellingBegin)
		{
			std::wcout << L"Завершение\n\n";
			Sleep(1600);
			return;
		}
		else if (ChooseId == L"Exit" || ChooseId == L"exit")
		{
			while (true)
			{
				system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
				PrintCheck(TotalSum);
				std::wcout << L"Подтвердить покупку\n1-Да\n2-Добавить еще\n0-Выход\n";

				GetLine(Choose);

				if (Choose == L"1")
				{
					while (true)
					{
						system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
						PrintCheck(TotalSum);
						std::wcout << L"Выбор оплаты \n1-Нал\n2-Без Нал\n0-Вернуться\n";
						GetLine(Choose);

						if (Choose == L"1")
						{
							std::wcout << L"Ввидите сумму\n";
							GetLine(ChooseMoney);

							if (IsNumber(ChooseMoney))
							{
								if (const double Money = std::stod(ChooseMoney); Money < TotalSum)
								{
									std::wcout << L"Деняг нема\n";
									Sleep(1600);
								}
								else if (Money - TotalSum > CashBox)
								{
									std::wcout << L"Нема здачи\n";
									Sleep(1600);
								}
								else
								{
									std::wcout << L"Прянто: " << Money << " Сдача: " << Money - TotalSum;
									system("pause"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

									CashIncome += TotalSum;
									salesArr[CurrentId] += TotalSum;
									CashBox += TotalSum;

									for (size_t i = 0; i < CheckSize; ++i)
									{
										currentStorageSize -= CountArrCheck[i];
									}
									CheckArrDeleter();
									return;
								}
							}
						}
						else if (Choose == L"2")
						{
							int cardChance = rand() % 100 + 1;
							int sleepTimer = 100;


							std::wcout << L"Карту приложи\n";
							system("pause"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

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
								for (size_t i = 5; i > 0; --i)
								{
									Beep(i * 160, 500);
									std::wcout << i << " ";
									Sleep(sleepTimer);
									sleepTimer -= 20;
								}

								std::wcout << L"Успешно\n";
								Sleep(1400);
								NonCashIncome += TotalSum;
								salesArr[CurrentId] += TotalSum;

								for (size_t i = 0; i < CheckSize; ++i)
								{
									currentStorageSize -= CountArrCheck[i];
								}

								CheckArrDeleter();
								return;
							}
						}
						else if (Choose == L"0")
						{
							break;
						}
						else if (Choose == L"/free" && CurrentStatus == L"SuperAdmin")
						{
							std::wcout << L"Оплачено\n";
							Sleep(1600);

							for (size_t i = 0; i < CheckSize; ++i)
							{
								currentStorageSize -= CountArrCheck[i];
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
				else if (Choose == L"0")
				{
					for (std::size_t i = 0; i < CheckSize; ++i)
					{
						/*
						int it = IsNotSame(idArrCheck[i], idArr, sizeSt);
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
						}
						*/

						counterArr[IdArrCheck[i] - 1] += CountArrCheck[i];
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
			Id = std::stoi(ChooseId) - 1;

			if (Id < 0 || static_cast<size_t>(Id) >= sizeSt)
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

				const std::size_t Count = std::stoull(ChooseCount);

				if (Count == 0)
				{
					std::wcout << L"Отмена\n";
					Sleep(1600);
					continue;
				}
				
				if (Count > counterArr[Id])
				{
					std::wcout << L"Недостаточно товара\n";
					Sleep(1600);
					continue;
				}

				const int CheckId = IsNotSame(Id, IdArrCheck, CheckSize);

				std::wcout << L"ID: " << CheckId;
				system("pause"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

				if (CheckId == -1)
				{
					ArrPushBack(IdArrCheck, CheckSize);
					ArrPushBack(NameArrCheck, CheckSize);
					ArrPushBack(PriceArrCheck, CheckSize);
					ArrPushBack(CountArrCheck, CheckSize);
					ArrPushBack(TotalPriceArrCheck, CheckSize);

					IdArrCheck[CheckSize] = idArr[Id];
					NameArrCheck[CheckSize] = nameArr[Id];
					CountArrCheck[CheckSize] = Count;
					PriceArrCheck[CheckSize] = priceArr[Id];
					TotalPriceArrCheck[CheckSize] = static_cast<double>(Count) * priceArr[Id];

					counterArr[Id] -= Count;
					TotalSum += static_cast<double>(Count) * priceArr[Id];

					++CheckSize;
				}
				else
				{
					CountArrCheck[CheckId] += Count;
					TotalPriceArrCheck[CheckId] += static_cast<double>(Count) * priceArr[Id];
					counterArr[Id] -= Count;
					TotalSum += static_cast<double>(Count) * priceArr[Id];
				}

				std::wcout << L"Товар добавлен\n";
				Sleep(1600);
				if (!bIsSellingBegin)
				{
					bIsSellingBegin = true;
				}
			}
		}
	}
}

void PrintCheck(const double& totalSum)
{
	std::wcout << L"№ ID\t" << std::left << std::setw(50) << L"Название товара\t\t" << L"Цена за ед\t" << L"Кол-во\t\t"
		<< L"Итого\n\n";

	for (std::size_t i = 0; i < CheckSize; ++i)
	{
		std::wcout << i + 1 << L" " << IdArrCheck[i] << " " << std::left << std::setw(40) << NameArrCheck[i] << L"\t" <<
			std::fixed << std::setprecision(2) << PriceArrCheck[i] << L"\t\t" << CountArrCheck[i] << L"\t\t" <<
			TotalPriceArrCheck[i] << L"\n";
	}
	
	std::wcout << L"Итого: " << std::fixed << std::setprecision(2) << totalSum << '\n';

	system("pause"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
}

void CheckArrDeleter()
{
	delete[] IdArrCheck;
	delete[] NameArrCheck;
	delete[] CountArrCheck;
	delete[] PriceArrCheck;
	delete[] TotalPriceArrCheck;
	
	CheckSize = 0;


	IdArrCheck = nullptr;
	NameArrCheck = nullptr;
	CountArrCheck = nullptr;
	PriceArrCheck = nullptr;
	TotalPriceArrCheck = nullptr;
}

void ShowIncome()
{
	system("cls"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)

	std::wcout << L"Наличные в кассе: " << CashIncome << '\n';
	std::wcout << L"Безаличные в кассе: " << NonCashIncome << '\n';
	std::wcout << L"Ваши продажи: " << salesArr[CurrentId] << '\n';
	std::wcout << L"Ваша премия: " << salesArr[CurrentId] << '\n';
	std::wcout << L"Ваши штрафы: " << fineArr[CurrentId] << '\n';
	std::wcout << L"Доход: " << CashIncome + NonCashIncome << '\n';

	system("pause"); // NOLINT(concurrency-mt-unsafe, bugprone-command-processor)
}
