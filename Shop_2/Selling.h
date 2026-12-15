#ifndef _SELLING_H_
#define _SELLING_H_
	
#include "Storage.h"

extern std::size_t CheckSize;
extern std::size_t* IdArrCheck;
extern std::wstring* NameArrCheck;
extern std::size_t* CountArrCheck;
extern double* PriceArrCheck;
extern double* TotalPriceArrCheck;

extern double CashIncome;
extern double NonCashIncome;
extern double CashBox;


void Selling();
void PrintCheck(const double& totalSum);
void CheckArrDeleter();

void ShowIncome();

	
#endif // !_SELLING_H_