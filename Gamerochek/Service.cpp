#include "Service.hpp"

void Getline(std::wstring& str)
{
    std::getline(std::wcin, str);
}

bool IsNumber(const std::wstring& str)
{
    if (str.empty() || str.size() > 9)
    {
        std::wcout << L"Введите число от 0 до 999999999\n";
        return false;
    }
    for (size_t i = 0; i < str.size(); i++)
    {
        if (str[i] < L'0' || str[i] > L'9')
        {
            std::wcout << L"Нужно ввести только цифры\n";
            return false;
        }
    }
    return true;
}

int ToInt(const std::wstring& str)
{
    int number = 0;
    for (size_t i = 0; i < str.size(); i++)
    {
        number = number * 10 + (str[i] - L'0');
    }
    return number;
}

bool IsNotSame(const std::wstring& name, std::wstring* names, size_t count)
{
    for (size_t i = 0; i < count; i++)
    {
        if (names[i] == name) return false;
    }
    return true;
}

int IsNotSame(size_t id, size_t* ids, size_t count)
{
    for (size_t i = 0; i < count; i++)
    {
        if (ids[i] == id + 1) return static_cast<int>(i);
    }
    return -1;
}

void Err()
{
    std::wcout << L"Некорректный ввод\n";
    Sleep(800);
}

void FillArray(size_t* source, size_t* target, size_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        target[i] = source[i];
    }
}

void ArrPushBack(size_t*& arr, size_t size)
{
    size_t* temp = new size_t[size + 1];
    for (size_t i = 0; i < size; i++)
    {
        temp[i] = arr[i];
    }
    delete[] arr;
    arr = temp;
}

void ArrDeleteByIndex(size_t*& arr, size_t size, size_t index)
{
    size_t* temp = new size_t[size - 1];
    size_t j = 0;
    for (size_t i = 0; i < size; i++)
    {
        if (i != index)
        {
            temp[j] = arr[i];
            j++;
        }
    }
    delete[] arr;
    arr = temp;
}

void FillArray(double* source, double* target, size_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        target[i] = source[i];
    }
}

void ArrPushBack(double*& arr, size_t size)
{
    double* temp = new double[size + 1];
    for (size_t i = 0; i < size; i++)
    {
        temp[i] = arr[i];
    }
    delete[] arr;
    arr = temp;
}

void ArrDeleteByIndex(double*& arr, size_t size, size_t index)
{
    double* temp = new double[size - 1];
    size_t j = 0;
    for (size_t i = 0; i < size; i++)
    {
        if (i != index)
        {
            temp[j] = arr[i];
            j++;
        }
    }
    delete[] arr;
    arr = temp;
}

void FillArray(std::wstring* source, std::wstring* target, size_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        target[i] = source[i];
    }
}

void ArrPushBack(std::wstring*& arr, size_t size)
{
    std::wstring* temp = new std::wstring[size + 1];
    for (size_t i = 0; i < size; i++)
    {
        temp[i] = arr[i];
    }
    delete[] arr;
    arr = temp;
}

void ArrDeleteByIndex(std::wstring*& arr, size_t size, size_t index)
{
    std::wstring* temp = new std::wstring[size - 1];
    size_t j = 0;
    for (size_t i = 0; i < size; i++)
    {
        if (i != index)
        {
            temp[j] = arr[i];
            j++;
        }
    }
    delete[] arr;
    arr = temp;
}


