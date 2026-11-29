
#ifndef PORTFOLIO_H
#define PORTFOLIO_H

// [개념: 클래스]
// 투자자의 현금과 보유 주식을 관리하는 클래스
class Portfolio
{
private:
    // [개념: 데이터 은닉]
    // 외부에서 직접 수정하지 못하도록 private 선언

    double cash;  // 현재 현금
    int shares;   // 현재 보유 주식 수

public:
    // [개념: 생성자]
    // 초기 투자금 설정
    Portfolio(double initialCash);

    // [개념: bool 반환형]
    // 매수 성공 시 true, 실패 시 false
    bool buy(double price, int quantity);

    // 매도 성공 시 true, 실패 시 false
    bool sell(double price, int quantity);

    // 현재 자산 상태 출력
    void printAccount(double currentPrice) const;
};

#endif