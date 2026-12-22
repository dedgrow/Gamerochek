#include "Authorization.hpp"

void Start()
{
	srand(static_cast<unsigned int>(time(NULL)));
	while (true)
	{
		if (Login())
		{
			
			if (currentStatus == L"SuperAdmin")
			{
				if (!isStorageCreated)
				{
					std::wstring choose;
					while (true)
					{
						system("cls");
						std::wcout << L"Выберите склад для Gamerochek:\n";
						std::wcout << L"1 - Использовать готовый склад\n";
						std::wcout << L"2 - Создать пустой склад\n";
						std::wcout << L"Ввод: ";
						Getline(choose);
						if (choose == L"1")
						{
							CreateStorage(0);
							break;
						}
						else if (choose == L"2")
						{
							CreateStorage(1);
							break;
						}
						else
						{
							Err();
						}
					}
				}
				SuperAdminMenu();
			}
			else if (currentStatus == L"Admin")
			{
				if (!isStorageCreated) CreateStorage();
				AdminMenu();
			}
			else if (currentStatus == L"User")
			{
				if (!isStorageCreated) CreateStorage();
				UserMenu();
			}
			else
			{
				std::wcerr << L"_CURRENT_STATIS_LOGIN_ERROR_";
			}
		}
		else
		{
			return;
		}
	}	
}

bool Login()
{
	std::wstring login, pass;
	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\n\n\n\t\t\t\t\t Добро пожаловать!";
		std::wcout << L"\n\n\t\t\t\t\t   Gamerochek\n";
		std::wcout << L"Введите логин или \"exit\" для выхода: ";

		Getline(login);
		if (login == L"exit" || login == L"Exit")
		{
			return false;
		}
		else
		{
			std::wcout << L"Введите пароль: ";
			Getline(pass);
			for (size_t i = 0; i < userSize; i++)
			{
				if (login == loginArr[i] && pass == passArr[i])
				{
					std::wcout << L"Добро пожаловать " << loginArr[i] << L"\n";
					std::wcout << L"Ваш уровень доступа: " << statusArr[i] << L"\n";
					currentId = userIdArr[i];
					Sleep(2000);
					currentStatus = statusArr[i];
					return true;
				}
			}
			std::wcout << L"Неверный логин или пароль. Повторите попытку\n\n";
			Sleep(1500);
		}
	}
}

void SuperAdminMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t Меню Супер Адмистратора\n\n";
		std::wcout << L"1 - Начать продажу\n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Пополнить товары\n";
		std::wcout << L"4 - Списать товары\n";
		std::wcout << L"5 - Изменить цены\n";
		std::wcout << L"6 - Редактировать склад\n";
		std::wcout << L"7 - Редактирование сотрудников\n";
		std::wcout << L"8 - Отчет о выручке\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			Selling();
		}
		else if (choose == L"2")
		{
			ShowStorage(); system("pause");
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			AddProduct();
		}
		else if (choose == L"4" && sizeSt > 0)
		{
			RemoveProduct();
		}
		else if (choose == L"5" && sizeSt > 0)
		{
			ChangePrice();
		}
		else if (choose == L"6")
		{
			ChangeStorage();
		}
		else if (choose == L"7")
		{
			ChangeAccounts();
		}
		else if (choose == L"8")
		{
			SalesReport();
		}
		else if (choose == L"0")
		{
			return;
		}
		else
		{
			Err();
		}
	}
}

void AdminMenu()
{
    std::wstring choose;
    while (true)
    {
        system("cls");
        std::wcout << L"Администратор Gamerochek\n1 - Продажа\n2 - Склад\n3 - Пополнение\n4 - Списание\n5 - Отчёт\n0 - Выход\n";
        Getline(choose);
        if (choose == L"0") return;
        else if (choose == L"1") Selling();
        else if (choose == L"2") { ShowStorage(); system("pause"); }
        else if (choose == L"3" && sizeSt > 0) AddProduct();
        else if (choose == L"4" && sizeSt > 0) RemoveProduct();
        else if (choose == L"5") SalesReport();
        else Err();
    }
}

void UserMenu()
{
    std::wstring choose;
    while (true)
    {
        system("cls");
        std::wcout << L"Сотрудник Gamerochek\n1 - Продажа\n2 - Каталог\n0 - Выход\n";
        Getline(choose);
        if (choose == L"0") return;
        else if (choose == L"1") Selling();
        else if (choose == L"2") { ShowStorage(); system("pause"); }
        else Err();
    }
}

