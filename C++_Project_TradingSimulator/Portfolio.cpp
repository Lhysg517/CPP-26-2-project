
#include "Portfolio.h"
#include <iostream>

// [생성자, 범위 지정 연산자]
Portfolio::Portfolio(double initialCash)
{
    // [대입 연산자, 멤버 변수 초기화]
    cash = initialCash;
    shares = 0;
}

// [멤버 함수, bool 반환형, 매개변수]
bool Portfolio::buy(double price, int quantity)
{
    // [조건문, 비교 연산자, 논리 OR]
    if (price <= 0 || quantity <= 0)
    {
        std::cout
            << "Buy Failed: Invalid Price or Quantity"
            << std::endl;

        // [반환문, bool]
        return false;
    }

    // [지역 변수, 산술 연산자]
    double cost = price * quantity;

    // [조건문, 비교 연산자]
    if (cash < cost)
    {
        std::cout << "Buy Failed: Not Enough Cash"
                  << std::endl;

        return false;
    }

    // [복합 대입 연산자]
    cash -= cost;
    shares += quantity;

    // [표준 출력]
    std::cout << "Buy Success: "
              << quantity << " shares at "
              << price << std::endl;

    // [반환문, bool]
    return true;
}

// [멤버 함수, bool 반환형, 매개변수]
bool Portfolio::sell(double price, int quantity)
{
    // [조건문, 논리 OR]
    if (price <= 0 || quantity <= 0)
    {
        std::cout
            << "Sell Failed: Invalid Price or Quantity"
            << std::endl;

        return false;
    }

    // [조건문, 비교 연산자]
    if (shares < quantity)
    {
        std::cout << "Sell Failed: Not Enough Shares"
                  << std::endl;

        return false;
    }

    // [복합 대입 연산자, 산술 연산자]
    cash += price * quantity;
    shares -= quantity;

    std::cout << "Sell Success: "
              << quantity << " shares at "
              << price << std::endl;

    // [반환문, bool]
    return true;
}

// [멤버 함수, const, 매개변수]
void Portfolio::printAccount(double currentPrice) const
{
    // [지역 변수, 산술 연산자]
    double totalAsset = cash + shares * currentPrice;

    // [표준 출력]
    std::cout << "[Portfolio Status]" << std::endl;
    std::cout << "Cash: " << cash << std::endl;
    std::cout << "Shares: " << shares << std::endl;
    std::cout << "Total Asset: " << totalAsset << std::endl;
}