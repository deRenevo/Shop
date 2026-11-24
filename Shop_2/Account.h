#ifndef _ACCOUNT_H_
#define _ACCOUNT_H_

#include "ServiceFunction.h"

extern size_t UserSize;
extern size_t CurrentId;
extern std::wstring CurrentStatus;

extern std::wstring* LoginArray;
extern std::wstring* PassArray;
extern std::wstring* StatusArray;
extern size_t* UserId;

void ChangeAccounts();
void CreateNewAccount();

#endif // !_ACCOUNT_H_