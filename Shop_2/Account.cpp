#include "Account.h"

extern size_t UserSize = 3;
extern size_t CurrentId = 0;
extern std::wstring CurrentStatus = std::wstring();

extern std::wstring* LoginArray = new std::wstring[UserSize](L"Admin", L"User 1", L"User 2");
extern std::wstring* PassArray = new std::wstring[UserSize](L"Admin", L"User 1", L"User 2");
extern std::wstring* StatusArray = new std::wstring[UserSize](L"SuperAdmin", L"Admin", L"User");;

extern size_t* UserId = new size_t[UserSize]{ 0, 1, 2 };
