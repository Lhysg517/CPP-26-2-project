
#include "Portfolio.h"
#include <iostream>

using namespace std;

// [생성자 및 범위 지정 연산자]
// Portfolio::Portfolio는 Portfolio 클래스의 생성자이다.
// 객체가 생성되면 초기 투자금으로 cash를 설정하고
// 보유 주식 수량을 0으로 초기화한다.
Portfolio::Portfolio(double initialCash)
{
    cash = initialCash;
    shares = 0;
}

// [멤버 함수, 조건문, bool 반환값]
// 매수하기 전에 입력값과 잔고를 검사한다.
// 거래에 성공하면 현금이 감소하고 보유 주식 수가 증가한다.
bool Portfolio::buy(double price, int quantity)
{
    // [조건문, 논리 연산자]
    // 가격이나 수량 중 하나라도 0 이하이면 잘못된 입력이다.
    if (price <= 0 || quantity <= 0)
    {
        cout << "Buy Failed: Invalid Input" << endl;
        return false;
    }

    // [산술 연산자]
    // 총 매수 비용 = 주식 가격 × 매수 수량
    double cost = price * quantity;

    // [조건문]
    // 계좌에 있는 현금보다 매수 비용이 크면 매수를 거부한다.
    if (cash < cost)
    {
        cout << "Buy Failed: Not Enough Cash" << endl;
        return false;
    }

    // [복합 대입 연산자]
    // 매수 비용만큼 현금을 차감한다.
    // 매수 수량만큼 보유 주식 수를 증가시킨다.
    cash -= cost;
    shares += quantity;

    cout << "Buy Success: "
         << quantity << " shares at "
         << price << endl;

    // [함수 반환값]
    // 매수에 성공했음을 호출한 함수에 알린다.
    return true;
}

// [멤버 함수, 조건문]
// 매도 전에 입력값과 보유 주식 수를 확인한다.
bool Portfolio::sell(double price, int quantity)
{
    // [조건문]
    // 유효하지 않은 가격 또는 수량 차단
    if (price <= 0 || quantity <= 0)
    {
        cout << "Sell Failed: Invalid Input" << endl;
        return false;
    }

    // [조건문]
    // 보유한 주식보다 많은 수량을 매도할 수 없다.
    if (shares < quantity)
    {
        cout << "Sell Failed: Not Enough Shares" << endl;
        return false;
    }

    // [복합 대입 연산자]
    // 매도 금액만큼 현금을 증가시킨다.
    // 매도한 수량만큼 보유 주식을 감소시킨다.
    cash += price * quantity;
    shares -= quantity;

    cout << "Sell Success: "
         << quantity << " shares at "
         << price << endl;

    return true;
}

// [const 멤버 함수, 산술 연산]
// 현재 주가를 이용해 보유 주식 가치를 계산한다.
// 총 평가자산 = 보유 현금 + (보유 주식 수 × 현재 주가)
void Portfolio::printAccount(double currentPrice) const
{
    double totalAsset = cash + shares * currentPrice;

    cout << "\n[Portfolio Status]" << endl;
    cout << "Cash: " << cash << endl;
    cout << "Shares: " << shares << endl;
    cout << "Total Asset: " << totalAsset << endl;
}
