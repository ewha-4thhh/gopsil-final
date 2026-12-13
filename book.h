/* ▶ [공통] 헤더가드 */
#pragma once

/* ▶ [공통] 필요한 것 include (헤더파일엔 using 지시자를 쓰지 않고 std::를 붙임) */
#include <iostream>
#include <string>

/* ▶ [실습14] 예외클래스에 메시지를 넣어 던지려면 예외클래스 헤더 include */
#include "bookException.h"

/* ▶ [공통] 본인이름학번의 네임스페이스 */
namespace leedahae2449069
{
    class book
    {
    /* ▶ [실습12] private을 protected로 */
    protected:
        std::string title;   // 제목 (띄어쓰기 없는 한 단어)
        int id;              // 1~1000
        int price;           // 0~50000

        /* ▶ [실습14] std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경 */
        void testID()
        {
            if (id < 1 || id > 1000)
                throw bookException{ "Invalid book id" };
        }
        void testPrice()
        {
            if (price < 0 || price > 50000)
                throw bookException{ "Invalid book price" };
        }

    public:
        /* ▶ [이전 실습] 생성자: 모든 멤버변수 초기화, 기본값 설정, test멤버함수 호출 */
        book(const std::string& t = "no title yet", int d = 1, int p = 0)
            : title{ t }, id{ d }, price{ p }
        {
            testID(); testPrice();
        }

        /* ▶ [실습13] 가상소멸자 */
        virtual ~book() = default;

        /* ▶ [실습11] input: 매개변수를 std::istream&로, 기본값은 std::cin으로 */
        void input(std::istream& is = std::cin)
        {
            std::cout << "Enter book title: ";
            is >> title;
            std::cout << "Enter book ID: ";
            is >> id; testID();
            std::cout << "Enter book price: ";
            is >> price; testPrice();
        }

        /* ▶ [이전 실습] set 접근함수: 값을 넣고 test멤버함수 호출 */
        void setTitle(const std::string& t) { title = t; }
        void setID(int d) { id = d; testID(); }
        void setPrice(int p) { price = p; testPrice(); }

        /* ▶ [실습11] print: 매개변수를 std::ostream&로, 기본값은 std::cout으로, 공백채움문자설정과 출력폭설정으로 변경하기 */
        /* ▶ [실습13] print함수를 가상으로 */
        virtual void print(std::ostream& os = std::cout) const
        {
            os << title << "(";
            os.fill('0');     // 공백채움문자 설정
            os.width(4);      // 출력폭 설정 (바로 다음 출력 1번만)
            os << id << "): ";
            os.fill(' ');     // 채움문자 원래대로
            os << price << " won\n";
        }

        /* ▶ [이전 실습] const get 접근함수 */
        const std::string& getTitle() const { return title; }
        int getID() const { return id; }
        int getPrice() const { return price; }

        /* ▶ [실습11] 출력연산자<<: print함수를 이용 */
        friend std::ostream& operator<<(std::ostream& os, const book& b)
        {
            b.print(os);
            return os;
        }

        /* ▶ [실습11] 입력연산자>>: input함수를 이용 */
        friend std::istream& operator>>(std::istream& is, book& b)
        {
            b.input(is);
            return is;
        }
    };
}
