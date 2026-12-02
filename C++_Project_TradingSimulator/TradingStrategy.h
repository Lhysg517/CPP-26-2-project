#ifndef TRADINGSTRATEGY_H
#define TRADINGSTRATEGY_H

#include "StockData.h"

// [열거형, enum class]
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
    TradingStrategy(int shortP, int longP);

    // [const 멤버 함수, 반환형]
    void printInfo() const;
    bool isValid() const;

    // 12월 2일 추가
    // [참조자, const, 열거형 반환형, 멤버 함수]
    TradeSignal generateSignal(
        const StockData& stock,
        int currentIndex) const;
};

// [함수 선언, 열거형 매개변수, 포인터 반환형]
const char* signalToString(TradeSignal signal);

#endif