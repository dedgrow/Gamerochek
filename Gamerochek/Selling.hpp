#ifndef _SELLINGS_HPP_
#define _SELLINGS_HPP_

#include "Storage.hpp"

extern size_t checkSize;
extern size_t* idArrCheck;
extern std::wstring* nameArrCheck;
extern size_t* countArrCheck;
extern double* priceArrCheck;
extern double* totalPriceArrCheck;

extern double cashIncome;
extern double nonCashIncome;
extern double CashBox;

void Selling();
bool PayOrder(double total);
void SalesReport();
void PrintCheck(const double& totalSum);
void CheckArrDeleter();

#endif // !_SELLINGS_HPP_

