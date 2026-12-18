
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <filesystem>

#include "StockData.h"
#include "Portfolio.h"
#include "TradingStrategy.h"
#include "CSVLoader.h"

// [함수, 파일 입출력, 문자열, 반복문]
std::string findCSVPath()
{
    const std::string candidates[] = {
        "C++_Project_TradingSimulator/prices.csv",
        "prices.csv",
        "../C++_Project_TradingSimulator/prices.csv",
        "C:/CPP-26-2-project/C++_Project_TradingSimulator/prices.csv"
    };

    // [범위 기반 for 반복문, ifstream, 조건문]
    for (const std::string& path : candidates)
    {
        std::ifstream testFile(path);

        if (testFile.is_open())
        {
            return path;
        }
    }

    return "";
}

// [함수, 매개변수, 참조자, 열거형, 조건문]
void runSignalTest(const char* testName,
                   TradeSignal actual,
                   TradeSignal expected,
                   int& passCount,
                   int& failCount)
{
    // [bool 자료형, 비교 연산자]
    bool passed = (actual == expected);

    // [표준 출력, 조건 연산자]
    std::cout << testName
              << " | Expected: " << signalToString(expected)
              << " | Actual: " << signalToString(actual)
              << " | " << (passed ? "PASS" : "FAIL")
              << std::endl;

    if (passed)
    {
        passCount++;
    }
    else
    {
        failCount++;
    }
}

// [함수, 참조자, const, bool 반환형, 열거형]
bool executeSignalTrade(Portfolio& account,
                        const StockData& stock,
                        const TradingStrategy& strategy,
                        int index,
                        int quantity)
{
    // [지역 변수, 멤버 함수 호출]
    TradeSignal signal =
        strategy.generateSignal(stock, index);

    std::cout << "Day " << index + 1
              << " Signal: " << signalToString(signal)
              << std::endl;

    // [조건문, 열거형]
    if (signal == TradeSignal::INVALID ||
        signal == TradeSignal::HOLD)
    {
        std::cout << "Trade Skipped: "
                  << signalToString(signal)
                  << std::endl;

        return false;
    }

    // [멤버 함수, 반환값]
    double price = stock.getPriceAt(index);

    if (signal == TradeSignal::BUY)
    {
        return account.buy(price, quantity, index + 1);
    }

    if (signal == TradeSignal::SELL)
    {
        return account.sell(price, quantity, index + 1);
    }

    return false;
}

