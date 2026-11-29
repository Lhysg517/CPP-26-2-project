
#include "Portfolio.h"
#include <iostream>

// [개념: 생성자]
// 초기 현금과 보유 수량을 설정한다.
Portfolio::Portfolio(double initialCash)
{
    cash = initialCash;
    shares = 0;
}

// =============================================
// 매수 함수
// =============================================

bool Portfolio::buy(double price, int quantity)
{
    // [개념: 조건문, 논리 OR]
    // 가격 또는 수량이 잘못된 경우
    if (price <= 0 || quantity <= 0)
    {
        std::cout
            << "Buy Failed: Invalid Price or Quantity"
            << std::endl;

        return false;
    }

    // [개념: 산술 연산자]
    // 매수에 필요한 총 금액 계산
    double cost = price * quantity;

    // [개념: 비교 연산자]
    // 현금이 부족하면 매수 불가
    if (cash < cost)
    {
        std::cout << "Buy Failed: Not Enough Cash"
                  << std::endl;

        return false;
    }

    // [개념: 복합 대입 연산자]
    // 매수 금액만큼 현금 감소
    cash -= cost;

    // 매수 수량만큼 보유 주식 증가
    shares += quantity;

    std::cout << "Buy Success: "
              << quantity << " shares at "
              << price << std::endl;

    return true;
}

// =============================================
// 매도 함수
// =============================================

bool Portfolio::sell(double price, int quantity)
{
    // [개념: 조건문]
    // 가격 또는 수량이 잘못된 경우
    if (price <= 0 || quantity <= 0)
    {
        std::cout
            << "Sell Failed: Invalid Price or Quantity"
            << std::endl;

        return false;
    }

    // 보유한 주식보다 많이 매도할 수 없다.
    if (shares < quantity)
    {
        std::cout << "Sell Failed: Not Enough Shares"
                  << std::endl;

        return false;
    }

    // [개념: 복합 대입 연산자]
    // 매도 금액만큼 현금 증가
    cash += price * quantity;

    // 매도 수량만큼 보유 주식 감소
    shares -= quantity;

    std::cout << "Sell Success: "
              << quantity << " shares at "
              << price << std::endl;

    return true;
}

// =============================================
// 포트폴리오 출력 함수
// =============================================

void Portfolio::printAccount(double currentPrice) const
{
    // [개념: 산술 연산]
    // 총 평가자산 = 현금 + 주식 평가금액
    double totalAsset = cash + shares * currentPrice;

    std::cout << "[Portfolio Status]" << std::endl;

    std::cout << "Cash: "
              << cash << std::endl;

    std::cout << "Shares: "
              << shares << std::endl;

    std::cout << "Total Asset: "
              << totalAsset << std::endl;
}