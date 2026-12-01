#include "TradingStrategy.h"
#include <iostream>

// [생성자, 매개변수, 범위 지정 연산자]
TradingStrategy::TradingStrategy(int shortP, int longP)
{
    // [대입 연산자, 멤버 변수 초기화]
    shortPeriod = shortP;
    longPeriod = longP;
}

// [멤버 함수, const]
void TradingStrategy::printInfo() const
{
    // [표준 출력, 멤버 변수]
    std::cout << "[Trading Strategy Info]" << std::endl;

    std::cout << "Short Period: "
              << shortPeriod << std::endl;

    std::cout << "Long Period: "
              << longPeriod << std::endl;

    // [조건문, 멤버 함수 호출]
    if (isValid())
    {
        std::cout << "Strategy Valid: Yes"
                  << std::endl;
    }
    else
    {
        std::cout << "Strategy Valid: No"
                  << std::endl;
    }
}

// [멤버 함수, bool 반환형, const]
bool TradingStrategy::isValid() const
{
    // [조건문, 비교 연산자, 논리 OR]
    if (shortPeriod <= 0 ||
        longPeriod <= 0 ||
        shortPeriod >= longPeriod)
    {
        // [반환문, bool]
        return false;
    }

    return true;
}