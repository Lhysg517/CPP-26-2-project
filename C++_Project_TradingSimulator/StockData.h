
#ifndef STOCKDATA_H
#define STOCKDATA_H

#include <string>

// [개념: 클래스]
// 주식 종목명과 과거 주가 데이터를 관리하는 클래스
class StockData
{
private:
    // [개념: 접근 지정자 private]
    // 외부에서 직접 수정할 수 없는 멤버 변수

    // [개념: string]
    // 주식 종목명을 저장하는 문자열
    std::string stockName;

    // [개념: 배열]
    // 주가 데이터를 최대 30개 저장한다.
    double prices[30];

    // [개념: 멤버 변수]
    // 현재 저장된 주가 데이터 개수
    int priceCount;

public:
    // [개념: 접근 지정자 public]
    // 클래스 외부에서 사용할 수 있는 함수

    // [개념: 생성자]
    // 객체를 생성할 때 종목명을 초기화한다.
    StockData(std::string name);

    // [개념: 멤버 함수]
    // 새로운 주가를 배열에 저장한다.
    void addPrice(double p);

    // 저장된 종목명과 주가 데이터를 출력한다.
    // [개념: const 멤버 함수]
    void printInfo() const;

    // 가장 최근 데이터를 기준으로 이동평균 계산
    double calculateMA(int period) const;

    // [11월 29일 추가 기능]
    // 특정 날짜를 기준으로 이동평균 계산
    double calculateMAAt(int endIndex, int period) const;
};

#endif