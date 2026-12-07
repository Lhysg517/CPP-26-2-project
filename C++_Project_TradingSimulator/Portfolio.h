#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <vector>
#include "Transaction.h"

// [클래스]
class Portfolio
{
private:
    // [접근 지정자, 데이터 은닉, 멤버 변수]
    double cash;
    int shares;

    // [STL vector, 템플릿, 객체]
    std::vector<Transaction> transactions;

public:
    // [생성자, 매개변수]
    Portfolio(double initialCash);

    // [멤버 함수, bool 반환형, 매개변수]
    bool buy(double price, int quantity);
    bool sell(double price, int quantity);

    // [const 멤버 함수]
    void printAccount(double currentPrice) const;

    // [접근자, const 멤버 함수, 반환형]
    double getTotalAsset(double currentPrice) const;

    // [const 멤버 함수, STL vector, 반복문]
    void printTransactions() const;
};

#endif