/* ▶ [공통] 헤더가드, include */
#pragma once
#include <iostream>
#include <string>
#include "book.h"

/* ▶ [공통] 본인이름학번의 네임스페이스 */
namespace leedahae2449069
{
    /* ▶ [실습12] eBook.h: book을 공개적으로 상속하는 eBook 정의 (멤버함수는 모두 인라인) */
    class eBook : public book
    {
    private:
        /* ▶ [실습12] private: 멤버 추가 */
        double rate;   // 판매 비율 0~100 (%)

        /* ▶ [실습12] private: 추가한 멤버의 조건이 맞지 않을 경우 프로그램 종료하는 test멤버함수 */
        /* ▶ [실습14] std::exit함수를 호출하는 부분을 예외클래스에 메시지를 넣어 던지게 변경 */
        void testRate()
        {
            if (rate < 0 || rate > 100)
                throw bookException{ "Invalid eBook rate" };
        }

    public:
        /* ▶ [실습12] 생성자: 모든 멤버변수 초기화, 기본값 설정, book 생성자 호출, test멤버함수 호출 */
        eBook(const std::string& t = "no title yet", int d = 1, int p = 0, double r = 80)
            : book{ t, d, p }, rate{ r }
        {
            testRate();
        }

        /* ▶ [실습12] 접근함수들: 추가한 멤버 get, set함수 */
        double getRate() const { return rate; }
        void setRate(double r) { rate = r; testRate(); }

        /* ▶ [실습12] print(재정의) */
        /* ▶ [실습13] print함수를 가상으로 (virtual, override는 자식 쪽에선 선택) */
        virtual void print(std::ostream& os = std::cout) const override
        {
            os << title << "(";
            os.fill('0');
            os.width(4);
            os << id << "): ";
            os.fill(' ');
            os << price * rate / 100 << " won (eBook)\n";
        }

        /* ▶ [실습12] 출력연산자<< */
        friend std::ostream& operator<<(std::ostream& os, const eBook& e)
        {
            e.print(os);
            return os;
        }

        /* ▶ [실습12] 입력연산자>> */
        friend std::istream& operator>>(std::istream& is, eBook& e)
        {
            e.input(is);   // 물려받은 book의 input (title, id, price)
            std::cout << "Enter eBook rate: ";
            is >> e.rate; e.testRate();
            return is;
        }
    };
}
