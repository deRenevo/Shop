#include "Selling.h"

#include "Windows.h"

std::size_t checkSzie = 0;
std::size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
std::size_t* countArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.;
double nonCashIncome = 0.;
double cashBox = rand() % 60000 + 6000;

void sleing()
{
	std::wstring chooseId;
	bool bIsSelingBegin = false;
	int id = 0;

	while (true)
	{
		std::wcout << L"Введите ID товара для покупки или exit";


		GetLine(chooseId);


		if (chooseId == L"Exit" || chooseId == L"exit" && !bIsSelingBegin)
		{
			std::wcout << L"Завершение\n\n";
			Sleep(1600);
			return;
		}
		else if (chooseId == L"Exit" || chooseId == L"exit")
		{

		}
		else
		{

		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);

			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
		}
	}
}
