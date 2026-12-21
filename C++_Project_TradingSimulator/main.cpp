
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>
#include <filesystem>
#include <cmath>
#include <limits>
#include <vector>

#include "StockData.h"
#include "Portfolio.h"
#include "TradingStrategy.h"
#include "CSVLoader.h"

// [구조체]
struct BacktestResult
{
    bool valid = false;
    int executedTrades = 0;
    double finalAsset = 0.0;
    double returnRate = 0.0;
    double maxDrawdown = 0.0;
    double totalFees = 0.0;
};

// [함수, 파일 입출력, 조건문]
std::string findCSVPath()
{
    // [배열, 범위 기반 for 반복문]
    const std::string paths[] = {
        "C++_Project_TradingSimulator/prices.csv",
        "prices.csv",
        "../C++_Project_TradingSimulator/prices.csv",
        "C:/CPP-26-2-project/C++_Project_TradingSimulator/prices.csv"
    };

    for (const std::string& path : paths)
    {
        std::ifstream file(path);

        if (file.is_open())
            return path;
    }

    return "";
}

// [함수, 참조자, 열거형, 조건문]
void runSignalTest(const char* name,
                   TradeSignal actual,
                   TradeSignal expected,
                   int& pass,
                   int& fail)
{
    bool ok = actual == expected;

    std::cout << name
              << " | Expected: " << signalToString(expected)
              << " | Actual: " << signalToString(actual)
              << " | " << (ok ? "PASS" : "FAIL")
              << '\n';

    if (ok)
        ++pass;
    else
        ++fail;
}

// [함수, 조건문, 기본 인수, 참조자]
BacktestResult runBasicBacktest(
    const StockData& stock,
    const TradingStrategy& strategy,
    double initialCash,
    int quantity,
    double feeRate = 0.0,
    bool verbose = true)
{
    BacktestResult result;

    // [조건문, 논리 연산자]
    if (!strategy.isValid() ||
        stock.getPriceCount() <= strategy.getLongPeriod() ||
        !std::isfinite(initialCash) ||
        initialCash <= 0 ||
        quantity <= 0 ||
        !std::isfinite(feeRate) ||
        feeRate < 0 ||
        feeRate >= 1)
    {
        std::cout
            << "Backtest Failed: Invalid input or insufficient prices"
            << '\n';

        return result;
    }

    // [객체, 생성자]
    Portfolio account(initialCash);

    if (!account.setFeeRate(feeRate))
        return result;

    // [지역 변수, 초기화]
    bool hasPosition = false;

    double peakAsset = initialCash;
    double maxDrawdown = 0.0;

    int trades = 0;

    if (verbose)
    {
        std::cout << "\n[Basic Backtest]\n"
                  << "Trading Fee Rate: "
                  << feeRate * 100.0 << "%\n";
    }

    // [for 반복문, 멤버 함수 호출]
    for (int i = strategy.getLongPeriod();
         i < stock.getPriceCount();
         ++i)
    {
        const double price = stock.getPriceAt(i);

        TradeSignal signal =
            strategy.generateSignal(stock, i);

        if (verbose)
        {
            std::cout << "Day " << i + 1
                      << " | Price: " << price
                      << " | Signal: " << signalToString(signal)
                      << '\n';
        }

        // [조건문, bool 반환형]
        if (signal == TradeSignal::BUY && !hasPosition)
        {
            if (account.buy(price, quantity, i + 1))
            {
                hasPosition = true;
                ++trades;
            }
        }
        else if (signal == TradeSignal::SELL && hasPosition)
        {
            if (account.sell(price, quantity, i + 1))
            {
                hasPosition = false;
                ++trades;
            }
        }
        else if (verbose)
        {
            std::cout << "Trade Skipped\n";
        }

        // [멤버 함수 호출, 산술 연산자, 조건문]
        const double currentAsset =
            account.getTotalAsset(price);

        if (currentAsset > peakAsset)
        {
            peakAsset = currentAsset;
        }

        const double drawdown =
            (currentAsset - peakAsset) / peakAsset * 100.0;

        if (drawdown < maxDrawdown)
        {
            maxDrawdown = drawdown;
        }
    }

    // [지역 변수, 산술 연산자]
    const double lastPrice =
        stock.getPriceAt(stock.getPriceCount() - 1);

    const double finalAsset =
        account.getTotalAsset(lastPrice);

    const double returnRate =
        (finalAsset - initialCash) / initialCash * 100.0;

    result.valid = true;
    result.executedTrades = trades;
    result.finalAsset = finalAsset;
    result.returnRate = returnRate;
    result.maxDrawdown = maxDrawdown;
    result.totalFees = account.getTotalFees();

    // [멤버 함수 호출, 출력 형식 지정자]
    if (verbose)
    {
        account.printTransactions();
        account.printTransactionSummary();

        std::cout << "[Basic Backtest Summary]\n"
                  << "Executed Trades: " << trades << '\n';

        account.printAccount(lastPrice);

        std::cout << std::fixed
                  << std::setprecision(2)
                  << "Return Rate: " << returnRate << "%\n"
                  << "Max Drawdown: " << maxDrawdown << "%\n";

        std::cout << std::defaultfloat
                  << std::setprecision(6);
    }

    return result;
}

