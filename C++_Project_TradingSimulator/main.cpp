

#include <iostream>
#include <string>
using namespace std;

// [C++ 수업 개념 1: 클래스]
// 주식 종목명과 과거 주가를 관리하는 클래스
class StockData
{
private:
    // [수업 개념 2: 접근 지정자, 데이터 은닉]
    // 외부에서 직접 수정할 수 없는 멤버 변수
    string stockName;

    // [수업 개념 3: 배열]
    // 최대 5일간의 주가 저장
    double prices[5];

    // 현재 저장된 주가 개수
    int priceCount;

public:
    // [수업 개념 4: 생성자]
    // 객체가 생성될 때 종목명과 주가 개수 초기화
    StockData(string name)
    {
        stockName = name;
        priceCount = 0;
    }

    // [수업 개념 5: 멤버 함수, 조건문, 배열]
    // 주가를 배열에 추가하는 함수
    void addPrice(double p)
    {
        // 배열 범위 초과 및 잘못된 가격 입력 방지
        if (priceCount < 5 && p > 0)
        {
            prices[priceCount] = p;
            priceCount++;
        }
        else
        {
            cout << "가격을 추가할 수 없습니다." << endl;
        }
    }

    // [수업 개념 6: 멤버 함수, 반복문]
    // 저장된 주가 목록 출력
    void printInfo()
    {
        cout << "Stock Name: " << stockName << endl;

        for (int i = 0; i < priceCount; i++)
        {
            cout << "Day " << i + 1
                 << " Price: " << prices[i] << endl;
        }
    }

    // [수업 개념 7: 함수, 반복문, 조건문]
    // 최근 period일의 이동평균선 계산
    double calculateMA(int period)
    {
        // 계산 기간이 0 이하이거나 데이터가 부족한 경우
        if (period <= 0 || period > priceCount)
        {
            cout << "이동평균 계산 불가: 데이터 부족 또는 잘못된 기간" << endl;
            return 0;
        }

        double sum = 0;

        // [수업 개념: 배열과 반복문]
        // 최근 period일의 주가 합계 계산
        for (int i = priceCount - period; i < priceCount; i++)
        {
            sum += prices[i];
        }

        // 주가 합계를 기간으로 나누어 평균 반환
        return sum / period;
    }
};

int main()
{
    cout << "================================" << endl;
    cout << " Quant Trading Simulator" << endl;
    cout << "================================" << endl;

    // [수업 개념 8: 객체 생성 및 생성자 호출]
    // StockData 클래스의 객체 생성
    StockData stock1("Samsung");

    // [수업 개념 9: 객체의 멤버 함수 호출]
    // 과거 5일간의 가상 주가 입력
    stock1.addPrice(50000);
    stock1.addPrice(52000);
    stock1.addPrice(51000);
    stock1.addPrice(54000);
    stock1.addPrice(55000);

    // 주가 데이터 출력
    cout << "\n[Stock Price History]\n";
    stock1.printInfo();

    // [수업 개념 10: 함수 호출 및 반환값 활용]
    // 저장된 주가로 이동평균선 계산
    cout << "\n[Moving Average Analysis]\n";

    cout << "3-Day MA: "
         << stock1.calculateMA(3) << endl;

    cout << "5-Day MA: "
         << stock1.calculateMA(5) << endl;

    return 0;
}
