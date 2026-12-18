#include "Portfolio.h"
#include <cmath>
#include <iomanip>
#include <iostream>

// [생성자, 범위 지정 연산자]
Portfolio::Portfolio(double initialCash)
    : cash(initialCash), shares(0), feeRate(0.0), totalFees(0.0)
{
}

// [멤버 함수, bool 반환형, 조건문]
bool Portfolio::setFeeRate(double newFeeRate)
{
    if (!std::isfinite(newFeeRate) || newFeeRate < 0.0 ||
        newFeeRate >= 1.0 || !transactions.empty())
    {
        std::cout << "Fee Rate Failed: Invalid Rate or Existing Trades"
                  << std::endl;
        return false;
    }

    feeRate = newFeeRate;
    return true;
}

// [멤버 함수, bool 반환형, 조건문]
bool Portfolio::buy(double price, int quantity, int day)
{
    if (!std::isfinite(price) || price <= 0 ||
        quantity <= 0 || day < 0)
    {
        std::cout << "Buy Failed: Invalid Price, Quantity or Day"
                  << std::endl;
        return false;
    }

    // [지역 변수, 산술 연산자]
    double amount = price * quantity;
    double fee = amount * feeRate;
    double payment = amount + fee;

    if (!std::isfinite(payment) || cash < payment)
    {
        std::cout << "Buy Failed: Not Enough Cash or Invalid Amount"
                  << std::endl;
        return false;
    }

    // [복합 대입 연산자]
    cash -= payment;
    shares += quantity;
    totalFees += fee;

    // [STL vector, 멤버 함수]
    transactions.emplace_back(
        TransactionType::BUY, price, quantity, day
    );

    std::cout << "Buy Success: " << quantity
              << " shares at " << price
              << " | Fee: " << fee << std::endl;

    return true;
}

// [멤버 함수, bool 반환형, 조건문]
bool Portfolio::sell(double price, int quantity, int day)
{
    if (!std::isfinite(price) || price <= 0 ||
        quantity <= 0 || day < 0)
    {
        std::cout << "Sell Failed: Invalid Price, Quantity or Day"
                  << std::endl;
        return false;
    }

    if (shares < quantity)
    {
        std::cout << "Sell Failed: Not Enough Shares"
                  << std::endl;
        return false;
    }

    // [지역 변수, 산술 연산자]
    double amount = price * quantity;
    double fee = amount * feeRate;
    double proceeds = amount - fee;

    if (!std::isfinite(proceeds))
    {
        std::cout << "Sell Failed: Invalid Amount"
                  << std::endl;
        return false;
    }

    // [복합 대입 연산자]
    cash += proceeds;
    shares -= quantity;
    totalFees += fee;

    // [STL vector, 멤버 함수]
    transactions.emplace_back(
        TransactionType::SELL, price, quantity, day
    );

    std::cout << "Sell Success: " << quantity
              << " shares at " << price
              << " | Fee: " << fee << std::endl;

    return true;
}

// [접근자, const 멤버 함수, 산술 연산자]
double Portfolio::getTotalAsset(double currentPrice) const
{
    return cash + shares * currentPrice;
}

// [접근자, const 멤버 함수]
double Portfolio::getTotalFees() const
{
    return totalFees;
}

// [접근자, const 멤버 함수, STL vector]
std::size_t Portfolio::getTransactionCount() const
{
    return transactions.size();
}

// [const 멤버 함수, 멤버 함수 호출]
void Portfolio::printAccount(double currentPrice) const
{
    std::cout << "[Portfolio Status]" << std::endl;
    std::cout << "Cash: " << cash << std::endl;
    std::cout << "Shares: " << shares << std::endl;
    std::cout << "Total Asset: "
              << getTotalAsset(currentPrice) << std::endl;
}

// [const 멤버 함수, STL vector, 반복문, 참조자]
void Portfolio::printTransactions() const
{
    std::cout << "[Transaction History]" << std::endl;

    std::cout << std::left
              << std::setw(5) << "No."
              << std::setw(6) << "Day"
              << std::setw(8) << "Type"
              << std::setw(10) << "Price"
              << std::setw(11) << "Quantity"
              << "Amount" << std::endl;

    if (transactions.empty())
    {
        std::cout << "No transactions recorded." << std::endl;
    }

    // [for 반복문, const 참조자]
    for (std::size_t i = 0; i < transactions.size(); i++)
    {
        const Transaction& record = transactions[i];

        // [조건 연산자, 열거형]
        const char* typeName =
            record.getType() == TransactionType::BUY
            ? "BUY" : "SELL";

        std::cout << std::setw(5) << i + 1;

        if (record.getDay() == 0)
            std::cout << std::setw(6) << "-";
        else
            std::cout << std::setw(6) << record.getDay();

        std::cout << std::setw(8) << typeName
                  << std::setw(10) << record.getPrice()
                  << std::setw(11) << record.getQuantity()
                  << record.getAmount() << std::endl;
    }

    std::cout << "Total Transactions: "
              << getTransactionCount() << std::endl;

    std::cout << std::right;
}

// [const 멤버 함수, STL vector, 반복문, 열거형, 산술 연산자]
void Portfolio::printTransactionSummary() const
{
    // [지역 변수, 초기화]
    int buyCount = 0;
    int sellCount = 0;
    double totalBuyAmount = 0.0;
    double totalSellAmount = 0.0;

    // [범위 기반 for 반복문, const 참조자]
    for (const Transaction& record : transactions)
    {
        if (record.getType() == TransactionType::BUY)
        {
            buyCount++;
            totalBuyAmount += record.getAmount();
        }
        else
        {
            sellCount++;
            totalSellAmount += record.getAmount();
        }
    }

    // [표준 출력, 산술 연산자]
    std::cout << "[Transaction Summary]" << std::endl;
    std::cout << "BUY Count: " << buyCount << std::endl;
    std::cout << "SELL Count: " << sellCount << std::endl;
    std::cout << "Total BUY Amount: "
              << totalBuyAmount << std::endl;
    std::cout << "Total SELL Amount: "
              << totalSellAmount << std::endl;
    std::cout << "Total Trading Fees: "
              << totalFees << std::endl;
    std::cout << "Net Trade Cash Flow: "
              << totalSellAmount - totalBuyAmount - totalFees
              << std::endl;
}