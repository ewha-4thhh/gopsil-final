/* ===================== 1번. 이 파일을 지침대로 고치세요 =====================
   ▶ 1-1 헤더가드를 쓰고, 헤더파일에서는 using 지시자를 쓰지 않기
   ▶ 1-2 namespace 이름을 본인 이름학번으로
   ▶ 1-3 멤버변수와 test 함수를 파생 클래스에서 바로 쓸 수 있게 하기
   ▶ 1-4 testID, testPrice: 조건이 맞지 않으면 bookException을 던지기
         (메시지 "Invalid book id", "Invalid book price")
   ▶ 1-5 소멸자를 가상함수로(default), print 함수를 가상함수로
   ========================================================================== */
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

namespace yourNameID
{
    class book
    {
    private:
        std::string title;   // 제목 (띄어쓰기 없는 한 단어)
        int id;              // 1~1000
        int price;           // 0~50000
        void testID()
        {
            if (id < 1 || id > 1000)
                std::cout << "Invalid book id\n"; std::exit(1);
        }
        void testPrice()
        {
            if (price < 0 || price > 50000)
                std::cout << "Invalid book price\n"; std::exit(1);
        }
    public:
        book(const std::string& t = "no title yet", int d = 1, int p = 0)
            : title{ t }, id{ d }, price{ p }
        {
            testID(); testPrice();
        }
        void setTitle(const std::string& t) { title = t; }
        void setID(int d) { id = d; testID(); }
        void setPrice(int p) { price = p; testPrice(); }
        void print(std::ostream& os = std::cout) const
        {
            os << title << "(";
            os.fill('0');
            os.width(4);
            os << id << "): ";
            os.fill(' ');
            os << price << " won\n";
        }
        const std::string& getTitle() const { return title; }
        int getID() const { return id; }
        int getPrice() const { return price; }
        friend std::ostream& operator<<(std::ostream& os, const book& b)
        {
            b.print(os);
            return os;
        }
    };
}
