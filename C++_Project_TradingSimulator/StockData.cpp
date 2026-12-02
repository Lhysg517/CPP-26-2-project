#include "StockData.h"
#include <iostream>

// [생성자, 범위 지정 연산자]
StockData::StockData(std::string name)
{
    // [대입 연산자, 멤버 변수 초기화]
    stockName = name;
    priceCount = 0;
}

// [멤버 함수, 조건문, 논리 연산자]
void StockData::addPrice(double p)
{
    if (priceCount < 30 && p > 0)
    {
        // [배열 인덱스, 증가 연산자]
        prices[priceCount] = p;
        priceCount++;
    }
    else
    {
        std::cout << "Add Price Failed: Invalid Price or Full Array"
                  << std::endl;
    }
}

// [const 멤버 함수, for 반복문]
void StockData::printInfo() const
{
    std::cout << "Stock Name: " << stockName << std::endl;

    for (int i = 0; i < priceCount; i++)
    {
        std::cout << "Day " << i + 1
                  << " Price: " << prices[i]
                  << std::endl;
    }
}

// [멤버 함수, 매개변수, 반환형]
double StockData::calculateMA(int period) const
{
    // [조건문, 논리 OR]
    if (period <= 0 || period > priceCount)
    {
        std::cout << "MA Failed: Invalid Period"
                  << std::endl;
        return 0;
    }

    // [지역 변수, for 반복문, 복합 대입 연산자]
    double sum = 0;

    for (int i = priceCount - period; i < priceCount; i++)
    {
        sum += prices[i];
    }

    // [반환문, 산술 연산자]
    return sum / period;
}

// [멤버 함수, 배열 인덱스, 조건문]
double StockData::calculateMAAt(int endIndex, int period) const
{
    if (endIndex < 0 ||
        endIndex >= priceCount ||
        period <= 0 ||
        endIndex + 1 < period)
    {
        std::cout << "Historical MA Failed: Invalid Input"
                  << std::endl;
        return 0;
    }

    // [지역 변수, 반복문, 복합 대입 연산자]
    double sum = 0;

    for (int i = endIndex - period + 1;
         i <= endIndex; i++)
    {
        sum += prices[i];
    }

    return sum / period;
}

// [멤버 함수, 배열 인덱스, 조건문]
double StockData::getPriceAt(int index) const
{
    if (index < 0 || index >= priceCount)
    {
        std::cout << "Price Lookup Failed: Invalid Index"
                  << std::endl;
        return 0;
    }

    return prices[index];
}

// 12월 2일 추가
// [접근자, const 멤버 함수, 반환문]
int StockData::getPriceCount() const
{
    return priceCount;
}