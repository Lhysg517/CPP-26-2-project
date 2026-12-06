#include "Portfolio.h"
#include <iostream>

// [생성자, 범위 지정 연산자]
Portfolio::Portfolio(double initialCash)
{
    cash = initialCash;
    shares = 0;
}

// [멤버 함수, bool 반환형, 조건문]
bool Portfolio::buy(double price, int quantity)
{
    if (price <= 0 || quantity <= 0)
    {
        std::cout
            << "Buy Failed: Invalid Price or Quantity"
            << std::endl;
        return false;
    }

    // [지역 변수, 산술 연산자]
    double cost = price * quantity;

    if (cash < cost)
    {
        std::cout << "Buy Failed: Not Enough Cash"
                  << std::endl;
        return false;
    }

    // [복합 대입 연산자]
    cash -= cost;
    shares += quantity;

    std::cout << "Buy Success: " << quantity
              << " shares at " << price
              << std::endl;

    return true;
}

// [멤버 함수, bool 반환형, 조건문]
bool Portfolio::sell(double price, int quantity)
{
    if (price <= 0 || quantity <= 0)
    {
        std::cout
            << "Sell Failed: Invalid Price or Quantity"
            << std::endl;
        return false;
    }

    if (shares < quantity)
    {
        std::cout << "Sell Failed: Not Enough Shares"
                  << std::endl;
        return false;
    }

    // [복합 대입 연산자]
    cash += price * quantity;
    shares -= quantity;

    std::cout << "Sell Success: " << quantity
              << " shares at " << price
              << std::endl;

    return true;
}

// [접근자, const 멤버 함수, 산술 연산자]
double Portfolio::getTotalAsset(double currentPrice) const
{
    return cash + shares * currentPrice;
}

// [const 멤버 함수, 멤버 함수 호출, 표준 출력]
void Portfolio::printAccount(double currentPrice) const
{
    double totalAsset = getTotalAsset(currentPrice);

    std::cout << "[Portfolio Status]" << std::endl;
    std::cout << "Cash: " << cash << std::endl;
    std::cout << "Shares: " << shares << std::endl;
    std::cout << "Total Asset: " << totalAsset << std::endl;
}