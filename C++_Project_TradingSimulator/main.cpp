
#include <iostream>
#include "StockData.h"
#include "Portfolio.h"
#include "TradingStrategy.h"

// [main 함수]
int main()
{
    std::cout << "Quant Trading Simulator"
              << std::endl;

    // =====================================
    // 1. 주가 데이터 저장
    // =====================================

    // [클래스, 객체, 생성자]
    StockData stock1("Samsung");

    // [객체 멤버 접근 연산자, 멤버 함수 호출]
    stock1.addPrice(50000);
    stock1.addPrice(52000);
    stock1.addPrice(51000);
    stock1.addPrice(54000);
    stock1.addPrice(55000);

    std::cout << "\n[Stock Price History]"
              << std::endl;

    stock1.printInfo();

    // =====================================
    // 2. 최근 이동평균 계산
    // =====================================

    std::cout << "\n[Moving Average Analysis]"
              << std::endl;

    // [멤버 함수, 인수, 반환값]
    std::cout << "3-Day MA: "
              << stock1.calculateMA(3)
              << std::endl;

    std::cout << "5-Day MA: "
              << stock1.calculateMA(5)
              << std::endl;

    // =====================================
    // 3. 과거 날짜별 이동평균
    // =====================================

    // [멤버 함수 호출]
    stock1.addPrice(56000);

    std::cout << "\n[Historical Moving Average Test]"
              << std::endl;

    std::cout << "Day 5 MA: "
              << stock1.calculateMAAt(4, 5)
              << std::endl;

    std::cout << "Day 6 MA: "
              << stock1.calculateMAAt(5, 5)
              << std::endl;

    // =====================================
    // 4. 특정 날짜 주가 조회
    // =====================================

    // [객체, 멤버 함수 호출, 배열 인덱스]
    std::cout << "\n[Stock Price Lookup Test]"
              << std::endl;

    std::cout << "Day 1 Price: "
              << stock1.getPriceAt(0)
              << std::endl;

    std::cout << "Day 5 Price: "
              << stock1.getPriceAt(4)
              << std::endl;

    std::cout << "Day 6 Price: "
              << stock1.getPriceAt(5)
              << std::endl;

    // [지역 변수, 함수 반환값]
    std::cout << "\n[Invalid Price Lookup Test]"
              << std::endl;

    double invalidPrice = stock1.getPriceAt(30);

    std::cout << "Invalid Lookup Return: "
              << invalidPrice << std::endl;

    // =====================================
    // 5. 기존 포트폴리오 모의 매매
    // =====================================

    // [포인터, new 연산자, 동적 객체 생성]
    Portfolio* account = new Portfolio(1000000);

    std::cout << "\n[Trading Simulation]"
              << std::endl;

    // [포인터 멤버 접근 연산자]
    account->buy(50000, 10);
    account->sell(55000, 5);
    account->printAccount(55000);

    std::cout << "\n[Trading Error Test]"
              << std::endl;

    account->buy(100000, 100);
    account->sell(55000, 100);

    // [동적 메모리 해제, nullptr]
    delete account;
    account = nullptr;

    // =====================================
    // 6. 12월 1일 전략 클래스 테스트
    // =====================================

    // [클래스, 객체, 생성자]
    TradingStrategy strategy1(3, 5);
    TradingStrategy strategy2(5, 3);

    // [멤버 함수 호출]
    strategy1.printInfo();
    strategy2.printInfo();

    // =====================================
    // 7. 12월 2일 매매 신호 테스트
    // =====================================

    // [클래스, 객체, 생성자]
    StockData signalStock("CrossTest");

    // [배열, 배열 초기화]
    double testPrices[13] = {
        100, 100, 100, 100, 100,
        90, 90, 90, 120, 120,
        120, 80, 80
    };

    // [for 반복문, 배열 인덱스, 멤버 함수 호출]
    for (int i = 0; i < 13; i++)
    {
        signalStock.addPrice(testPrices[i]);
    }

    // [멤버 함수 호출, 열거형, 반환값]
    std::cout << "\n[Trading Signal Test]"
              << std::endl;

    // 8일차: 교차 없음
    std::cout << "Day 8 Signal: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 7))
              << std::endl;

    // 9일차: 골든크로스
    std::cout << "Day 9 Signal: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 8))
              << std::endl;

    // 13일차: 데드크로스
    std::cout << "Day 13 Signal: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 12))
              << std::endl;

    // =====================================
    // 8. 매매 신호 오류 처리 테스트
    // =====================================

    // [함수 호출, 반환값, 오류 처리]
    std::cout << "Invalid Signal Test: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 2))
              << std::endl;

    // [반환문]
    return 0;
}