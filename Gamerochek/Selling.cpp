#include "Selling.hpp"
#include <cmath>
#include <iomanip>

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double CashBox = 5000;


double SumDiscount(double sum)
{
    if (sum >= 1000) return std::round(sum * 10) / 100;
    return 0;
}

double GameDiscount()
{
    double discount = 0;
    for (size_t i = 0; i < checkSize; i++)
    {
        if (nameArrCheck[i] != L"Бахилы" && countArrCheck[i] >= 3)
            discount += totalPriceArrCheck[i] * 0.05;
    }
    return std::round(discount * 100) / 100;
}

bool AddBahily(double& totalSum)
{
    for (size_t i = 0; i < checkSize; i++)
        if (nameArrCheck[i] == L"Бахилы") return true;

    size_t index = sizeSt;
    for (size_t i = 0; i < sizeSt; i++)
        if (nameArr[i] == L"Бахилы") index = i;

    if (index == sizeSt || countArr[index] == 0)
    {
        std::wcout << L"Бахил нет на складе. Продажа отменена.\n";
        return false;
    }

    std::wstring choose;
    while (true)
    {
        std::wcout << L"Добавить бахилы за " << priceArr[index] << L" руб.? 1 - Да, 2 - Нет: ";
        Getline(choose);
        if (choose == L"1" || choose == L"2") break;
        Err();
    }
    double price = priceArr[index];
    if (choose == L"2") price *= 2;

    ArrPushBack(idArrCheck, checkSize);
    ArrPushBack(nameArrCheck, checkSize);
    ArrPushBack(countArrCheck, checkSize);
    ArrPushBack(priceArrCheck, checkSize);
    ArrPushBack(totalPriceArrCheck, checkSize);
    checkSize++;
    idArrCheck[checkSize - 1] = idArr[index];
    nameArrCheck[checkSize - 1] = nameArr[index];
    countArrCheck[checkSize - 1] = 1;
    priceArrCheck[checkSize - 1] = price;
    totalPriceArrCheck[checkSize - 1] = price;
    countArr[index]--;
    currentStorageSize--;
    totalSum += price;
    return true;
}

void Selling()
{
	std::wstring chooseId, chooseCount;
	size_t count = 0;
	int id = 0;
	bool isSellingBegin = false;
	double totalSum = 0;

	while (true)
	{
		ShowStorage();
		std::wcout << L"Введите ID товара для покупки или \"exit\" для завершения покупок: ";
		Getline(chooseId);

		if ((chooseId == L"exit" || chooseId == L"Exit") && !isSellingBegin)
		{
			std::wcout << L"Выход без покупок\n\n";
			Sleep(1500);
			return;
		}
		else if (chooseId == L"exit" || chooseId == L"Exit")
		{
			bool ready = AddBahily(totalSum);
			double discount1 = 0;
			double discount2 = 0;
			if (ready)
			{
				discount1 = SumDiscount(totalSum);
				discount2 = GameDiscount();
				totalSum = std::round((totalSum - discount1 - discount2) * 100) / 100;
				PrintCheck(totalSum);
				std::wcout << L"Скидка за сумму: " << discount1
					<< L"\nСкидка за 3 одинаковые игры: " << discount2 << L"\n";
			}
			if (ready && PayOrder(totalSum))
			{
				std::wcout << L"Оплата принята. Спасибо за покупку!\n";
				CheckArrDeleter();
				system("pause");
				return;
			}
			for (size_t i = 0; i < checkSize; i++)
			{
				for (size_t j = 0; j < sizeSt; j++)
				{
					if (idArr[j] == idArrCheck[i])
					{
						countArr[j] += countArrCheck[i];
						currentStorageSize += countArrCheck[i];
						break;
					}
				}
			}
			CheckArrDeleter();
			std::wcout << L"Покупка отменена. Товары возвращены на склад.\n";
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = ToInt(chooseId) - 1;
			if (id < 0 || id >= int(sizeSt))
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара для покупки или \"0\" для выбора другого товара: ";
				Getline(chooseCount);
				if (chooseCount == L"0")
				{
					std::wcout << L"Отмена\n";
					Sleep(500);
				}
				else if (IsNumber(chooseCount))
				{
					count = ToInt(chooseCount);
					if (count < 1 || count > countArr[id])
					{
						std::wcout << L"Ошибка кол-ва. Осталось на складе: " << countArr[id] << L"\n";
						Sleep(1500);
					}
					else
					{
						int checkId = IsNotSame(id, idArrCheck, checkSize);
						if (checkId < 0)
						{
							ArrPushBack(idArrCheck, checkSize);
							ArrPushBack(nameArrCheck, checkSize);
							ArrPushBack(countArrCheck, checkSize);
							ArrPushBack(priceArrCheck, checkSize);
							ArrPushBack(totalPriceArrCheck, checkSize);

							checkSize++;

							idArrCheck[checkSize - 1] = idArr[id];
							nameArrCheck[checkSize - 1] = nameArr[id];
							countArrCheck[checkSize - 1] = count;
							priceArrCheck[checkSize - 1] = priceArr[id];
							totalPriceArrCheck[checkSize - 1] = priceArr[id] * count;
							countArr[id] -= count;
							currentStorageSize -= count;
							totalSum += priceArr[id] * count;
						}
						else
						{
							countArrCheck[checkId] += count;
							totalPriceArrCheck[checkId] += count * priceArr[id];
							countArr[id] -= count;
							currentStorageSize -= count;
							totalSum += count * priceArr[id];
						}
						std::wcout << L"Товар добавлен в чек\n";
						Sleep(800);
						if (!isSellingBegin)
						{
							isSellingBegin = true;
						}
					}
				}

			}
		}
	}
}