// [함수, 참조자, 예외 처리, 문자열 변환]
bool readInteger(const std::string& label, int& value)
{
    std::cout << label;

    std::string line;

    if (!std::getline(std::cin, line))
        return false;

    try
    {
        std::size_t position = 0;

        long long number =
            std::stoll(line, &position);

        if (position != line.size() ||
            number < std::numeric_limits<int>::min() ||
            number > std::numeric_limits<int>::max())
        {
            return false;
        }

        value = static_cast<int>(number);
        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

// [함수, 참조자, 예외 처리, 문자열 변환]
bool readDouble(const std::string& label, double& value)
{
    std::cout << label;

    std::string line;

    if (!std::getline(std::cin, line))
        return false;

    try
    {
        std::size_t position = 0;

        double number =
            std::stod(line, &position);

        if (position != line.size() ||
            !std::isfinite(number))
        {
            return false;
        }

        value = number;
        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

// [함수, 객체, 배열, 반복문]
StockData makeSampleStock()
{
    StockData stock("SampleCrossTest");

    const double prices[] = {
        100, 100, 100, 100, 100,
        90, 90, 90, 120, 120,
        120, 80, 80
    };

    for (double price : prices)
    {
        stock.addPrice(price);
    }

    return stock;
}

// [함수, 객체, 생성자]
void runSample()
{
    StockData stock = makeSampleStock();
    TradingStrategy strategy(3, 5);

    std::cout << "\n[Sample: no fees]\n";

    runBasicBacktest(
        stock, strategy, 1000.0, 2, 0.0);

    std::cout << "\n[Sample: 0.1% fees]\n";

    runBasicBacktest(
        stock, strategy, 1000.0, 2, 0.001);
}

// [함수, 조건문, 파일 입출력]
void runCustom()
{
    std::cout << "\n[Custom CSV Backtest]\n";

    std::cout
        << "CSV path (Enter = bundled prices.csv): ";

    std::string path;

    if (!std::getline(std::cin, path))
        return;

    if (path.empty())
    {
        path = findCSVPath();
    }

    if (path.empty())
    {
        std::cout
            << "CSV Error: file not found. "
            << "Check the path or working directory.\n";

        return;
    }

    // [클래스, 객체, 파일 입출력]
    StockData stock("UserCSV");

    if (!CSVLoader::loadPrices(path, stock))
        return;

    // [지역 변수, 초기화]
    int shortP = 0;
    int longP = 0;
    int quantity = 0;

    double initialCash = 0.0;
    double feePercent = 0.0;

    // [함수 호출, 조건문, 논리 연산자]
    if (!readInteger("Short MA period: ", shortP) ||
        !readInteger("Long MA period: ", longP) ||
        !readDouble("Initial cash: ", initialCash) ||
        !readInteger("Trade quantity: ", quantity) ||
        !readDouble(
            "Fee rate in % (0.1 = 0.1%): ",
            feePercent))
    {
        std::cout
            << "Input Error: enter valid numbers.\n";

        return;
    }

    // [객체, 생성자]
    TradingStrategy strategy(shortP, longP);

    // [조건문, 논리 연산자]
    if (!strategy.isValid() ||
        stock.getPriceCount() <= longP ||
        initialCash <= 0 ||
        quantity <= 0 ||
        feePercent < 0 ||
        feePercent >= 100)
    {
        std::cout
            << "Input Error: check MA periods, "
            << "data count, cash, quantity and fee.\n";

        return;
    }

    // [함수 호출, 산술 연산자]
    runBasicBacktest(
        stock,
        strategy,
        initialCash,
        quantity,
        feePercent / 100.0);
}

// [함수, 조건문, 참조자]
void check(bool ok,
           const std::string& label,
           int& pass,
           int& fail)
{
    std::cout << label
              << ": " << (ok ? "PASS" : "FAIL")
              << '\n';

    if (ok)
        ++pass;
    else
        ++fail;
}

// [함수, 파일 입출력, 임시 파일]
void testCSVErrors(int& pass, int& fail)
{
    std::filesystem::path tempPath;

    try
    {
        tempPath =
            std::filesystem::temp_directory_path()
            / "quant_project_csv_test.csv";

        // [ofstream, 파일 입출력]
        {
            std::ofstream out(tempPath);

            out << "price\n100\ninvalid\n120\n";
        }

        StockData invalid("InvalidCSV");

        bool rejected =
            !CSVLoader::loadPrices(
                tempPath.string(), invalid);

        check(
            rejected && invalid.getPriceCount() == 0,
            "CSV invalid number rejected atomically",
            pass, fail);

        // [ofstream, 파일 입출력]
        {
            std::ofstream out(tempPath);

            out << "price\n0\n";
        }

        StockData zero("ZeroCSV");

        check(
            !CSVLoader::loadPrices(
                tempPath.string(), zero),
            "CSV zero price rejected",
            pass, fail);

        // [for 반복문, 파일 입출력]
        {
            std::ofstream out(tempPath);

            out << "price\n";

            for (int i = 0; i < 31; ++i)
            {
                out << "100\n";
            }
        }

        StockData overflow("OverflowCSV");

        check(
            !CSVLoader::loadPrices(
                tempPath.string(), overflow) &&
            overflow.getPriceCount() == 0,
            "CSV over 30 prices rejected",
            pass, fail);

        // [for 반복문, 파일 입출력]
        {
            std::ofstream out(tempPath);

            out << "price\n";

            for (int i = 0; i < 30; ++i)
            {
                out << "100\n";
            }
        }

        StockData full("FullCSV");

        check(
            CSVLoader::loadPrices(
                tempPath.string(), full) &&
            full.getPriceCount() == 30,
            "CSV exactly 30 prices accepted",
            pass, fail);

        std::filesystem::remove(tempPath);
    }
    catch (const std::exception& ex)
    {
        std::cout << "CSV Test Error: "
                  << ex.what() << '\n';

        check(
            false,
            "CSV temporary-file tests",
            pass, fail);

        if (!tempPath.empty())
        {
            std::error_code error;

            std::filesystem::remove(
                tempPath, error);
        }
    }
}

// [함수, 객체, 열거형, 조건문]
void runAllTests()
{
    std::cout
        << "\n[Automated Regression Tests]\n";

    // [객체, 생성자]
    StockData stock = makeSampleStock();

    TradingStrategy strategy(3, 5);
    TradingStrategy backwards(5, 3);
    TradingStrategy zeroPeriod(0, 5);
    TradingStrategy equal(5, 5);

    StockData flat("Flat");

    for (int i = 0; i < 6; ++i)
    {
        flat.addPrice(100);
    }

    StockData shortStock("Short");

    for (int i = 0; i < 4; ++i)
    {
        shortStock.addPrice(100);
    }

    // [지역 변수, 초기화]
    int pass = 0;
    int fail = 0;

    // ==========================================
    // 1. 기존 매매 신호 테스트 11개
    // ==========================================

    // [함수 호출, 열거형, 참조자]
    runSignalTest(
        "01 HOLD without crossover",
        strategy.generateSignal(stock, 7),
        TradeSignal::HOLD,
        pass, fail);

    runSignalTest(
        "02 BUY golden cross",
        strategy.generateSignal(stock, 8),
        TradeSignal::BUY,
        pass, fail);

    runSignalTest(
        "03 SELL dead cross",
        strategy.generateSignal(stock, 12),
        TradeSignal::SELL,
        pass, fail);

    runSignalTest(
        "04 HOLD with constant prices",
        strategy.generateSignal(flat, 5),
        TradeSignal::HOLD,
        pass, fail);

    runSignalTest(
        "05 No previous long MA",
        strategy.generateSignal(stock, 4),
        TradeSignal::INVALID,
        pass, fail);

    runSignalTest(
        "06 Too few price records",
        strategy.generateSignal(shortStock, 3),
        TradeSignal::INVALID,
        pass, fail);

    runSignalTest(
        "07 Negative index",
        strategy.generateSignal(stock, -1),
        TradeSignal::INVALID,
        pass, fail);

    runSignalTest(
        "08 Index out of bounds",
        strategy.generateSignal(stock, 13),
        TradeSignal::INVALID,
        pass, fail);

    runSignalTest(
        "09 Wrong MA order",
        backwards.generateSignal(stock, 8),
        TradeSignal::INVALID,
        pass, fail);

    runSignalTest(
        "10 Zero short period",
        zeroPeriod.generateSignal(stock, 8),
        TradeSignal::INVALID,
        pass, fail);

    runSignalTest(
        "11 Equal periods",
        equal.generateSignal(stock, 8),
        TradeSignal::INVALID,
        pass, fail);

    std::cout << "[Signal Test Summary] "
              << "PASS: " << pass
              << " | FAIL: " << fail << "\n";

    // ==========================================
    // 2. 백테스팅 및 수수료 테스트
    // ==========================================

    // [객체, 함수 호출]
    BacktestResult noFee =
        runBasicBacktest(
            stock, strategy,
            1000, 2, 0.0, false);

    BacktestResult withFee =
        runBasicBacktest(
            stock, strategy,
            1000, 2, 0.001, false);

    // [조건문, 비교 연산자]
    check(
        noFee.valid &&
        noFee.executedTrades == 2 &&
        std::abs(noFee.finalAsset - 920.0) < 1e-6 &&
        std::abs(noFee.returnRate + 8.0) < 1e-6 &&
        std::abs(noFee.maxDrawdown + 8.0) < 1e-6,
        "Backtest without fee: 920 / -8.00%",
        pass, fail);

    check(
        withFee.valid &&
        withFee.executedTrades == 2 &&
        std::abs(withFee.totalFees - 0.4) < 1e-6 &&
        std::abs(withFee.finalAsset - 919.6) < 1e-6 &&
        std::abs(withFee.returnRate + 8.04) < 1e-6 &&
        std::abs(withFee.maxDrawdown + 8.04) < 1e-6,
        "Backtest with 0.1% fee: 919.60 / -8.04%",
        pass, fail);

    check(
        !runBasicBacktest(
            shortStock, strategy,
            1000, 2, 0.0, false).valid,
        "Backtest insufficient data rejected",
        pass, fail);

    check(
        !runBasicBacktest(
            stock, backwards,
            1000, 2, 0.0, false).valid,
        "Backtest invalid strategy rejected",
        pass, fail);

    BacktestResult noTrades =
        runBasicBacktest(
            flat, strategy,
            1000, 2, 0.0, false);

    check(
        noTrades.valid &&
        noTrades.executedTrades == 0 &&
        std::abs(noTrades.maxDrawdown) < 1e-6,
        "Flat prices: zero transactions and zero MDD",
        pass, fail);

    // ==========================================
    // 3. 거래 및 수수료 유효성 검사
    // ==========================================

    // [객체, 생성자]
    Portfolio account(500);

    check(
        !account.buy(100, 1, -1) &&
        !account.buy(100, 0, 1) &&
        account.getTransactionCount() == 0,
        "Invalid trade inputs do not create records",
        pass, fail);

    check(
        account.setFeeRate(0.001) &&
        account.buy(100, 1, 2) &&
        !account.setFeeRate(0.002) &&
        !account.sell(120, 2, 3) &&
        account.sell(120, 1, 4) &&
        account.getTransactionCount() == 2,
        "Fee and trade validation",
        pass, fail);

    // [포인터, new 연산자, 동적 객체 생성, delete 연산자]
    Portfolio* dynamicAccount =
        new Portfolio(100.0);

    bool dynamicTrade =
        dynamicAccount->buy(10.0, 2, 1);

    delete dynamicAccount;
    dynamicAccount = nullptr;

    check(
        dynamicTrade,
        "Dynamic allocation (new/delete)",
        pass, fail);

    check(
        account.getTransactionCount() == 2 &&
        std::abs(account.getTotalFees() - 0.22) < 1e-6,
        "Transaction history and fee total",
        pass, fail);

    // ==========================================
    // 4. CSV 파일 테스트
    // ==========================================

    // [파일 입출력, 객체]
    std::string csvPath = findCSVPath();

    StockData loaded("CSVSample");

    check(
        !csvPath.empty() &&
        CSVLoader::loadPrices(csvPath, loaded) &&
        loaded.getPriceCount() == 13,
        "Bundled CSV loaded: 13 records",
        pass, fail);

    testCSVErrors(pass, fail);

    StockData absent("MissingCSV");

    check(
        !CSVLoader::loadPrices(
            "__missing_quant_prices_test_2026__.csv",
            absent),
        "CSV nonexistent file rejected",
        pass, fail);

    // ==========================================
    // 5. 전체 테스트 집계
    // ==========================================

    std::cout << "\n[All Tests Summary]\n"
              << "PASS: " << pass << '\n'
              << "FAIL: " << fail << '\n'
              << "TOTAL: " << pass + fail << '\n';
}

// [main 함수, 반복문, switch 선택문]
int main()
{
    std::cout
        << "Quant Trading Simulator | C++17\n";

    std::cout
        << "Historical simulation only: no real orders.\n";

    // [while 반복문]
    while (true)
    {
        std::cout
            << "\n========== MAIN MENU ==========\n"
            << "1. Run sample backtest (fee 0% / 0.1%)\n"
            << "2. Run custom CSV backtest\n"
            << "3. Run all automated tests\n"
            << "0. Exit\n";

        // [지역 변수, 초기화]
        int choice = -1;

        if (!readInteger("Select: ", choice))
        {
            if (std::cin.eof())
                break;

            std::cout << "Invalid menu input.\n";
            continue;
        }

        // [switch문, 함수 호출]
        switch (choice)
        {
        case 1:
            runSample();
            break;

        case 2:
            runCustom();
            break;

        case 3:
            runAllTests();
            break;

        case 0:
            std::cout << "Goodbye.\n";
            return 0;

        default:
            std::cout
                << "Choose 0, 1, 2 or 3.\n";
            break;
        }
    }

    // [반환문]
    return 0;
}
