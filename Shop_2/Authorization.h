#ifndef _AUTHORIZATION_H_
#define _AUTHORIZATION_H_

#include <Windows.h>
#include "ServiceFunction.h"
#include "Account.h"
#include "Storage.h"

void Start();
bool Login();
bool Logout();

void SuperAdminMenu();
void Admin();
void User();


#endif // !_AUTHORIZATION_H_