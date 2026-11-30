
#include "StockData.h"
#include <iostream>

// [생성자, 범위 지정 연산자]
StockData::StockData(std::string name)
{
    // [대입 연산자, 멤버 변수 초기화]
    stockName = name;
    priceCount = 0;
}

// [멤버 함수, 매개변수]
void StockData::addPrice(double p)
{
    // [조건문, 비교 연산자, 논리 AND]
    if (priceCount < 30 && p > 0)
    {
        // [배열, 인덱스, 대입 연산자]
        prices[priceCount] = p;

        // [증가 연산자]
        priceCount++;
    }
    else
    {
        // [표준 출력]
        std::cout
            << "Add Price Failed: Invalid Price or Full Array"
            << std::endl;
    }
}

// [멤버 함수, const]
void StockData::printInfo() const
{
    // [표준 출력, 문자열]
    std::cout << "Stock Name: "
              << stockName << std::endl;

    // [for 반복문, 지역 변수, 비교 연산자, 증가 연산자]
    for (int i = 0; i < priceCount; i++)
    {
        // [배열 접근, 산술 연산자]
        std::cout << "Day " << i + 1
                  << " Price: " << prices[i]
                  << std::endl;
    }
}

// [멤버 함수, 반환형, 매개변수, const]
double StockData::calculateMA(int period) const
{
    // [조건문, 비교 연산자, 논리 OR]
    if (period <= 0 || period > priceCount)
    {
        std::cout << "MA Failed: Invalid Period"
                  << std::endl;

        // [반환문]
        return 0;
    }

    // [지역 변수, 초기화]
    double sum = 0;

    // [for 반복문, 배열]
    for (int i = priceCount - period;
         i < priceCount; i++)
    {
        // [복합 대입 연산자]
        sum += prices[i];
    }

    // [반환문, 산술 연산자]
    return sum / period;
}

// [11월 29일 추가, 멤버 함수, 매개변수, const]
double StockData::calculateMAAt(
    int endIndex, int period) const
{
    // [조건문, 비교 연산자, 논리 OR]
    if (endIndex < 0 ||
        endIndex >= priceCount ||
        period <= 0 ||
        endIndex + 1 < period)
    {
        std::cout
            << "Historical MA Failed: Invalid Input"
            << std::endl;

        return 0;
    }

    // [지역 변수]
    double sum = 0;

    // [for 반복문, 배열 인덱스, 산술 연산자]
    for (int i = endIndex - period + 1;
         i <= endIndex; i++)
    {
        // [복합 대입 연산자]
        sum += prices[i];
    }

    // [반환문, 산술 연산자]
    return sum / period;
}

// [11월 30일 추가, 멤버 함수, 범위 지정 연산자, const]
double StockData::getPriceAt(int index) const
{
    // [조건문, 비교 연산자, 논리 OR]
    if (index < 0 || index >= priceCount)
    {
        std::cout
            << "Price Lookup Failed: Invalid Index"
            << std::endl;

        // [반환문]
        return 0;
    }

    // [배열 인덱스, 반환문]
    return prices[index];
}