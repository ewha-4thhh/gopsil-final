/* ▶ 1-1 헤더가드를 쓰고, 헤더파일에서는 using 지시자를 쓰지 않기 (using namespace std; 줄 삭제) */
#pragma once
#include <iostream>
#include <string>
/* ▶ 1-4 ticketException을 던지려면 include (exit을 안 쓰니 <cstdlib>는 지워도 됨) */
#include "ticketException.h"

/* ▶ 1-2 namespace 이름을 본인 이름학번으로 */
namespace leedahae2449069
{
    class ticket
    {
    /* ▶ 1-3 멤버변수와 test 함수를 파생 클래스에서 바로 쓸 수 있게 하기 (private → protected) */
    protected:
        std::string ride;    // 놀이기구 이름 (띄어쓰기 없는 한 단어)
        int number;          // 1~100
        int price;           // 0~100000

        /* ▶ 1-4 testNumber, testPrice: 조건이 맞지 않으면 ticketException을 던지기 */
        void testNumber()
        {
            if (number < 1 || number > 100)
                throw ticketException{ "Invalid ticket number" };
        }
        void testPrice()
        {
            if (price < 0 || price > 100000)
                throw ticketException{ "Invalid ticket price" };
        }

    public:
        ticket(const std::string& r = "no ride", int n = 1, int p = 0)
            : ride{ r }, number{ n }, price{ p }
        {
            testNumber(); testPrice();
        }

        /* ▶ 1-8 소멸자를 가상함수로(default) */
        virtual ~ticket() = default;

        void setRide(const std::string& r) { ride = r; }
        void setNumber(int n) { number = n; testNumber(); }
        void setPrice(int p) { price = p; testPrice(); }

        /* ▶ 1-5 print: 매개변수를 std::ostream&로, 기본값은 std::cout으로. number는 공백채움문자 '0', 출력폭 3 */
        /* ▶ 1-8 print 함수를 가상함수로 */
        virtual void print(std::ostream& os = std::cout) const
        {
            os << ride << "[";
            os.fill('0');
            os.width(3);
            os << number << "]: ";
            os.fill(' ');
            os << price << " won\n";
        }

        /* ▶ 1-6 input: 매개변수를 std::istream&로, 기본값은 std::cin으로. 안내 문구 출력, 읽고 test 호출 */
        void input(std::istream& is = std::cin)
        {
            std::cout << "Enter ride: ";
            is >> ride;
            std::cout << "Enter number: ";
            is >> number; testNumber();
            std::cout << "Enter price: ";
            is >> price; testPrice();
        }

        const std::string& getRide() const { return ride; }
        int getNumber() const { return number; }
        int getPrice() const { return price; }

        /* ▶ 1-7 출력연산자<<: print 함수를 이용 */
        friend std::ostream& operator<<(std::ostream& os, const ticket& t)
        {
            t.print(os);
            return os;
        }

        /* ▶ 1-7 입력연산자>>: input 함수를 이용 */
        friend std::istream& operator>>(std::istream& is, ticket& t)
        {
            t.input(is);
            return is;
        }
    };
}
