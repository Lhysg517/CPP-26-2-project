
#include "StockData.h"
#include <iostream>

using namespace std;

// [클래스 외부에서 생성자 정의]
// ::는 범위 지정 연산자이다.
// StockData::StockData는 StockData 클래스의
// 생성자라는 의미이다.
// 객체 생성 시 종목명과 주가 개수를 초기화한다.
StockData::StockData(string name)
{
    stockName = name;
    priceCount = 0;
}

// [멤버 함수, 조건문, 배열]
// 주가를 배열에 추가하는 함수이다.
// private 멤버 변수라도 클래스 내부 함수에서는 접근할 수 있다.
void StockData::addPrice(double p)
{
    // [조건문 및 논리 연산자]
    // &&는 두 조건이 모두 참일 때만 참이 된다.
    // 배열이 가득 차지 않았고 가격이 양수일 때 저장한다.
    if (priceCount < 5 && p > 0)
    {
        // [배열 인덱스]
        // 배열 인덱스는 0부터 시작한다.
        // priceCount 위치에 새로운 가격을 저장한다.
        prices[priceCount] = p;

        // [증가 연산자]
        // 저장된 주가 개수를 1 증가시킨다.
        priceCount++;
    }
    else
    {
        cout << "Price Add Failed: Invalid Price or Full Array"
             << endl;
    }
}

// [멤버 함수와 반복문]
// 저장된 모든 주가를 차례대로 출력한다.
// const는 함수가 객체의 일반 멤버 변수를 변경하지 않는다는 뜻이다.
void StockData::printInfo() const
{
    cout << "Stock Name: " << stockName << endl;

    // [반복문: for]
// 배열에 저장된 주가 개수만큼 반복한다.
    for (int i = 0; i < priceCount; i++)
    {
        // [배열 요소 접근]
        // prices[i]는 i번째 주가를 의미한다.
        cout << "Day " << i + 1
             << " Price: " << prices[i] << endl;
    }
}

// [함수, 조건문, 반복문]
// 이동평균선은 일정 기간의 주가를 평균낸 값이다.
// 예: 5일 이동평균 = 최근 5일 주가 합계 / 5
double StockData::calculateMA(int period) const
{
    // [조건문]
    // 계산 기간이 0 이하이거나 저장된 데이터보다 길면
    // 정상적인 이동평균 계산이 불가능하다.
    if (period <= 0 || period > priceCount)
    {
        cout << "Moving Average Failed: Invalid Period"
             << endl;
        return 0;
    }

    double sum = 0;

    // [반복문 및 배열]
    // 최근 period일에 해당하는 배열 요소의 합계를 구한다.
    // 예: priceCount = 5, period = 3이면
    // prices[2], prices[3], prices[4]를 더한다.
    for (int i = priceCount - period; i < priceCount; i++)
    {
        // [복합 대입 연산자]
        // sum += prices[i]는
        // sum = sum + prices[i]와 같다.
        sum += prices[i];
    }

    // [함수 반환값]
    // 계산한 평균을 함수를 호출한 곳으로 돌려준다.
    return sum / period;
}
