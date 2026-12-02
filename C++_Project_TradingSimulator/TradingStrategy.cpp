#include "TradingStrategy.h"
#include <iostream>

// [생성자, 범위 지정 연산자]
TradingStrategy::TradingStrategy(int shortP, int longP)
{
    // [대입 연산자, 멤버 변수 초기화]
    shortPeriod = shortP;
    longPeriod = longP;
}

// [멤버 함수, const, 조건문]
void TradingStrategy::printInfo() const
{
    std::cout << "[Trading Strategy Info]"
              << std::endl;

    std::cout << "Short Period: "
              << shortPeriod << std::endl;

    std::cout << "Long Period: "
              << longPeriod << std::endl;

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

// [bool 반환형, 비교 연산자, 논리 OR]
bool TradingStrategy::isValid() const
{
    if (shortPeriod <= 0 ||
        longPeriod <= 0 ||
        shortPeriod >= longPeriod)
    {
        return false;
    }

    return true;
}

// ========================================
// 12월 2일 추가: 이동평균선 교차 신호
// ========================================

// [참조자, const, 멤버 함수, 열거형 반환형]
TradeSignal TradingStrategy::generateSignal(
    const StockData& stock, int currentIndex) const
{
    // [조건문, 논리 OR, 멤버 함수 호출]
    if (!isValid() ||
        currentIndex < longPeriod ||
        currentIndex >= stock.getPriceCount())
    {
        return TradeSignal::INVALID;
    }

    // [지역 변수, 멤버 함수 호출]
    double prevShort =
        stock.calculateMAAt(currentIndex - 1, shortPeriod);

    double prevLong =
        stock.calculateMAAt(currentIndex - 1, longPeriod);

    double currShort =
        stock.calculateMAAt(currentIndex, shortPeriod);

    double currLong =
        stock.calculateMAAt(currentIndex, longPeriod);

    // [조건문, 비교 연산자, 논리 AND]
    // 골든크로스
    if (prevShort <= prevLong &&
        currShort > currLong)
    {
        return TradeSignal::BUY;
    }

    // [조건문, 비교 연산자, 논리 AND]
    // 데드크로스
    if (prevShort >= prevLong &&
        currShort < currLong)
    {
        return TradeSignal::SELL;
    }

    // [반환문, 열거형]
    return TradeSignal::HOLD;
}

// [함수 정의, switch 선택문, 열거형]
const char* signalToString(TradeSignal signal)
{
    switch (signal)
    {
    case TradeSignal::BUY:
        return "BUY";

    case TradeSignal::SELL:
        return "SELL";

    case TradeSignal::HOLD:
        return "HOLD";

    default:
        return "INVALID";
    }
}