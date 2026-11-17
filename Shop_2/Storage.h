#ifndef _STORAGE_H_
#define _STORAGE_H_

#include "ServiceFunction.h"

extern size_t sizeSt;

extern size_t* idArr;
extern std::wstring* nameArr;
extern size_t* counterArr;
extern double* priceArr;


void CreateStorage(int mode = 0);
void ShowStorage(int mode = 0);

void AddProduct();

#endif // !_STORAGE_H_