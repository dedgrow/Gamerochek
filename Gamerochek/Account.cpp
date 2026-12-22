#include "Accounts.hpp"


size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;


std::wstring* loginArr = new std::wstring[userSize]{ L"admin",L"user", L"user2" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin",L"user", L"user2" };
std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin",L"Admin", L"User" };
size_t* userIdArr = new size_t[userSize]{ 0, 1, 2 };

double* awardArr = new double [userSize] {0, 1, 2 };
double* fineArr = new double [userSize] {};

size_t maxLogin = 12;
size_t minLogin = 5;
size_t maxPass = 15;
size_t minPass = 6;



void ShowUsers(int mode)
{
	if (mode == 0)
	{
		system("cls");

		std::wcout << L"ID\tЛогин\tПароль\tРоль\tПродажи\tШтрафы\n";
		for (size_t i = 0; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << loginArr[i] << L"\t" << passArr[i] << L"\t" << statusArr[i] << L"\t" << awardArr[i] << L"\t" << fineArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}

	if (mode == 1)
	{
		system("cls");

		std::wcout << L"ID\tЛогин\tПароль\tРоль\tПродажи\tШтрафы\n";
		for (size_t i = 1; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << loginArr[i] << L"\t" << passArr[i] << L"\t" << statusArr[i] << L"\t" << awardArr[i] << L"\t" << fineArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}
}


void ChangeAccounts()
{
	std::wstring choose;

	while (true)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\t Редактор учетных записей\n\n";
		std::wcout << L"1 - Создать новый аккаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровни доступа\n";
		std::wcout << L"5 - Редактировать премии и штрафы сотрудников\n";
		std::wcout << L"6 - Удалить аккаунт\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateAccount();

		}
		else if (choose == L"2")
		{
			ShowUsers(); system("pause");
		}
		else if (choose == L"3")
		{
			ChangePass();
		}
		else if (choose == L"4")
		{
			ChangeStatus();
		}
		else if (choose == L"5")
		{
			std::wcout << L"Функция пока не реализована\n";
			Sleep(800);
		}
		else if (choose == L"6")
		{
			DeleteAccount();
		}
		else if (choose == L"0")
		{
			std::wcout << L"\nВыход из редактора склада\n\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}
	}
}

void ChangePass()
{
	std::wstring chooseId, choose, currentPass, newPass, virifyPass;
	int id = 0;

	while (true)
	{
		if (currentStatus == L"SuperAdmin")
		{
			ShowUsers();
		}
		else if (currentStatus == L"Admin")
		{
			ShowUsers(1);
		}
		else
		{
			std::wcerr << L"\n\n_CHANGE_PASS_ACCESS_ERROR_\n\n";
		}

		std::wcout << L"\n\n Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена изменения пароля\n\n";
			Sleep(1500);
			return;
		}

		else if (currentStatus == L"SuperAdmin" && IsNumber(chooseId))
		{
			id = ToInt(chooseId);
			if (id < 0 || id >= int(userSize))
			{
				Err(); continue;
			}
		}
		else
		{
			continue;
		}

		system("cls");
		std::wcout << L"Введите старый пароль: ";
		Getline(currentPass);
		std::wcout << L"Введите новый пароль: ";
		Getline(newPass);
		std::wcout << L"Подтвердите новый пароль: ";
		Getline(virifyPass);

		if (currentPass == passArr[id] && CheckPass(newPass) && newPass == virifyPass)
		{
			while (true)
			{
				system("cls");
				std::wcout << passArr[id] << L"-----> " << newPass << L"\n\n";
				std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
				Getline(choose);

				if (choose == L"1")
				{
					std::wcout << L"Пароль успешно изменен\n\n";
					passArr[id] = newPass;
					Sleep(1500);
					break;
				}
				else if (choose == L"2")
				{
					std::wcout << L"Отмена изменения пароля\n ";
					Sleep(1500);
					break;
				}
			}
		}
		else
		{	
			Err();	
		}
	}
}

void DeleteAccount()
{
	std::wstring chooseId, choose, pass, verifyPass;
	int id = 0;
	
	while (true)
	{
		ShowUsers(1);
		std::wcout << L"\n\n Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции удаления польщователя\n\n";
			Sleep(1500);
			return;
		}

		else if (IsNumber(chooseId))
		{
			id = ToInt(chooseId);
			if (id < 0 || id >= int(userSize))
			{
				Err(); 
				continue;
			}
			else if (id == 0 || (currentStatus == L"Admin" && statusArr[id] == L"Admin"))
			{
				std::wcout << L"Вы не можете удалить другого администратора\n\n";
				Sleep(1500);
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Удалить пользователя " << loginArr[id] << L"?\n";
					std::wcout << L"Введите свой пароль или \"exit\" : ";
					Getline(pass);

					if (pass == L"exit" || pass == L"Exit")
					{
						std::wcout << L"Отмена удаления пользователя\n\n";
						Sleep(1500);
						break;
					}
					std::wcout << L"Подтвердите свой пароль: ";
					Getline(verifyPass);

					if (pass == passArr[currentId] && pass == verifyPass)
					{
						std::wcout << L"Удаление пользователя";
						for (size_t i = 0; i < 5; i++)
						{
							Sleep(500);
							std::wcout << L" .";
						}
						Sleep(500);


						
						ArrDeleteByIndex(userIdArr, userSize, id);
						ArrDeleteByIndex(loginArr, userSize, id);
						ArrDeleteByIndex(passArr, userSize, id);
						ArrDeleteByIndex(statusArr, userSize, id);
						ArrDeleteByIndex(awardArr, userSize, id);
						ArrDeleteByIndex(fineArr, userSize, id);
						userSize--;
						

						for (size_t i = id; i < userSize; i++)
						{
							userIdArr[i] = i;
						}
						if (currentId > size_t(id))
						{
							currentId--;
						}


						std::wcout << L"\n\nАккаунт успешно удален\n\n";
						Sleep(1500);
						return;
						
					}
					else
					{
						Err();
					}
				}
			}
		}
	}

}


