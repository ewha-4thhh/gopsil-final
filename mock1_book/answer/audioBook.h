/* ▶ 2-2 audioBook.h를 새로 작성 (헤더가드, 필요한 include) */
#pragma once
#include <iostream>
#include <string>
#include "book.h"

/* ▶ 2-2 본인 이름학번의 namespace 안에 */
namespace leedahae2449069
{
    /* ▶ 2-2 book을 공개 상속하는 audioBook 클래스 */
    class audioBook : public book
    {
    private:
        /* ▶ 2-2 private 멤버변수 int minutes (재생 시간, 1~600) */
        int minutes;

        /* ▶ 2-2 testMinutes: 조건이 맞지 않으면 bookException("Invalid audioBook minutes")을 던지기 */
        void testMinutes()
        {
            if (minutes < 1 || minutes > 600)
                throw bookException{ "Invalid audioBook minutes" };
        }

    public:
        /* ▶ 2-2 생성자: 모든 멤버 기본값 ("no title yet", 1, 0, 60), book 생성자 호출, test 호출 */
        audioBook(const std::string& t = "no title yet", int d = 1, int p = 0, int m = 60)
            : book{ t, d, p }, minutes{ m }
        {
            testMinutes();
        }

        /* ▶ 2-2 minutes의 get, set 접근함수 (set에서 test) */
        int getMinutes() const { return minutes; }
        void setMinutes(int m) { minutes = m; testMinutes(); }

        /* ▶ 2-2 print 오버라이딩: B(0002): 20000 won, 120 min (audio) */
        virtual void print(std::ostream& os = std::cout) const override
        {
            os << title << "(";
            os.fill('0');
            os.width(4);
            os << id << "): ";
            os.fill(' ');
            os << price << " won, " << minutes << " min (audio)\n";
        }
    };
}