// [함수, const 참조자, 매개변수, 기본 인수]
void runBasicBacktest(const StockData& stock,
                      const TradingStrategy& strategy,
                      double initialCash,
                      int quantity,
                      double feeRate = 0.0)
{
    // [조건문, 논리 연산자]
    if (initialCash <= 0 ||
        quantity <= 0 ||
        !strategy.isValid() ||
        stock.getPriceCount() <= strategy.getLongPeriod())
    {
        std::cout << "Backtest Failed: Invalid Input"
                  << std::endl;
        return;
    }

    // [객체, 생성자, 지역 변수]
    Portfolio backtestAccount(initialCash);

    // [멤버 함수, 조건문]
    if (!backtestAccount.setFeeRate(feeRate))
    {
        std::cout << "Backtest Failed: Invalid Fee Rate"
                  << std::endl;
        return;
    }

    int executedTrades = 0;
    bool hasPosition = false;

    // [지역 변수, 초기화]
    double peakAsset = initialCash;
    double maxDrawdown = 0.0;

    std::cout << "\n[Basic Backtest]" << std::endl;

    // [산술 연산자, 표준 출력]
    std::cout << "Trading Fee Rate: "
              << feeRate * 100.0
              << "%" << std::endl;

    // [for 반복문, 멤버 함수 호출]
    for (int index = strategy.getLongPeriod();
         index < stock.getPriceCount();
         index++)
    {
        // [열거형, 멤버 함수 호출]
        TradeSignal signal =
            strategy.generateSignal(stock, index);

        // [지역 변수, 멤버 함수 호출]
        double currentPrice =
            stock.getPriceAt(index);

        std::cout << "Day " << index + 1
                  << " | Price: " << currentPrice
                  << " | Signal: " << signalToString(signal)
                  << std::endl;

        // [조건문, 논리 연산자]
        if (signal == TradeSignal::BUY && !hasPosition)
        {
            if (backtestAccount.buy(
                    currentPrice,
                    quantity,
                    index + 1))
            {
                hasPosition = true;
                executedTrades++;
            }
        }
        else if (signal == TradeSignal::SELL && hasPosition)
        {
            if (backtestAccount.sell(
                    currentPrice,
                    quantity,
                    index + 1))
            {
                hasPosition = false;
                executedTrades++;
            }
        }
        else
        {
            std::cout << "Trade Skipped"
                      << std::endl;
        }

        // ==========================================
        // MDD 계산
        // ==========================================

        // [멤버 함수 호출, 산술 연산자]
        double currentAsset =
            backtestAccount.getTotalAsset(currentPrice);

        // [조건문, 비교 연산자]
        if (currentAsset > peakAsset)
        {
            peakAsset = currentAsset;
        }

        // [지역 변수, 산술 연산자]
        double drawdown =
            (currentAsset - peakAsset) / peakAsset * 100.0;

        // [조건문, 비교 연산자]
        if (drawdown < maxDrawdown)
        {
            maxDrawdown = drawdown;
        }
    }

    // [멤버 함수, STL vector]
    backtestAccount.printTransactions();

    // [멤버 함수, 반복문, 거래 통계]
    backtestAccount.printTransactionSummary();

    // [지역 변수, 산술 연산자, 멤버 함수 호출]
    double lastPrice =
        stock.getPriceAt(stock.getPriceCount() - 1);

    double finalAsset =
        backtestAccount.getTotalAsset(lastPrice);

    double returnRate =
        (finalAsset - initialCash) / initialCash * 100.0;

    // [표준 출력, 멤버 함수 호출]
    std::cout << "[Basic Backtest Summary]"
              << std::endl;

    std::cout << "Executed Trades: "
              << executedTrades << std::endl;

    backtestAccount.printAccount(lastPrice);

    // [출력 형식 지정자]
    std::cout << "Return Rate: "
              << std::fixed
              << std::setprecision(2)
              << returnRate << "%"
              << std::endl;

    // [출력 형식 지정자]
    std::cout << "Max Drawdown: "
              << std::fixed
              << std::setprecision(2)
              << maxDrawdown << "%"
              << std::endl;

    std::cout << std::defaultfloat
              << std::setprecision(6);
}

