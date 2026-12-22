#include <io.h>
#include <fcntl.h>
#include "Authorization.hpp"


int main()


{
	_setmode(_fileno(stdin), _O_U16TEXT);
	_setmode(_fileno(stdout), _O_U16TEXT);

	


	Start();
	CheckArrDeleter();

	delete[]loginArr;
	delete[]passArr;
	delete[]statusArr;
	delete[]userIdArr;
	delete[]fineArr;
	delete[]awardArr;

	if (isStorageCreated)
	{
		delete[]idArr;
		delete[]nameArr;
		delete[]countArr;
		delete[]priceArr;
	}
	return 0;
}


/*
	авторизация: ввод логина и пароля
	аккаунты: бд пользователей + функции. Суперадним, админ, пользователь
	продажи: покупка, оплата, чек
	склад: бд товаров, функции для работы с товарами
	служебные: все для работы программы



*/
