#ifndef _STORAGE_H_
#define _STORAGE_H_

#include "ServiceFunction.h"

extern size_t sizeSt;

extern size_t* idArr;
extern std::wstring* nameArr;
extern size_t* counterArr;
extern double* priceArr;

extern size_t maxStorageSize;
extern size_t currentStorageSize;

extern double maxPrice;


void CreateStorage(int mode = 0);
void CreateCustomStorage();
void ShowStorage(int mode = 0);

void AddNewProduct();
void AddProduct();
void RemoveProduct();
void ChangePrice();
void ChangeStorage();
void ChangeProductName();
void ChangeMaxStorageLimits();

void RemoveProduct();
void DeleteProduct();


#endif // !_STORAGE_H_