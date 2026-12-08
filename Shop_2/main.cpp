#include "Authorization.h"
#include "ServiceFunction.h"
#include "Storage.h"

#include <io.h>
#include <fcntl.h>

/*
	Система автаризации
		Авторизация
		Пользователи: супер админ, админ, пользователь.

	Продажа
		Выбор товара
		Оплата
		Отмена

	Склад
		Показать товары
		Пополнение
		Списание
		Изменение цены
*/

int main(int arg, char* args)
{

	_setmode(_fileno(stdin), _O_U16TEXT);
	_setmode(_fileno(stdout), _O_U16TEXT);

	srand(time(NULL));

	Start();

	delete[] UserId;
	delete[] LoginArray;
	delete[] PassArray;
	delete[] StatusArray;
	delete[] fineArr;
	delete[] salesArr;

	if (bIsStorageCreated)
	{
		delete[] idArr;
		delete[] nameArr;
		delete[] counterArr;
		delete[] priceArr;
	}

	return 0;
}