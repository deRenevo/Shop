#ifndef _SELLING_H_
#define _SELLING_H_
	
#include "Storage.h"

extern std::size_t checkSize;
extern std::size_t* idArrCheck;
extern std::wstring* nameArrCheck;
extern std::size_t* countArrCheck;
extern double* priceArrCheck;
extern double* totalPriceArrCheck;

extern double cashIncome;
extern double nonCashIncome;
extern double cashBox;


void Sleing();
void PrintCheck(const double& totalSum);
void CheckArrDeleter();

	
#endif // !_SELLING_H_