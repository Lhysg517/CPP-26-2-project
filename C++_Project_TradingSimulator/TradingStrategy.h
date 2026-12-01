#ifndef TRADINGSTRAEGY_H
#define TRADINGSTRATEGY_H

//[클래스]
class TradingStrategy
{
    private:
    //[접근 지정자, 데이터 은닉, 멤버 변수]
    int shortPeriod;
    int longPeriod;

    public:
    //[생성자, 매개변수]
    TradingStrategy(int shortP, int longP);

    //[멤버 함수, const]
    void printInfo() const;

    //[멤버 함수, bool 봔환형 ,const]
    bool isValid() const;
};

#endif



