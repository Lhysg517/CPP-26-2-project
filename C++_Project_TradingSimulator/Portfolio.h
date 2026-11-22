
#ifndef PORTFOLIO_H
#define PORTFOLIO_H

// [클래스]
// 모의투자 계좌에 필요한 데이터와 기능을 묶는다.
// StockData는 주가를 관리하고,
// Portfolio는 현금과 보유 주식을 관리한다.
class Portfolio
{
private:
    // [접근 지정자 및 캡슐화]
    // 외부에서 현금과 주식 수량을 직접 수정하지 못하게 한다.
    // 거래 함수에서 조건을 검사한 후에만 변경한다.
    double cash;
    int shares;

public:
    // [생성자]
    // 계좌를 생성할 때 초기 투자금을 설정한다.
    Portfolio(double initialCash);

    // [수업 개념 4: 멤버 함수 및 반환값]
    // bool은 참(true) 또는 거짓(false)을 반환하는 자료형이다.
    // 거래에 성공하면 true, 실패하면 false를 반환한다.
    bool buy(double price, int quantity);
    bool sell(double price, int quantity);

    // [수업 개념 5: const 멤버 함수]
    // 현금, 보유 수량, 총 평가자산을 출력하되
    // 계좌의 데이터를 수정하지 않는다.
    void printAccount(double currentPrice) const;
};

#endif