void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;

	while (true)
	{
		if (currentStatus != L"SuperAdmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}

		ShowUsers(1);

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"завершение операции изменения роли\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = ToInt(chooseId);
			if (id < 1 || id >= int(userSize))
			{
				Err();
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Введите роль пользователь иди \"exit\" для выхода: ";
					std::wcout << L"1 - Сотрудник\n";
					std::wcout << L"2 - Администратор\n";
					std::wcout << L"Ввод: \n";
					Getline(chooseStatus);
					if (chooseStatus == L"exit" || chooseStatus == L"Exit")
					{
						std::wcout << L"Отмена изменения роли\n\n";
						Sleep(1500);
						return;
					}
					else if (chooseStatus == L"1")
					{
						chooseStatus = L"User";
						break;
					}
					else if (chooseStatus == L"2")
					{
						std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
						Getline(choose);
						if (choose == passArr[0])
						{
							chooseStatus = L"Admin";
							break;
						}
					}
					else
					{
						Err();
					}
				}

				while (true)
				{
					system("cls");
					std::wcout << statusArr[id] << L"-----> " << chooseStatus << L"\n\n";
					std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
					Getline(choose);

					if (choose == L"1")
					{
						std::wcout << L"Роль успешно изменена\n\n";
						statusArr[id] = chooseStatus;
						Sleep(1500);
						break;
					}
					else if (choose == L"2")
					{
						std::wcout << L"Отмена изменения пароля\n ";
						Sleep(1500);
						break;
					}
				}
			}
		}
	}
}
void CreateAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;
	while (true)
	{
		while (true)
        {
            std::wcout << L"Новый логин или exit: ";
            Getline(chooseLogin);
            if (chooseLogin == L"exit") return;
            if (CheckLogin(chooseLogin)) break;
        }
        while (true)
        {
            std::wcout << L"Новый пароль или exit: ";
            Getline(choosePass);
            if (choosePass == L"exit") return;
            if (CheckPass(choosePass)) break;
        }
		
		while (true)
		{
			system("cls");
			std::wcout << L"Введите роль нового пользователь иди \"exit\" для выхода: ";
			std::wcout << L"1 - Сотрудник\n";
			std::wcout << L"2 - Администратор\n";
			std::wcout << L"Ввод: \n";
			Getline(chooseStatus);
			if (chooseStatus == L"exit" || chooseStatus == L"Exit")
			{
				std::wcout << L"Отмена создания учетной записи\n\n";
				Sleep(1500);
				return;
			}
			else if (chooseStatus == L"1")
			{
				chooseStatus = L"User";
				break;
			}
			else if (chooseStatus == L"2")
			{
				std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
				Getline(choose);
				if (choose == passArr[0])
				{
					chooseStatus = L"Admin";
					break;
				}
			}
			else
			{
				Err();
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Логин: " << chooseLogin << L"\n";
			std::wcout << L"Пароль: " << choosePass << L"\n";
			std::wcout << L"Роль: " << chooseStatus << L"\n";
			std::wcout << L"Подтвердить?\n1 - Да\n2 - Отмена\n\nВвод: ";
			Getline(choose);
			if (choose == L"1")
			{
				std::wcout << L"Создание учетной записи";
				for (size_t i = 0; i < 5; i++)
				{
					Sleep(500);
					std::wcout << L" .";
				}
				Sleep(500);

				ArrPushBack(userIdArr, userSize);
				ArrPushBack(loginArr, userSize);
				ArrPushBack(passArr, userSize);
				ArrPushBack(statusArr, userSize);
				ArrPushBack(fineArr, userSize);
				ArrPushBack(awardArr, userSize);
				userSize++;
				userIdArr[userSize - 1] = userSize - 1;
				loginArr[userSize - 1] = chooseLogin;
				passArr[userSize - 1] = choosePass;
				statusArr[userSize - 1] = chooseStatus;
				fineArr[userSize - 1] = 0.0;
				awardArr[userSize - 1] = 0.0;

				std::wcout << L"\n\nУчетная запись создана\n";
				Sleep(1500);
				return;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена создания новой учетной записи\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}
	}
	


}
bool CheckLogin(const std::wstring& login)
{
    if (login.size() < minLogin || login.size() > maxLogin)
    {
        std::wcout << L"Логин должен содержать от " << minLogin << L" до " << maxLogin << L" символов\n";
        return false;
    }
    if (!IsNotSame(login, loginArr, userSize))
    {
        std::wcout << L"Этот логин уже занят\n";
        return false;
    }
    int letters = 0;
    for (size_t i = 0; i < login.size(); i++)
    {
        wchar_t ch = login[i];
        bool smallLetter = ch >= L'a' && ch <= L'z';
        bool big = ch >= L'A' && ch <= L'Z';
        bool digit = ch >= L'0' && ch <= L'9';
        if (!smallLetter && !big && !digit)
        {
            std::wcout << L"В логине можно использовать только латинские буквы и цифры\n";
            return false;
        }
        if (smallLetter || big) letters++;
    }
    if (letters < 4)
    {
        std::wcout << L"В логине должно быть минимум четыре буквы\n";
        return false;
    }
    return true;
}

bool CheckPass(const std::wstring& pass)
{
    if (pass.size() < minPass || pass.size() > maxPass)
    {
        std::wcout << L"Пароль должен содержать от " << minPass << L" до " << maxPass << L" символов\n";
        return false;
    }
    int smallCount = 0, big = 0, digits = 0, symbols = 0;
    for (size_t i = 0; i < pass.size(); i++)
    {
        wchar_t ch = pass[i];
        if (ch >= L'a' && ch <= L'z') smallCount++;
        else if (ch >= L'A' && ch <= L'Z') big++;
        else if (ch >= L'0' && ch <= L'9') digits++;
        else if (ch >= L'!' && ch <= L'~') symbols++;
        else
        {
            std::wcout << L"Недопустимый символ пароля\n";
            return false;
        }
    }
    if (smallCount >= 3 && big >= 1 && digits >= 2 && symbols >= 1) return true;
    std::wcout << L"Нужно: три строчные буквы, одна заглавная, две цифры и спецсимвол\n";
    return false;
}

