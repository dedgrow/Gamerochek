#include "Storage.hpp"

size_t sizeSt = 0;
size_t* idArr = nullptr;
std::wstring* nameArr = nullptr;
size_t* countArr = nullptr;
double* priceArr = nullptr;
bool isStorageCreated = false;

size_t maxStorageSize = 5000;
size_t currentStorageSize = 0;

double maxPrice = 100000;

void CreateStorage(int mode)
{
	if (mode == 0 && !isStorageCreated)
	{
		const size_t staticSize = 11;

		size_t idArrStatic[staticSize]{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
		std::wstring nameArrStatic[staticSize]
		{
			L"Cyberpunk 2077", L"Elden Ring", L"Minecraft", L"Red Dead Redemption 2", L"Hogwarts Legacy",
			L"Baldur's Gate 3", L"The Witcher 3: Wild Hunt", L"Stardew Valley", L"Hollow Knight", L"Terraria", L"Бахилы",
		};
		size_t countArrStatic[staticSize]{ 14, 30, 9, 18, 23, 7, 22, 40, 10, 3, 100 };
		double priceArrStatic[staticSize]{ 149.9, 210.1, 90.6, 200.2, 150.5,100.2,
		50.3, 70.7, 300.2, 149.5, 10 };

		sizeSt = staticSize;
		idArr = new size_t[sizeSt];
		nameArr = new std::wstring[sizeSt];
		countArr = new size_t[sizeSt];
		priceArr = new double[sizeSt];

		FillArray(idArrStatic, idArr, sizeSt);
		FillArray(nameArrStatic, nameArr, sizeSt);
		FillArray(countArrStatic, countArr, sizeSt);
		FillArray(priceArrStatic, priceArr, sizeSt);

		for (size_t i = 0; i < sizeSt; i++)
		{
			currentStorageSize += countArrStatic[i];
		}
		isStorageCreated = true;
	}
	else if (mode == 1 && !isStorageCreated)
	{
		sizeSt = 0;
		currentStorageSize = 0;
		isStorageCreated = true;

		std::wcout << L"Создан новый пустой склад.\n";
		std::wcout << L"Добавляйте игры по одной. Для завершения введите exit.\n";
		AddNewProduct();
        bool hasBahily = false;
        for (size_t i = 0; i < sizeSt; i++)
            if (nameArr[i] == L"Бахилы") hasBahily = true;
        if (!hasBahily)
        {
            ArrPushBack(idArr, sizeSt);
            ArrPushBack(nameArr, sizeSt);
            ArrPushBack(countArr, sizeSt);
            ArrPushBack(priceArr, sizeSt);
            sizeSt++;
            idArr[sizeSt - 1] = sizeSt;
            nameArr[sizeSt - 1] = L"Бахилы";
            size_t count = maxStorageSize - currentStorageSize;
            if (count > 100) count = 100;
            if (count == 0)
            {
                count = 1;
                maxStorageSize++;
            }
            countArr[sizeSt - 1] = count;
            priceArr[sizeSt - 1] = 10;
            currentStorageSize += count;
        }
	}
	else
	{
		std::wcout << L"Склад уже создан\n\n";
		Sleep(1500);
	}
}

void ShowStorage(int mode)
{
	if (mode == 0)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\t Игры Gamerochek \n\n";

		std::wcout << L"ID\t" << L"Название игры\t\t"
			<< L"Кол-во\t" << L"Цена\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << nameArr[i]
				<< L"\t" << countArr[i] << L"\t" << priceArr[i] << L"\n";
		}
		std::wcout << L"\n\n";

		


	}
	else if (mode == 1)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\t Пополнение товаров \n\n";

		std::wcout << L"ID\t" << L"Название игры\t\t"
			<< L"Кол-во\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << nameArr[i]
				<< L"\t" << countArr[i] << L"\t" << priceArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
		std::wcout << L"Свободного места " << maxStorageSize - currentStorageSize << L" из "
			<< maxStorageSize << L"\n\n";
	}
	else if (mode == 2)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\t Списание товаров \n\n";

		std::wcout << L"ID\t" << L"Название игры\t\t"
			<< L"Кол-во\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << nameArr[i]
				<< L"\t" << countArr[i] << L"\t" << priceArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
		std::wcout << L"Свободного места " << maxStorageSize - currentStorageSize << L" из "
			<< maxStorageSize << L"\n\n";
	}
	else if (mode == 3)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\t Изменение цен \n\n";

		std::wcout << L"ID\t" << L"Название игры\t\t"
			<< L"Кол-во\t" << L"Цена\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << nameArr[i]
				<< L"\t" << priceArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}
	else if (mode == 4)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\t Переиминование \n\n";

		std::wcout << L"ID\t" << L"Название игры\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << nameArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}
	else if (mode == 5)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\t Изменение цен \n\n";

		std::wcout << L"ID\t" << L"Название игры\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << nameArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}

}

