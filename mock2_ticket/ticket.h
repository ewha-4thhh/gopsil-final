/* ===================== 1번. 이 파일을 지침대로 고치세요 =====================
   ▶ 1-1 헤더가드를 쓰고, 헤더파일에서는 using 지시자를 쓰지 않기
   ▶ 1-2 namespace 이름을 본인 이름학번으로
   ▶ 1-3 멤버변수와 test 함수를 파생 클래스에서 바로 쓸 수 있게 하기
   ▶ 1-4 testNumber, testPrice: 조건이 맞지 않으면 ticketException을 던지기
         (메시지 "Invalid ticket number", "Invalid ticket price")
   ▶ 1-5 print: 매개변수를 std::ostream&로, 기본값은 std::cout으로.
         number는 공백채움문자 '0', 출력폭 3으로 → viking[007]: 30000 won
   ▶ 1-6 input: 매개변수를 std::istream&로, 기본값은 std::cin으로.
         "Enter ride: ", "Enter number: ", "Enter price: "를 출력하면서
         ride, number, price 순서로 읽고 각각 test 호출
   ▶ 1-7 출력연산자<<: print 함수를 이용 / 입력연산자>>: input 함수를 이용
   ▶ 1-8 소멸자를 가상함수로(default), print 함수를 가상함수로
   ========================================================================== */
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

namespace yourNameID
{
    class ticket
    {
    private:
        std::string ride;    // 놀이기구 이름 (띄어쓰기 없는 한 단어)
        int number;          // 1~100
        int price;           // 0~100000
        void testNumber()
        {
            if (number < 1 || number > 100)
                std::cout << "Invalid ticket number\n"; std::exit(1);
        }
        void testPrice()
        {
            if (price < 0 || price > 100000)
            {
                std::cout << "Invalid ticket price\n";
                std::exit(1);
            }
        }
    public:
        ticket(const std::string& r = "no ride", int n = 1, int p = 0)
            : ride{ r }, number{ n }, price{ p }
        {
            testNumber(); testPrice();
        }
        void setRide(const std::string& r) { ride = r; }
        void setNumber(int n) { number = n; testNumber(); }
        void setPrice(int p) { price = p; testPrice(); }
        void print() const
        {
            std::cout << ride << "[" << number << "]: " << price << " won\n";
        }
        const std::string& getRide() const { return ride; }
        int getNumber() const { return number; }
        int getPrice() const { return price; }
    };
}
