#ifndef _SERVICE_HPP_
#define _SERVICE_HPP_
#include <iostream>
#include <string>
#include <Windows.h>
#include <cstdlib>
#include <ctime>

void Getline(std::wstring& str);
bool IsNumber(const std::wstring& str);
int ToInt(const std::wstring& str);
bool IsNotSame(const std::wstring& name, std::wstring* names, size_t count);
int IsNotSame(size_t id, size_t* ids, size_t count);
void Err();

void FillArray(size_t* source, size_t* target, size_t size);
void FillArray(double* source, double* target, size_t size);
void FillArray(std::wstring* source, std::wstring* target, size_t size);

void ArrPushBack(size_t*& arr, size_t size);
void ArrPushBack(double*& arr, size_t size);
void ArrPushBack(std::wstring*& arr, size_t size);

void ArrDeleteByIndex(size_t*& arr, size_t size, size_t index);
void ArrDeleteByIndex(double*& arr, size_t size, size_t index);
void ArrDeleteByIndex(std::wstring*& arr, size_t size, size_t index);

#endif

