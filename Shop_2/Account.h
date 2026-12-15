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
extern double* salesArr;
extern double* fineArr;

extern std::size_t MaxLogin;
extern std::size_t MinLogin;
extern std::size_t MaxPass;
extern std::size_t MinPass;

extern std::unordered_set<wchar_t> LoginSymbols;
extern std::unordered_set<wchar_t> PassSymbols;

extern bool bIsSetCreated;

void ShowUsers(int mode = 0);
void ChangeAccounts();
void ChangePass();
void ChangeStatus();
void CreateNewAccount();
bool CheckLogin(const std::wstring& string);
bool CheckPass(const std::wstring& string);
void ChangeFine();

void CreateSet();

void DeleteAccount();

#endif // !_ACCOUNT_H_