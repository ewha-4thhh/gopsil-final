/* ▶ 3 필요한 헤더 include */
#include <iostream>
#include <fstream>   // ifstream
#include <sstream>   // stringstream
#include <vector>
#include <memory>    // unique_ptr, make_unique
#include <cstdlib>   // std::exit
#include "vipTicket.h"

/* ▶ 3-2 본인 이름학번 namespace 안에 printTickets 함수 정의:
         리턴은 없고, 매개변수는 ticket형 unique_ptr를 원소로 가지는 std::vector (const 참조) */
namespace leedahae2449069
{
    void printTickets(const std::vector<std::unique_ptr<ticket>>& v)
    {
        /* ▶ 3-2 범위 for로 원소를 print하고, 마지막에 "count: "와 size를 출력 */
        for (const auto& vi : v)
            vi->print();
        std::cout << "count: " << v.size() << '\n';
    }
}

int main()
{
    /* ▶ 3-1 using 지시자는 main { } 안에서 */
    using namespace std;
    using namespace leedahae2449069;

    /* ▶ 3-3 입력파일스트림객체로 tickets.txt를 열고, 잘 열렸는지 확인 (실패하면 메시지 출력 후 종료) */
    ifstream fin{ "tickets.txt" };
    if (fin.fail())
    {
        cout << "Input file opening failed.\n";
        exit(1);
    }

    /* ▶ 3-4 ticket형 unique_ptr를 원소로 가지는 vector 선언 */
    vector<unique_ptr<ticket>> v;

    /* ▶ 3-4 파일 끝까지 ticket을 읽어 make_unique로 vector에 넣기
             (읽는 동안 std::cout.rdbuf()를 이용해 "Enter ..."가 출력되지 않게) */
    streambuf* origBuf{ cout.rdbuf() };
    cout.rdbuf(nullptr);
    ticket t;
    while (fin >> t)
        v.push_back(make_unique<ticket>(t));
    cout.rdbuf(origBuf);

    /* ▶ 3-4 다 읽으면 파일 닫기 */
    fin.close();

    /* ▶ 3-5 vipTicket("vip", 3, 30000, 10)을 make_unique로 vector에 추가하고 printTickets 호출 */
    v.push_back(make_unique<vipTicket>("vip", 3, 30000, 10));
    printTickets(v);

    /* ▶ 3-6 stringstream 객체를 선언하고, vector 마지막 원소의 print 함수에 stringstream 객체를 넣어 호출 */
    stringstream ss;
    v.back()->print(ss);

    /* ▶ 3-6 stringstream의 버퍼값을 표준스트림으로 출력 */
    cout << ss.str();

    /* ▶ 3-7 try 안에서 discount가 70인 vipTicket 객체를 만들어 출력 */
    try
    {
        vipTicket vt{ "vip2", 4, 40000, 70 };   // discount 70 -> throw
        cout << vt;                             // 실행 안 됨
    }
    /* ▶ 3-7 catch에서 ticketException을 잡아 cerr로 메시지 출력 */
    catch (const ticketException& e)
    {
        cerr << e.getMessage() << '\n';
    }

    /* ▶ 3-8 마지막에 "End of program." 출력 */
    cout << "End of program.\n";

    return 0;
}
