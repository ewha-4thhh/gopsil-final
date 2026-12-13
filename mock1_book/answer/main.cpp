/* ▶ 3 필요한 헤더 include */
#include <iostream>
#include <memory>   // unique_ptr, make_unique
#include <vector>
#include "audioBook.h"

int main()
{
    /* ▶ 3-1 using 지시자는 main { } 안에서 */
    using namespace std;
    using namespace leedahae2449069;

    /* ▶ 3-2 book형 unique_ptr를 원소로 가지는 vector 선언 */
    vector<unique_ptr<book>> v;

    /* ▶ 3-2 make_unique로 book("A", 1, 10000) 1개와 audioBook("B", 2, 20000, 120) 1개를 넣기 */
    v.push_back(make_unique<book>("A", 1, 10000));
    v.push_back(make_unique<audioBook>("B", 2, 20000, 120));

    /* ▶ 3-3 범위 for로 vector 원소를 print */
    for (const auto& vi : v)
        vi->print();

    /* ▶ 3-4 try 안에서 minutes가 700인 audioBook 객체 생성 */
    try
    {
        audioBook ab{ "C", 3, 30000, 700 };   // minutes 700 -> throw
        ab.print();                           // 실행 안 됨
    }
    /* ▶ 3-4 catch에서 bookException을 잡아 cerr로 메시지 출력 */
    catch (const bookException& e)
    {
        cerr << e.getMessage() << '\n';
    }

    /* ▶ 3-5 마지막에 "End of program." 출력 */
    cout << "End of program.\n";

    return 0;
}
