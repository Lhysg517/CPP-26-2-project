
#ifndef STOCKDATA_H
#define STOCKDATA_H

#include <string>

// [클래스]
class StockData
{
private:
    // [접근 지정자, 데이터 은닉, 멤버 변수]
    std::string stockName;

    // [배열, 멤버 변수]
    double prices[30];

    // [멤버 변수, 자료형]
    int priceCount;

public:
    // [생성자, 매개변수]
    StockData(std::string name);

    // [멤버 함수, 매개변수]
    void addPrice(double p);

    // [멤버 함수, const]
    void printInfo() const;

    // [멤버 함수, 반환형, 매개변수, const]
    double calculateMA(int period) const;

    // [멤버 함수, 매개변수, const]
    double calculateMAAt(int endIndex, int period) const;

    // [11월 30일 추가, 멤버 함수, 매개변수, 반환형, const]
    double getPriceAt(int index) const;
};

#endif