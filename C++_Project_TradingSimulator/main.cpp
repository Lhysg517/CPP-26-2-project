
#include <iostream>
#include "StockData.h"
#include "Portfolio.h"

int main()
{
    std::cout << "Quant Trading Simulator"
              << std::endl;

    // ==========================================
    // 1. 주가 데이터 관리
    // ==========================================

    // [개념: 클래스, 객체, 생성자]
    // StockData 클래스의 지역 객체 생성
    StockData stock1("Samsung");

    // [개념: 멤버 함수 호출]
    // 주가 데이터 5개 저장
    stock1.addPrice(50000);
    stock1.addPrice(52000);
    stock1.addPrice(51000);
    stock1.addPrice(54000);
    stock1.addPrice(55000);

    std::cout << "\n[Stock Price History]"
              << std::endl;

    // [개념: 객체 멤버 접근 연산자 .]
    stock1.printInfo();

    // ==========================================
    // 2. 기존 이동평균선 계산
    // ==========================================

    std::cout << "\n[Moving Average Analysis]"
              << std::endl;

    std::cout << "3-Day MA: "
              << stock1.calculateMA(3)
              << std::endl;

    std::cout << "5-Day MA: "
              << stock1.calculateMA(5)
              << std::endl;

    // ==========================================
    // 3. 11월 29일 추가 기능
    // 과거 날짜별 이동평균 계산
    // ==========================================

    // 여섯 번째 주가 추가
    stock1.addPrice(56000);

    std::cout
        << "\n[Historical Moving Average Test]"
        << std::endl;

    // [개념: 매개변수, 반환값]
    // 인덱스 4 = 5일차
    // 최근 5일 주가 평균
    std::cout << "Day 5 MA: "
              << stock1.calculateMAAt(4, 5)
              << std::endl;

    // 인덱스 5 = 6일차
    // 2일차부터 6일차까지의 평균
    std::cout << "Day 6 MA: "
              << stock1.calculateMAAt(5, 5)
              << std::endl;

    // ==========================================
    // 4. 포트폴리오 모의 매매
    // ==========================================

    // [개념: 포인터, 동적 객체 생성]
    // new를 이용해 Portfolio 객체 생성
    Portfolio* account = new Portfolio(1000000);

    std::cout << "\n[Trading Simulation]"
              << std::endl;

    // [개념: 포인터 멤버 접근 연산자 ->]
    // 주당 50,000원에 10주 매수
    account->buy(50000, 10);

    // 주당 55,000원에 5주 매도
    account->sell(55000, 5);

    // 현재 주가 55,000원 기준 계좌 출력
    account->printAccount(55000);

    // ==========================================
    // 5. 오류 처리 테스트
    // ==========================================

    std::cout << "\n[Trading Error Test]"
              << std::endl;

    // 현금 부족 상황
    account->buy(100000, 100);

    // 보유 주식 부족 상황
    account->sell(55000, 100);

    // ==========================================
    // 6. 동적 메모리 해제
    // ==========================================

    // [개념: delete 연산자]
    // new로 생성한 객체의 메모리 해제
    delete account;

    // [개념: nullptr]
    // 해제된 객체를 가리키지 않도록 설정
    account = nullptr;

    return 0;
}