// [main 함수]
int main()
{
    std::cout << "Quant Trading Simulator"
              << std::endl;

    // ==========================================
    // 1. 주가 데이터 저장 및 조회
    // ==========================================

    // [클래스, 객체, 생성자]
    StockData stock1("Samsung");

    // [멤버 함수, 인수]
    stock1.addPrice(50000);
    stock1.addPrice(52000);
    stock1.addPrice(51000);
    stock1.addPrice(54000);
    stock1.addPrice(55000);

    std::cout << "\n[Stock Price History]"
              << std::endl;

    stock1.printInfo();

    // ==========================================
    // 2. 이동평균선 계산
    // ==========================================

    // [멤버 함수, 인수, 반환값]
    std::cout << "\n[Moving Average Analysis]"
              << std::endl;

    std::cout << "3-Day MA: "
              << stock1.calculateMA(3)
              << std::endl;

    std::cout << "5-Day MA: "
              << stock1.calculateMA(5)
              << std::endl;

    // ==========================================
    // 3. 날짜별 이동평균 계산
    // ==========================================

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

    // ==========================================
    // 4. 날짜별 주가 조회
    // ==========================================

    // [배열 인덱스, 반환값]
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

    // [조건문, 범위 검사]
    std::cout << "\n[Invalid Price Lookup Test]"
              << std::endl;

    double invalidPrice =
        stock1.getPriceAt(30);

    std::cout << "Invalid Lookup Return: "
              << invalidPrice
              << std::endl;

    // ==========================================
    // 5. 수동 포트폴리오 모의 매매
    // ==========================================

    // [포인터, new 연산자, 동적 객체 생성]
    Portfolio* account =
        new Portfolio(1000000);

    std::cout << "\n[Trading Simulation]"
              << std::endl;

    // [포인터, 멤버 접근 연산자]
    account->buy(50000, 10);
    account->sell(55000, 5);
    account->printAccount(55000);

    // [조건문, 오류 처리]
    std::cout << "\n[Trading Error Test]"
              << std::endl;

    account->buy(100000, 100);
    account->sell(55000, 100);

    // [delete 연산자, nullptr]
    delete account;
    account = nullptr;

    // ==========================================
    // 6. TradingStrategy 클래스 테스트
    // ==========================================

    // [클래스, 객체, 생성자]
    TradingStrategy strategy1(3, 5);
    TradingStrategy strategy2(5, 3);

    strategy1.printInfo();
    strategy2.printInfo();

    // ==========================================
    // 7. 매매 신호 테스트 데이터
    // ==========================================

    // [객체, 배열 초기화, for 반복문]
    StockData signalStock("CrossTest");

    double testPrices[13] = {
        100, 100, 100, 100, 100,
        90, 90, 90, 120, 120,
        120, 80, 80
    };

    for (int i = 0; i < 13; i++)
    {
        signalStock.addPrice(testPrices[i]);
    }

    // ==========================================
    // 8. 매매 신호 생성 테스트
    // ==========================================

    // [열거형, 함수 호출]
    std::cout << "\n[Trading Signal Test]"
              << std::endl;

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

    // ==========================================
    // 9. 신호 및 오류 테스트
    // ==========================================

    // [객체, 생성자]
    StockData flatStock("FlatTest");
    StockData shortStock("ShortTest");

    TradingStrategy zeroPeriodStrategy(0, 5);
    TradingStrategy samePeriodStrategy(5, 5);

    // [for 반복문, 멤버 함수]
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
        passCount, failCount);

    runSignalTest(
        "02 BUY golden cross",
        strategy1.generateSignal(signalStock, 8),
        TradeSignal::BUY,
        passCount, failCount);

    runSignalTest(
        "03 SELL dead cross",
        strategy1.generateSignal(signalStock, 12),
        TradeSignal::SELL,
        passCount, failCount);

    runSignalTest(
        "04 HOLD with constant prices",
        strategy1.generateSignal(flatStock, 5),
        TradeSignal::HOLD,
        passCount, failCount);

    runSignalTest(
        "05 First day without previous long MA",
        strategy1.generateSignal(signalStock, 4),
        TradeSignal::INVALID,
        passCount, failCount);

    runSignalTest(
        "06 Too few price records",
        strategy1.generateSignal(shortStock, 3),
        TradeSignal::INVALID,
        passCount, failCount);

    runSignalTest(
        "07 Negative index",
        strategy1.generateSignal(signalStock, -1),
        TradeSignal::INVALID,
        passCount, failCount);

    runSignalTest(
        "08 Index beyond last record",
        strategy1.generateSignal(signalStock, 13),
        TradeSignal::INVALID,
        passCount, failCount);

    runSignalTest(
        "09 Short period greater than long",
        strategy2.generateSignal(signalStock, 8),
        TradeSignal::INVALID,
        passCount, failCount);

    runSignalTest(
        "10 Zero short period",
        zeroPeriodStrategy.generateSignal(signalStock, 8),
        TradeSignal::INVALID,
        passCount, failCount);

    runSignalTest(
        "11 Equal periods",
        samePeriodStrategy.generateSignal(signalStock, 8),
        TradeSignal::INVALID,
        passCount, failCount);

    // ==========================================
    // 10. 신호 테스트 결과 집계
    // ==========================================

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

    // ==========================================
    // 11. 신호 기반 자동 모의 매매
    // ==========================================

    // [지역 객체, 함수 호출, 조건문]
    Portfolio autoAccount(1000);
    int executedTrades = 0;

    std::cout << "\n[Automatic Trade Signal Test]"
              << std::endl;

    if (executeSignalTrade(
            autoAccount, signalStock, strategy1, 7, 2))
    {
        executedTrades++;
    }

    if (executeSignalTrade(
            autoAccount, signalStock, strategy1, 8, 2))
    {
        executedTrades++;
    }

    if (executeSignalTrade(
            autoAccount, signalStock, strategy1, 9, 2))
    {
        executedTrades++;
    }

    if (executeSignalTrade(
            autoAccount, signalStock, strategy1, 12, 2))
    {
        executedTrades++;
    }

    std::cout << "Executed Trades: "
              << executedTrades << std::endl;

    autoAccount.printAccount(
        signalStock.getPriceAt(12));

    // ==========================================
    // 12. 기초 백테스팅 및 MDD
    // ==========================================

    // [함수 호출, 객체, 인수]
    runBasicBacktest(
        signalStock,
        strategy1,
        1000,
        2);

    // ==========================================
    // 13. 거래 날짜 및 유효성 검사
    // ==========================================

    // [객체, 생성자]
    Portfolio validationAccount(500);

    // [bool 반환형, 조건문, 비교 연산자]
    bool invalidDay =
        validationAccount.buy(100, 1, -1);

    bool invalidQuantity =
        validationAccount.buy(100, 0, 1);

    bool validBuy =
        validationAccount.buy(100, 1, 2);

    bool invalidSell =
        validationAccount.sell(100, 2, 3);

    bool validSell =
        validationAccount.sell(120, 1, 4);

    std::cout << "\n[Transaction Validation Test]"
              << std::endl;

    // [조건 연산자, 논리 NOT]
    std::cout << "Invalid Day Rejected: "
              << (!invalidDay ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Invalid Quantity Rejected: "
              << (!invalidQuantity ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Valid Buy Accepted: "
              << (validBuy ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Excess Sell Rejected: "
              << (!invalidSell ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Valid Sell Accepted: "
              << (validSell ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Recorded Transactions: "
              << validationAccount.getTransactionCount()
              << std::endl;

    // [멤버 함수, STL vector]
    validationAccount.printTransactions();

    // [멤버 함수, 거래 통계]
    validationAccount.printTransactionSummary();

    // ==========================================
    // 14. 거래 기록이 없는 경우
    // ==========================================

    // [객체, 생성자, const 멤버 함수]
    Portfolio emptyAccount(500);

    std::cout << "\n[Empty Transaction Test]"
              << std::endl;

    emptyAccount.printTransactions();
    emptyAccount.printTransactionSummary();

    // ==========================================
    // 15. CSV 주가 데이터 불러오기
    // ==========================================

    // [객체, 생성자, 파일 입출력]
    std::cout << "\n[CSV Loading Test]"
              << std::endl;

    StockData csvStock("CSVTest");

    // [함수 호출, 문자열, 조건문]
    std::string csvPath = findCSVPath();

    if (csvPath.empty())
    {
        // [표준 출력, 파일 경로]
        std::cout << "CSV Error: prices.csv not found"
                  << std::endl;

        std::cout << "Current Directory: "
                  << std::filesystem::current_path().string()
                  << std::endl;

        std::cout << "Expected File: "
                  << "C:/CPP-26-2-project/"
                  << "C++_Project_TradingSimulator/prices.csv"
                  << std::endl;

        std::cout << "CSV Backtest Skipped"
                  << std::endl;
    }
    else
    {
        std::cout << "CSV File: "
                  << csvPath << std::endl;

        // [정적 멤버 함수, 참조자]
        if (CSVLoader::loadPrices(csvPath, csvStock))
        {
            std::cout << "Loaded Price Count: "
                      << csvStock.getPriceCount()
                      << std::endl;

            // [함수 호출, 객체, 인수]
            runBasicBacktest(
                csvStock,
                strategy1,
                1000,
                2);
        }
        else
        {
            std::cout << "CSV Backtest Skipped"
                      << std::endl;
        }
    }

    // ==========================================
    // 16. 12월 17일: 수수료 적용 백테스팅
    // ==========================================

    // [함수 호출, 매개변수, double 자료형]
    std::cout << "\n[Dec17 Trading Fee Test: 0.10%]"
              << std::endl;

    runBasicBacktest(
        signalStock,
        strategy1,
        1000,
        2,
        0.001);

    // ==========================================
    // 17. 수수료 설정 오류 검사
    // ==========================================

    // [객체, 생성자]
    Portfolio feeTestAccount(100);

    // [bool 자료형, 논리 NOT, 멤버 함수 호출]
    bool invalidFeeRejected =
        !feeTestAccount.setFeeRate(-0.01);

    bool validFeeAccepted =
        feeTestAccount.setFeeRate(0.001);

    bool feeBuyExecuted =
        feeTestAccount.buy(50, 1, 1);

    bool postTradeRateChangeRejected =
        !feeTestAccount.setFeeRate(0.002);

    // [표준 출력, 조건 연산자]
    std::cout << "\n[Fee Validation Test]"
              << std::endl;

    std::cout << "Invalid Fee Rejected: "
              << (invalidFeeRejected ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Valid Fee Accepted: "
              << (validFeeAccepted ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Fee Buy Executed: "
              << (feeBuyExecuted ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Post-Trade Rate Change Rejected: "
              << (postTradeRateChangeRejected ? "PASS" : "FAIL")
              << std::endl;

    // [반환문]
    return 0;
}
