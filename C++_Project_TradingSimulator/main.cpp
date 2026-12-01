
#include <iostream>
#include "StockData.h"
#include "Portfolio.h"
#include "TradingStrategy.h"

// [main 함수]
int main()
{
    std::cout << "Quant Trading Simulator" << std::endl;

    // [클래스, 객체, 생성자]
    StockData stock1("Samsung");

    // [객체 멤버 접근 연산자, 멤버 함수 호출]
    stock1.addPrice(50000);
    stock1.addPrice(52000);
    stock1.addPrice(51000);
    stock1.addPrice(54000);
    stock1.addPrice(55000);

    std::cout << "\n[Stock Price History]" << std::endl;

    // [객체 멤버 접근 연산자]
    stock1.printInfo();

    std::cout << "\n[Moving Average Analysis]" << std::endl;

    // [멤버 함수, 인수, 반환값]
    std::cout << "3-Day MA: "
              << stock1.calculateMA(3) << std::endl;

    std::cout << "5-Day MA: "
              << stock1.calculateMA(5) << std::endl;

    // [11월 29일 추가, 멤버 함수 호출]
    stock1.addPrice(56000);

    std::cout
        << "\n[Historical Moving Average Test]"
        << std::endl;

    // [멤버 함수, 매개변수에 대한 인수 전달]
    std::cout << "Day 5 MA: "
              << stock1.calculateMAAt(4, 5)
              << std::endl;

    std::cout << "Day 6 MA: "
              << stock1.calculateMAAt(5, 5)
              << std::endl;

    // =====================================
    // 11월 30일 추가 기능
    // =====================================

    std::cout
        << "\n[Stock Price Lookup Test]"
        << std::endl;

    // [객체, 멤버 함수 호출, 배열 인덱스]
    std::cout << "Day 1 Price: "
              << stock1.getPriceAt(0)
              << std::endl;

    std::cout << "Day 5 Price: "
              << stock1.getPriceAt(4)
              << std::endl;

    std::cout << "Day 6 Price: "
              << stock1.getPriceAt(5)
              << std::endl;

    // [조건문 및 오류 처리 테스트]
    std::cout
        << "\n[Invalid Price Lookup Test]"
        << std::endl;

    // [지역 변수, 대입 연산자, 함수 반환값]
    double invalidPrice = stock1.getPriceAt(30);

    std::cout << "Invalid Lookup Return: "
              << invalidPrice << std::endl;

    // =====================================
    // 기존 포트폴리오 모의 매매
    // =====================================

    // [포인터, new 연산자, 동적 객체 생성, 생성자]
    Portfolio* account = new Portfolio(1000000);

    std::cout << "\n[Trading Simulation]"
              << std::endl;

    // [포인터 멤버 접근 연산자, 멤버 함수 호출]
    account->buy(50000, 10);
    account->sell(55000, 5);

    // [멤버 함수]
    account->printAccount(55000);

    std::cout << "\n[Trading Error Test]"
              << std::endl;

    // [조건문 및 오류 처리 테스트]
    account->buy(100000, 100);
    account->sell(55000, 100);

    // [delete 연산자, 동적 메모리 해제]
    delete account;

    // [널 포인터, nullptr]
    account = nullptr;

    // =====================================
    // 12월 1일 추가 기능 
    // 12월 1일 TradingStrategy 클래스 테스트
    // =====================================

    //[클래스, 객체, 생성자]
    TradingStrategy strategy1(3, 5);

    //[멤버 함수 호출]
    strategy1.printInfo();

    //[클래스, 객체, 생성자]
    TradingStrategy strategy2(5, 3);

    //[멤버 함수 호출]
    strategy2.printInfo();

    // [반환문]
    return 0;
}