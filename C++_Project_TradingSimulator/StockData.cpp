
#include "StockData.h"
#include <iostream>

// [개념: 생성자 정의]
// :: 는 범위 지정 연산자이다.
// StockData 클래스의 생성자라는 의미이다.
StockData::StockData(std::string name)
{
    stockName = name;
    priceCount = 0;
}

// [개념: 멤버 함수 정의]
// 새로운 주가를 저장한다.
void StockData::addPrice(double p)
{
    // [개념: 조건문, 논리 AND 연산자]
    // 배열에 빈 공간이 있고 가격이 양수일 때 저장
    if (priceCount < 30 && p > 0)
    {
        // [개념: 배열 인덱스]
        prices[priceCount] = p;

        // [개념: 증가 연산자]
        priceCount++;
    }
    else
    {
        std::cout
            << "Add Price Failed: Invalid Price or Full Array"
            << std::endl;
    }
}

// [개념: const 멤버 함수]
// 객체의 데이터를 변경하지 않고 출력한다.
void StockData::printInfo() const
{
    std::cout << "Stock Name: "
              << stockName << std::endl;

    // [개념: for 반복문]
    // 저장된 주가 데이터 전체 출력
    for (int i = 0; i < priceCount; i++)
    {
        std::cout << "Day " << i + 1
                  << " Price: " << prices[i]
                  << std::endl;
    }
}

// [개념: 반환형 double, 매개변수 int]
// 최근 period일의 이동평균을 계산한다.
double StockData::calculateMA(int period) const
{
    // [개념: 조건문, 논리 OR 연산자]
    // 계산 기간이 잘못되었거나 데이터가 부족한 경우
    if (period <= 0 || period > priceCount)
    {
        std::cout << "MA Failed: Invalid Period"
                  << std::endl;

        return 0;
    }

    // [개념: 지역 변수]
    double sum = 0;

    // 최근 period개 주가를 더한다.
    for (int i = priceCount - period;
         i < priceCount; i++)
    {
        // [개념: 복합 대입 연산자]
        // sum = sum + prices[i] 와 같다.
        sum += prices[i];
    }

    // [개념: 반환값]
    return sum / period;
}

// =============================================
// [11월 29일 신규 기능]
// 특정 날짜를 기준으로 이동평균을 계산한다.
// =============================================

double StockData::calculateMAAt(
    int endIndex, int period) const
{
    // [개념: 조건문, 논리 OR]
    // 잘못된 날짜 또는 계산 기간 검사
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

    // [개념: 지역 변수]
    // 이동평균 계산을 위한 합계 변수
    double sum = 0;

    // [개념: 배열, for 반복문]
    // 지정한 날짜부터 과거 period개 주가를 더한다.
    for (int i = endIndex - period + 1;
         i <= endIndex; i++)
    {
        sum += prices[i];
    }

    // [개념: 함수 반환]
    // 주가 합계를 계산 기간으로 나눈다.
    return sum / period;
}