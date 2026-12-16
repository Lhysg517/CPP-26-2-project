#ifndef TRADINGSTRATEGY_H
#define TRADINGSTRATEGY_H

#include "StockData.h"

// [열거형]
enum class TradeSignal
{
    BUY,
    SELL,
    HOLD,
    INVALID
};

// [클래스]
class TradingStrategy
{
private:
    // [접근 지정자, 데이터 은닉, 멤버 변수]
    int shortPeriod;
    int longPeriod;

public:
    // [생성자, 매개변수]
    TradingStrategy(int shortPeriod, int longPeriod);

    // [const 멤버 함수]
    void printInfo() const;

    // [bool 반환형, const 멤버 함수]
    bool isValid() const;

    // [멤버 함수, const 참조자, 열거형]
    TradeSignal generateSignal(
        const StockData& stock,
        int currentIndex
    ) const;

    // [접근자, const 멤버 함수]
    int getLongPeriod() const;
};

// [함수 선언, 열거형, 포인터]
const char* signalToString(TradeSignal signal);

#endif