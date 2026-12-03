

#include <iostream>
#include "StockData.h"
#include "Portfolio.h"
#include "TradingStrategy.h"

// [함수, 매개변수, 참조자, 열거형, 조건문]
void runSignalTest(const char* testName,
                   TradeSignal actual,
                   TradeSignal expected,
                   int& passCount,
                   int& failCount)
{
    // [비교 연산자, bool 자료형]
    bool passed = (actual == expected);

    // [표준 출력, 함수 호출, 조건 연산자]
    std::cout << testName
              << " | Expected: " << signalToString(expected)
              << " | Actual: " << signalToString(actual)
              << " | " << (passed ? "PASS" : "FAIL")
              << std::endl;

    // [조건문, 증가 연산자]
    if (passed)
    {
        passCount++;
    }
    else
    {
        failCount++;
    }
}

// [main 함수]
int main()
{
    std::cout << "Quant Trading Simulator" << std::endl;

    // ============================================
    // 1. 주가 데이터 저장
    // ============================================

    // [객체, 생성자]
    StockData stock1("Samsung");

    // [멤버 함수 호출]
    stock1.addPrice(50000);
    stock1.addPrice(52000);
    stock1.addPrice(51000);
    stock1.addPrice(54000);
    stock1.addPrice(55000);

    std::cout << "\n[Stock Price History]" << std::endl;

    // [객체 멤버 접근 연산자]
    stock1.printInfo();

    // ============================================
    // 2. 최근 이동평균 계산
    // ============================================

    std::cout << "\n[Moving Average Analysis]" << std::endl;

    // [멤버 함수, 인수, 반환값]
    std::cout << "3-Day MA: "
              << stock1.calculateMA(3) << std::endl;

    std::cout << "5-Day MA: "
              << stock1.calculateMA(5) << std::endl;

    // ============================================
    // 3. 11월 29일 기능: 날짜별 이동평균
    // ============================================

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

    // ============================================
    // 4. 11월 30일 기능: 특정 날짜 주가 조회
    // ============================================

    std::cout << "\n[Stock Price Lookup Test]"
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

    std::cout << "\n[Invalid Price Lookup Test]"
              << std::endl;

    // [지역 변수, 대입 연산자, 반환값]
    double invalidPrice = stock1.getPriceAt(30);

    std::cout << "Invalid Lookup Return: "
              << invalidPrice
              << std::endl;

    // ============================================
    // 5. 포트폴리오 모의 매매
    // ============================================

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

    // [조건문, 오류 처리]
    account->buy(100000, 100);
    account->sell(55000, 100);

    // [delete 연산자, 동적 메모리 해제]
    delete account;

    // [널 포인터, nullptr]
    account = nullptr;

    // ============================================
    // 6. 12월 1일 기능: TradingStrategy 클래스
    // ============================================

    // [클래스, 객체, 생성자]
    TradingStrategy strategy1(3, 5);
    TradingStrategy strategy2(5, 3);

    // [멤버 함수 호출]
    strategy1.printInfo();
    strategy2.printInfo();

    // ============================================
    // 7. 12월 2일 기능: 매매 신호 생성
    // ============================================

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

    std::cout << "\n[Trading Signal Test]"
              << std::endl;

    // [멤버 함수 호출, 열거형, 반환값]
    std::cout << "Day 8 Signal: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 7))
              << std::endl;

    std::cout << "Day 9 Signal: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 8))
              << std::endl;

    std::cout << "Day 13 Signal: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 12))
              << std::endl;

    std::cout << "Invalid Signal Test: "
              << signalToString(
                     strategy1.generateSignal(signalStock, 2))
              << std::endl;

    // ============================================
    // 8. 12월 3일 신규 기능
    // 매매 신호 경계 조건 및 오류 테스트
    // ============================================

    // [객체, 생성자]
    StockData flatStock("FlatTest");
    StockData shortStock("ShortTest");

    TradingStrategy zeroPeriodStrategy(0, 5);
    TradingStrategy samePeriodStrategy(5, 5);

    // [for 반복문, 멤버 함수 호출]
    for (int i = 0; i < 6; i++)
    {
        flatStock.addPrice(100);
    }

    for (int i = 0; i < 4; i++)
    {
        shortStock.addPrice(100);
    }

    // [지역 변수, 초기화]
    int passCount = 0;
    int failCount = 0;

    std::cout << "\n[Signal Boundary and Error Tests]"
              << std::endl;

    // [함수 호출, 열거형, 참조자]
    runSignalTest(
        "01 HOLD without crossover",
        strategy1.generateSignal(signalStock, 7),
        TradeSignal::HOLD,
        passCount, failCount
    );

    // [함수 호출, 열거형]
    runSignalTest(
        "02 BUY golden cross",
        strategy1.generateSignal(signalStock, 8),
        TradeSignal::BUY,
        passCount, failCount
    );

    runSignalTest(
        "03 SELL dead cross",
        strategy1.generateSignal(signalStock, 12),
        TradeSignal::SELL,
        passCount, failCount
    );

    // [반복문, 객체, 멤버 함수]
    runSignalTest(
        "04 HOLD with constant prices",
        strategy1.generateSignal(flatStock, 5),
        TradeSignal::HOLD,
        passCount, failCount
    );

    // [조건문, 배열 인덱스]
    runSignalTest(
        "05 First day without previous long MA",
        strategy1.generateSignal(signalStock, 4),
        TradeSignal::INVALID,
        passCount, failCount
    );

    runSignalTest(
        "06 Too few price records",
        strategy1.generateSignal(shortStock, 3),
        TradeSignal::INVALID,
        passCount, failCount
    );

    // [비교 연산자, 오류 처리]
    runSignalTest(
        "07 Negative index",
        strategy1.generateSignal(signalStock, -1),
        TradeSignal::INVALID,
        passCount, failCount
    );

    runSignalTest(
        "08 Index beyond last record",
        strategy1.generateSignal(signalStock, 13),
        TradeSignal::INVALID,
        passCount, failCount
    );

    // [객체, 생성자, 조건문]
    runSignalTest(
        "09 Short period greater than long",
        strategy2.generateSignal(signalStock, 8),
        TradeSignal::INVALID,
        passCount, failCount
    );

    runSignalTest(
        "10 Zero short period",
        zeroPeriodStrategy.generateSignal(signalStock, 8),
        TradeSignal::INVALID,
        passCount, failCount
    );

    runSignalTest(
        "11 Equal periods",
        samePeriodStrategy.generateSignal(signalStock, 8),
        TradeSignal::INVALID,
        passCount, failCount
    );

    // ============================================
    // 9. 12월 3일 신규 기능
    // 테스트 결과 집계
    // ============================================

    // [산술 연산자, 표준 출력]
    std::cout << "\n[Signal Test Summary]"
              << std::endl;

    std::cout << "PASS: "
              << passCount << std::endl;

    std::cout << "FAIL: "
              << failCount << std::endl;

    std::cout << "TOTAL: "
              << passCount + failCount
              << std::endl;

    // [반환문]
    return 0;
}
