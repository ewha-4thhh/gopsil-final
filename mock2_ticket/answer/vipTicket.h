/* ▶ 2-2 vipTicket.h를 새로 작성 (헤더가드, 필요한 include) */
#pragma once
#include <iostream>
#include <string>
#include "ticket.h"

/* ▶ 2-2 본인 이름학번의 namespace 안에 */
namespace leedahae2449069
{
    /* ▶ 2-2 ticket을 공개 상속하는 vipTicket 클래스 */
    class vipTicket : public ticket
    {
    private:
        /* ▶ 2-2 private 멤버변수 int discount (할인율 %, 0~50) */
        int discount;

        /* ▶ 2-2 testDiscount: 조건이 맞지 않으면 ticketException("Invalid vipTicket discount")을 던지기 */
        void testDiscount()
        {
            if (discount < 0 || discount > 50)
                throw ticketException{ "Invalid vipTicket discount" };
        }

    public:
        /* ▶ 2-2 생성자: 모든 멤버 기본값 ("no ride", 1, 0, 10), ticket 생성자 호출, test 호출 */
        vipTicket(const std::string& r = "no ride", int n = 1, int p = 0, int dc = 10)
            : ticket{ r, n, p }, discount{ dc }
        {
            testDiscount();
        }

        /* ▶ 2-2 discount의 get, set 접근함수 (set에서 test) */
        int getDiscount() const { return discount; }
        void setDiscount(int dc) { discount = dc; testDiscount(); }

        /* ▶ 2-2 print 오버라이딩: vip[003]: 27000 won (VIP 10%)   가격 = price * (100 - discount) / 100 */
        virtual void print(std::ostream& os = std::cout) const override
        {
            os << ride << "[";
            os.fill('0');
            os.width(3);
            os << number << "]: ";
            os.fill(' ');
            os << price * (100 - discount) / 100 << " won (VIP " << discount << "%)\n";
        }
    };
}
