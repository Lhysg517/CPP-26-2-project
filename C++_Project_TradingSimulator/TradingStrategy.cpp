#include "TradingStrategy.h"
#include <iostream>

// [생성자, 멤버 초기화 리스트]
TradingStrategy::TradingStrategy(
    int shortPeriod,
    int longPeriod
)
    : shortPeriod(shortPeriod),
      longPeriod(longPeriod)
{
}

// [const 멤버 함수, 표준 출력]
void TradingStrategy::printInfo() const
{
    std::cout << "\n[Trading Strategy]" << std::endl;

    std::cout << "Short Period: "
              << shortPeriod << std::endl;

    std::cout << "Long Period: "
              << longPeriod << std::endl;

    std::cout << "Valid Strategy: "
              << (isValid() ? "YES" : "NO")
              << std::endl;
}

// [bool 반환형, const 멤버 함수, 논리 연산자]
bool TradingStrategy::isValid() const
{
    return shortPeriod > 0 &&
           longPeriod > 0 &&
           shortPeriod < longPeriod;
}

// [const 멤버 함수, const 참조자, 열거형]
TradeSignal TradingStrategy::generateSignal(
    const StockData& stock,
    int currentIndex
) const
{
    // [조건문, 논리 연산자]
    if (!isValid())
    {
        return TradeSignal::INVALID;
    }

    // [조건문, 비교 연산자]
    if (currentIndex < longPeriod ||
        currentIndex >= stock.getPriceCount())
    {
        return TradeSignal::INVALID;
    }

    // [지역 변수, 멤버 함수 호출]
    double previousShortMA =
        stock.calculateMAAt(
            currentIndex - 1,
            shortPeriod
        );

    double previousLongMA =
        stock.calculateMAAt(
            currentIndex - 1,
            longPeriod
        );

    double currentShortMA =
        stock.calculateMAAt(
            currentIndex,
            shortPeriod
        );

    double currentLongMA =
        stock.calculateMAAt(
            currentIndex,
            longPeriod
        );

    // [조건문, 논리 연산자, 비교 연산자]
    if (previousShortMA <= previousLongMA &&
        currentShortMA > currentLongMA)
    {
        return TradeSignal::BUY;
    }

    // [조건문, 논리 연산자, 비교 연산자]
    if (previousShortMA >= previousLongMA &&
        currentShortMA < currentLongMA)
    {
        return TradeSignal::SELL;
    }

    // [반환문, 열거형]
    return TradeSignal::HOLD;
}

// [함수, 열거형, switch문]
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

    case TradeSignal::INVALID:
        return "INVALID";

    default:
        return "UNKNOWN";
    }
}

// [접근자, const 멤버 함수, 반환문]
int TradingStrategy::getLongPeriod() const
{
    return longPeriod;
}