void PrintCheck(const double& totalSum)
{
	std::wcout << std::fixed << std::setprecision(2);
	std::wcout << L"№ ID\t" << L"Название игры\t\t"
		<< L"Цена за ед. \t" << L"Кол-во\t\t" << L"Итого\n\n";
	for (size_t i = 0; i < checkSize; i++)
	{
		std::wcout << i + 1 << L"  " << idArrCheck[i] << L"\t" <<  nameArrCheck[i] << L"\t" <<  priceArrCheck[i] << L"\t\t" << countArrCheck[i] << L"\t\t"
			<< totalPriceArrCheck[i] << L"\n";
	}
	std::wcout << L"\n\n\tИтого к оплате: " << totalSum << L"\n\n";
}

void CheckArrDeleter()
{
	delete[]idArrCheck;
	delete[]nameArrCheck;
	delete[]countArrCheck;
	delete[]priceArrCheck;
	delete[]totalPriceArrCheck;

	idArrCheck = nullptr;
	nameArrCheck = nullptr;
	countArrCheck = nullptr;
	priceArrCheck = nullptr;
	totalPriceArrCheck = nullptr;

	checkSize = 0;
}


bool PayOrder(double total)
{
    total = std::round(total * 100) / 100;
    std::wstring choose, money;
    while (true)
    {
        std::wcout << L"1 - Наличные\n2 - Карта\n0 - Отмена покупки\nВвод: ";
        Getline(choose);
        if (choose == L"0") return false;
        if (choose == L"2")
        {
            nonCashIncome += total;
            return true;
        }
        if (choose == L"1")
        {
            std::wcout << L"Введите сумму наличными (целые рубли): ";
            Getline(money);
            if (!IsNumber(money)) continue;
            double paid = ToInt(money);
            if (paid < total || paid - total > CashBox)
            {
                std::wcout << L"Недостаточно денег или сдачи.\n";
                continue;
            }
            std::wcout << L"Сдача: " << paid - total << L"\n";
            CashBox += total;
            cashIncome += total;
            return true;
        }
        Err();
    }
}

void SalesReport()
{
    std::wcout << L"\nОтчёт Gamerochek\nНаличные продажи: " << cashIncome
        << L"\nПродажи по карте: " << nonCashIncome
        << L"\nОбщая выручка: " << cashIncome + nonCashIncome
        << L"\nДеньги в кассе: " << CashBox << L"\n";
    system("pause");
}

