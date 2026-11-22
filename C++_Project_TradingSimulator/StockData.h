
#ifndef STOCKDATA_H
#define STOCKDATA_H

#include <string>

// [클래스]
// 클래스는 데이터(멤버 변수)와 기능(멤버 함수)을
// 하나로 묶어서 관리하는 사용자 정의 자료형이다.
// 본 프로젝트에서는 주식 종목명과 과거 주가를 관리한다.
class StockData
{
private:
    // [접근 지정자 및 캡슐화]
    // private 멤버는 클래스 외부에서 직접 접근할 수 없다.
    // 주가 데이터를 외부에서 임의로 변경하지 못하게 하고,
    // addPrice() 멤버 함수를 통해 관리한다.
    std::string stockName;

    // [배열]
    // 동일한 자료형의 데이터를 연속적으로 저장한다.
    // 여기서는 최근 5일간의 주가를 저장한다.
    double prices[5];

    // [멤버 변수]
    // 배열에 실제로 저장된 주가의 개수를 관리한다.
    int priceCount;

public:
    // [생성자]
    // 객체가 생성될 때 자동으로 호출되는 특수한 함수이다.
    // 주식 종목명을 전달받아 초기화한다.
    StockData(std::string name);

    // [멤버 함수]
    // 객체가 가진 데이터를 처리하는 함수들이다.
    void addPrice(double p);
    void printInfo() const;

    // [함수와 반환값]
    // 최근 period일의 이동평균을 계산하여 반환한다.
    double calculateMA(int period) const;
};

#endif
