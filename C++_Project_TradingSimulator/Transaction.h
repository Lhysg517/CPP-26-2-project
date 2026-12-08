#ifndef TRANSACTION_H
#define TRANSACTION_H

// [열거형]
enum class TransactionType
{
    BUY,
    SELL
};

// [클래스]
class Transaction
{
private:
    // [접근 지정자, 데이터 은닉, 멤버 변수]
    TransactionType type;
    double price;
    int quantity;
    int day;

public:
    // [생성자, 매개변수, 멤버 초기화 리스트]
    Transaction(TransactionType t, double p, int q, int d)
        : type(t), price(p), quantity(q), day(d) {}

    // [접근자, const 멤버 함수, 반환문]
    TransactionType getType() const { return type; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    int getDay() const { return day; }

    // [접근자, 산술 연산자]
    double getAmount() const { return price * quantity; }
};

#endif