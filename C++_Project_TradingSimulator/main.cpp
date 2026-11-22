
#include <iostream>
#include <string>

// [헤더 파일 포함]
// 다른 파일에서 선언한 클래스를 main.cpp에서 사용한다.
#include "StockData.h"
#include "Portfolio.h"

using namespace std;

int main()
{
    cout << "================================" << endl;
    cout << " Quant Trading Simulator" << endl;
    cout << "================================" << endl;

    // ==========================================
    // 기능 1. 주가 데이터 관리
    // ==========================================

    // [클래스와 객체]
    // StockData는 클래스이고 stock1은 실제 객체이다.
    // new 없이 생성한 지역 객체는 스코프 종료 시 자동 소멸한다.
    StockData stock1("Samsung");

    // [멤버 접근 연산자 .]
    // 객체의 public 멤버 함수에 접근하여
    // 과거 5일간의 가상 주가를 저장한다.
    stock1.addPrice(50000);
    stock1.addPrice(52000);
    stock1.addPrice(51000);
    stock1.addPrice(54000);
    stock1.addPrice(55000);

    cout << "\n[Stock Price History]\n";

    // [멤버 함수 호출]
    // stock1 객체에 저장된 데이터를 출력한다.
    stock1.printInfo();

    // ==========================================
    // 기능 2. 이동평균선 계산
    // ==========================================

    cout << "\n[Moving Average Analysis]\n";

    // [함수와 매개변수]
    // calculateMA()에 기간을 전달한다.
    // 함수에서 계산한 double 값을 반환받아 출력한다.
    cout << "3-Day MA: "
         << stock1.calculateMA(3) << endl;

    cout << "5-Day MA: "
         << stock1.calculateMA(5) << endl;

    // ==========================================
    // 기능 3. 모의 매수·매도
    // ==========================================

    // [포인터]
    // Portfolio*는 Portfolio 객체의 주소를
    // 저장할 수 있는 포인터 자료형이다.

    // [동적 객체 생성]
    // new를 사용하여 Portfolio 객체를 동적으로 생성한다.
    // 생성자에 초기 투자금 100만원을 전달한다.
    Portfolio* account = new Portfolio(1000000);

    cout << "\n[Trading Simulation]\n";

    // [포인터 멤버 접근 연산자 ->]
    // ->를 이용해 포인터가 가리키는 객체의
    // public 멤버 함수를 호출한다.

    // 주당 50000원에 10주 매수
    account->buy(50000, 10);

    // 주당 55000원에 5주 매도
    account->sell(55000, 5);

    // [멤버 함수]
    // 현재 주가 55000원을 기준으로 평가자산 출력
    account->printAccount(55000);

    // ==========================================
    // 기능 4. 거래 오류 검사
    // ==========================================

    cout << "\n[Trading Error Test]\n";

    // [조건문]
    // buy() 내부에서 잔고가 충분한지 검사한다.
    // 현금이 부족하므로 매수 실패가 출력되어야 한다.
    account->buy(100000, 100);

    // [조건문]
    // sell() 내부에서 보유 수량을 검사한다.
    // 현재 보유한 주식은 5주이므로 매도 실패한다.
    account->sell(55000, 100);

    // ==========================================
    // 동적 메모리 해제
    // ==========================================

    // [delete]
    // new로 생성한 객체를 사용한 후 메모리를 해제한다.
    // delete 시 객체의 소멸자도 호출된다.
    delete account;

    // [nullptr]
    // 해제한 메모리 주소를 더 이상 가리키지 않도록 한다.
    account = nullptr;

    return 0;
}
