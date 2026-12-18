#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <cstddef>
#include <vector>
#include "Transaction.h"

// [클래스]
class Portfolio
{
private:
    // [접근 지정자, 데이터 은닉, 멤버 변수]
    double cash;
    int shares;
    double feeRate;
    double totalFees;

    // [STL vector, 템플릿, 객체]
    std::vector<Transaction> transactions;

public:
    // [생성자, 매개변수]
    Portfolio(double initialCash);

    // [멤버 함수, bool 반환형, 기본 인수]
    bool buy(double price, int quantity, int day = 0);
    bool sell(double price, int quantity, int day = 0);

    // [접근자, const 멤버 함수]
    bool setFeeRate(double newFeeRate);
    double getTotalFees() const;
    double getTotalAsset(double currentPrice) const;
    std::size_t getTransactionCount() const;

    void printAccount(double currentPrice) const;
    void printTransactions() const;
    void printTransactionSummary() const;
};

#endif