void AddProduct()
{
	std::wstring chooseId, chooseCount, choose;
	while (true)
	{
		ShowStorage(1);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"завершение операции пополения товара\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = ToInt(chooseId) - 1;
			if (id < 0 || id >= int(sizeSt))
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара для пополнения: ";
				Getline(chooseCount);
				if (IsNumber(chooseCount))
				{
					size_t count = ToInt(chooseCount);
					if (count == 0 || count > maxStorageSize - currentStorageSize)
					{
						std::wcout << L"Некорректное кол-во! На складе осталось " <<
							maxStorageSize - currentStorageSize << L" свободных мест\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							system("cls");
							std::wcout << nameArr[id] << L"\t" << countArr[id] << L"-----> "
								<< countArr[id] + count << L"\n\n";
							std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
							Getline(choose);

							if (choose == L"1")
							{
								std::wcout << L"Товар успешно пополнен\n\n";
								countArr[id] += count;
								currentStorageSize += count;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << L"Отмена пополнения " << nameArr[id] << L"\n";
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
			}
		}
	}
}

void RemoveProduct()
{
	std::wstring chooseId, chooseCount, choose;

	while (true)
	{
		ShowStorage(2);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"завершение операции списания товара\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = ToInt(chooseId) - 1;
			if (id < 0 || id >= int(sizeSt))
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара для списания: ";
				Getline(chooseCount);
				if (IsNumber(chooseCount))
				{
					size_t count = ToInt(chooseCount);
					if (count == 0 || count > countArr[id])
					{
						std::wcout << L"Некорректное кол-во! На складе осталось " <<
							countArr[id] << L"ед. товара";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							system("cls");
							std::wcout << nameArr[id] << L"\t" << countArr[id] << L"-----> "
								<< countArr[id] - count << L"\n\n";
							std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
							Getline(choose);

							if (choose == L"1")
							{
								std::wcout << L"Товар успешно списан\n\n";
								countArr[id] -= count;
								currentStorageSize -= count;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << L"Отмена списания " << nameArr[id] << L"\n";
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
			}
		}
	}

}

void ChangePrice()
{
	std::wstring chooseId, сhoosePrice, choose;
	while (true)
	{
		ShowStorage(3);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"завершение операции изменения цен\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = ToInt(chooseId) - 1;
			if (id < 0 || id >= int(sizeSt))
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите новую стоимость товара: ";
				Getline(сhoosePrice);
				if (IsNumber(сhoosePrice))
				{
					double price = ToInt(сhoosePrice);
					if (price < 0 || price > maxPrice)
					{
						std::wcout << L"Некорректная цена! Максимально возможная цена " <<
							maxPrice << L" рублей\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							system("cls");
							std::wcout << nameArr[id] << L"\t" << priceArr[id] << L"-----> "
								<< price << L"\n\n";
							std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
							Getline(choose);

							if (choose == L"1")
							{
								std::wcout << L"Успешное изменение цены\n\n";
								priceArr[id] = price;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << L"Отмена пополнения " << nameArr[id] << L"\n";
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
			}
		}
	}
}

void ChangeStorage()
{
	std::wstring choose;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t Меню Супер Адмистратора\n\n";
		std::wcout << L"1 - Добавить новый товар\n";
		std::wcout << L"2 - Изменить название товара\n";
		std::wcout << L"3 - Удаление товара\n";
		std::wcout << L"4 - Изменить лимиты склада\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			AddNewProduct();

		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ChangeProductName();
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			 DeleteProduct();
		}
		else if (choose == L"4")
		{
			ChangeStorageLimits();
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

void AddNewProduct()
{
	std::wstring chooseName, chooseCount, choosePrice, choose;
	size_t count = 0;
	double price = 0;

	while (true)
	{
		if (currentStorageSize >= maxStorageSize)
		{
			std::wcout << L"На складе больше нет свободного места.\n";
			Sleep(1500);
			return;
		}

		while (true)
		{
			system("cls");

			std::wcout << L"Введите название нового товара или \"exit\" для выхода: ";
			Getline(chooseName);
			if (chooseName == L"exit" || chooseName == L"Exit")
			{
				std::wcout << L"Отмена добавления нового товара\n\n";
				Sleep(1500);
				return;
			}
			if (chooseName.size() > 40 || chooseName.size() < 3)
			{
				std::wcout << L"Ошибка длины названия товара\nДопустимое значение от 3 до 40 символов\n\n";
				Sleep(1500);
				continue;
			}
			if (IsNotSame(chooseName, nameArr, sizeSt))
			{
				break;
			}
			else
			{
				std::wcout << L"Данный товар уже есть на складе\n\n";
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Свободного места " << maxStorageSize - currentStorageSize << L" из "
				<< maxStorageSize << L"\n\n";
			std::wcout << L"Введите кол-во нового товара или \"exit\" для выхода: ";
			Getline(chooseCount);
			if (chooseCount == L"exit" || chooseCount == L"Exit")
			{
				std::wcout << L"Отмена добавления нового товара\n\n";
				Sleep(1500);
				return;
			}
			if (IsNumber(chooseCount))
			{
				count = ToInt(chooseCount);
				if (count == 0 || count > maxStorageSize - currentStorageSize)
				{
					std::wcout << L"Некорректное кол-во! На складе осталось " <<
						maxStorageSize - currentStorageSize << L" свободных мест\n\n";
					Sleep(2000);
				}
				else
				{
					break;
				}
			}
		}

		while (true)
		{
			std::wcout << L"Введите цену нового товара или \"exit\" для выхода: ";
			Getline(choosePrice);
			if (choosePrice == L"exit" || choosePrice == L"Exit")
			{
				std::wcout << L"Отмена добавления нового товара\n\n";
				Sleep(1500);
				return;
			}
			if (IsNumber(choosePrice))
			{
				price = ToInt(choosePrice);
				if (price < 0 || price > maxPrice)
				{
					std::wcout << L"Некорректная цена! Максимально возможная цена " <<
						maxPrice << L" рублей\n\n";
					Sleep(2000);
				}
				else
				{
					break;
				}
			}
		}

		while (true)
		{
			system("cls");
			
			std::wcout << L"Новый товар: " << chooseName << L"\n";
			std::wcout << L"Кол-во: " << count << L"\n";
			std::wcout << L"Цена: " << price << L"\n\n";
			std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
			Getline(choose);

			if (choose == L"1")
			{
				std::wcout << L"Загрузка новых данных в базу данных...";
				Sleep(2000);
				ArrPushBack(idArr, sizeSt);
				ArrPushBack(nameArr, sizeSt);
				ArrPushBack(countArr, sizeSt);
				ArrPushBack(priceArr, sizeSt);
				sizeSt++;
				idArr[sizeSt - 1] = sizeSt;
				nameArr[sizeSt - 1] = chooseName;
				countArr[sizeSt - 1] = count;
				priceArr[sizeSt - 1] = price;
				currentStorageSize += count;
				// :0
				std::wcout << L"\n\nНовый товар успешно добавлен!\n\n";
				Sleep(1500);
				break;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена\n\n";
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
void ChangeProductName()
{
	std::wstring chooseId, chooseName, choose;
	while (true)
	{
		ShowStorage(4);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"завершение операции переиминования товара\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = ToInt(chooseId) - 1;
			if (id < 0 || id >= int(sizeSt))
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите новое название товара: ";
				Getline(chooseName);
				if (chooseName.size() > 40 || chooseName.size() < 3)
				{
					std::wcout << L"Ошибка длины названия товара\nДопустимое значение от 3 до 40 символов\n\n";
						Sleep(1500);
						continue;
				}
				if (!IsNotSame(chooseName, nameArr, sizeSt))
				{
					std::wcout << L"Данный товар уже есть на складе\n\n";
				}
				else
				{
					while (true)
					{
						system("cls");
						std::wcout << nameArr[id] << L"\t" << L"-----> "
							<< chooseName << L"\n\n";
						std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
						Getline(choose);

						if (choose == L"1")
						{
							nameArr[id] = chooseName;
							std::wcout << L"Товар успешно переиминован\n\n";
							Sleep(1500);
							break;
						}
						else if (choose == L"2")
						{
							std::wcout << L"Отмена переиминования" << nameArr[id] << L"\n";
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
		}
	}
}
void DeleteProduct()
{
	std::wstring chooseId, pass;
	while (true)
	{
		ShowStorage(5);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"завершение операции удаления товара\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = ToInt(chooseId) - 1;
			if (id < 0 || id >= int(sizeSt))
			{
				Err();
			}
			else
			{
				std::wcout << L"Подтвердите удаление товара:  " << nameArr[id] <<
					L"\nВведите пароль Супер Админа: ";
				Getline(pass);
				
				if (pass == passArr[0])
				{
					std::wcout << L"Удаление товара";
					for (size_t i = 0; i < 5; i++)
					{
						Sleep(500);
						std::wcout << L" .";
					}
					Sleep(500);


					currentStorageSize -= countArr[id];
					ArrDeleteByIndex(idArr, sizeSt, id);
					ArrDeleteByIndex(nameArr, sizeSt, id);
					ArrDeleteByIndex(countArr, sizeSt, id);
					ArrDeleteByIndex(priceArr, sizeSt, id);
					sizeSt--;
					for (size_t i = id; i < sizeSt; i++)
					{
						idArr[i] = i + 1;
					}
					std::wcout << L"\n\nТовар успешно удален\n\n";
					Sleep(1500);
					if (sizeSt < 1)
					{
						std::wcout << L"Склад пуст\n\n";
						Sleep(1000);
						return;
					}
				}
				else
				{
					Err();
				}
			}
		}
	}
}
void ChangeStorageLimits()
{
	std::wstring choose;
	std::wcout << L"Новая вместимость склада: ";
	Getline(choose);
	if (IsNumber(choose) && ToInt(choose) >= int(currentStorageSize) && ToInt(choose) > 0)
		maxStorageSize = ToInt(choose);
	else Err();
}

