/* ▶ [공통] 필요한 헤더 include */
#include <iostream>
#include <fstream>   // ifstream, ofstream, fstream
#include <sstream>   // stringstream
#include <string>
#include <vector>
#include <memory>    // unique_ptr, shared_ptr, weak_ptr, make_unique, make_shared
#include <utility>   // std::move
#include <cstdlib>   // std::exit
#include "eBook.h"   // eBook.h 안에 book.h, book.h 안에 bookException.h

/* ▶ [공통] 본인이름학번의 네임스페이스 안에 함수를 정의 */
namespace leedahae2449069
{
    /* ▶ [실습10] printVector 함수: 리턴은 없고, 매개변수는 book형 std::vector */
    void printVectorBook(const std::vector<book>& v)
    {
        /* ▶ [실습10] for구문을 이용하여 원소를 하나씩 출력하고, size와 capacity도 출력 */
        for (const auto& vi : v)
            vi.print();
        std::cout << "size: " << v.size() << ", capacity: " << v.capacity() << '\n';
    }

    /* ▶ [실습11] readWriteBookDataFile 함수: 리턴은 없고, 매개변수는 std::ifstream&형과 std::ofstream&형 2개 */
    void readWriteBookDataFile(std::ifstream& fin, std::ofstream& fout)
    {
        /* ▶ [실습11] book형 std::vector를 선언 */
        std::vector<book> v;

        /* ▶ [실습11] 입력파일스트림객체에서 파일 끝까지 읽어서 vector에 넣기 (push_back 이용) */
        /* ▶ [실습11] 이때 std::cout.rdbuf()를 이용해 "Enter ..."가 출력되지 않게 */
        std::streambuf* origBuf{ std::cout.rdbuf() };
        std::cout.rdbuf(nullptr);
        book b;
        while (fin >> b)
            v.push_back(b);
        std::cout.rdbuf(origBuf);

        /* ▶ [실습11] 출력파일스트림객체에 book형 std::vector를 출력 */
        for (const auto& vi : v)
            fout << vi;
    }

    /* ▶ [실습12] parsingEBook 함수: 리턴은 없고, iostream 객체를 참조전달 매개변수로 */
    void parsingEBook(std::iostream& ios)
    {
        /* ▶ [실습12] iostream 객체에서 eBook 멤버변수들 값을 읽기 */
        eBook e;
        ios >> e;

        /* ▶ [실습12] iostream 객체의 상태플래그를 리셋하고, 맨 끝에서부터 쓰겠다고 설정 (seekp) */
        ios.clear();
        ios.seekp(0, std::ios::end);

        /* ▶ [실습12] iostream 객체에 읽은 값을 써주기 */
        ios << e;
    }
}

int main()
{
    /* ▶ [공통] using 지시자는 cpp파일에서는 영역 { block } 안에서 사용 */
    using namespace std;
    using namespace leedahae2449069;

    // ============================== 실습 9: 스마트포인터 ==============================
    // (원래 실습 9는 bookPtr 클래스로 했어요. bookPtr의 생성자·소멸자·복사·이동은 시험 범위 밖이라
    //  여기서는 book으로 바꿔서 스마트포인터 부분만 연습해요.)
    {
        cout << "\n----- [lab09] smart pointer -----\n";

        /* ▶ [실습9] book형을 가리키는 unique_ptr 객체1을 선언 */
        unique_ptr<book> up1;

        /* ▶ [실습9] book형을 가리키는 unique_ptr 객체2를 선언하면서 원하는 값으로 초기화 (make_unique 사용) */
        auto up2{ make_unique<book>("Java", 2, 20000) };

        /* ▶ [실습9] unique_ptr 객체1에 unique_ptr 객체2를 이동, unique_ptr 객체1이 가리키는 값을 출력 */
        up1 = std::move(up2);
        up1->print();

        /* ▶ [실습9] book형을 가리키는 shared_ptr 객체1을 선언하면서, 원하는 값으로 초기화 */
        auto sp1{ make_shared<book>("Python", 3, 15000) };

        /* ▶ [실습9] book형을 가리키는 shared_ptr 객체2를 선언하면서 shared_ptr 객체1로 초기화 */
        shared_ptr<book> sp2{ sp1 };

        /* ▶ [실습9] shared_ptr 객체1, 객체2에서 use_count 멤버함수 호출한 값을 출력 */
        cout << "sp1.use_count(): " << sp1.use_count() << '\n';
        cout << "sp2.use_count(): " << sp2.use_count() << '\n';

        /* ▶ [실습9] book형을 가리키는 weak_ptr 객체1을 선언하면서 shared_ptr 객체1로 초기화 */
        weak_ptr<book> wp1{ sp1 };

        /* ▶ [실습9] shared_ptr 객체1, 객체2에서 use_count 멤버함수 호출한 값을 출력 */
        cout << "sp1.use_count(): " << sp1.use_count() << '\n';
        cout << "sp2.use_count(): " << sp2.use_count() << '\n';

        /* ▶ [실습9] shared_ptr 객체1에서 reset 멤버함수를 호출한 후 */
        sp1.reset();

        /* ▶ [실습9] shared_ptr 객체1, 객체2에서 use_count 멤버함수 호출한 값을 출력 */
        cout << "sp1.use_count(): " << sp1.use_count() << '\n';
        cout << "sp2.use_count(): " << sp2.use_count() << '\n';

        /* ▶ [실습9] weak_ptr 객체1에서 expired 멤버함수를 호출하여 expired가 아니면 (메모리가 있으면) */
        if (!wp1.expired())
        {
            /* ▶ [실습9] weak_ptr 객체1에서 lock 멤버함수를 호출한 값을 shared_ptr 객체1에 할당 후 */
            sp1 = wp1.lock();

            /* ▶ [실습9] shared_ptr 객체1, 객체2에서 use_count 멤버함수 호출한 값을 출력 */
            cout << "sp1.use_count(): " << sp1.use_count() << '\n';
            cout << "sp2.use_count(): " << sp2.use_count() << '\n';
        }
    }

    // ============================== 실습 10: vector ==============================
    // (원래 실습 10은 bookDynamicArray로 했어요. 동적 배열 클래스는 시험 범위 밖이라
    //  여기서는 book으로 vector 부분만 연습해요.)
    {
        cout << "\n----- [lab10] vector -----\n";

        /* ▶ [실습10] book형 객체1 선언 (원하는 값으로) */
        book b1{ "C++", 7, 30000 };

        /* ▶ [실습10] book형 std::vector 선언, printVectorBook 함수 호출 */
        vector<book> v;
        printVectorBook(v);

        /* ▶ [실습10] std::vector에 push_back()으로 객체1 복사 후, printVectorBook 함수 호출 */
        v.push_back(b1);
        printVectorBook(v);

        /* ▶ [실습10] std::vector에 push_back()으로 객체1 이동 후, printVectorBook 함수 호출 */
        v.push_back(std::move(b1));
        printVectorBook(v);

        /* ▶ [실습10] 객체1에서 print함수를 호출 */
        b1.print();
    }

    // ============================== 실습 11: 파일 스트림 ==============================
    {
        cout << "\n----- [lab11] file stream -----\n";

        /* ▶ [실습11] 입력파일스트림객체를 선언하고 bookData.txt를 열고 파일이 잘 열렸는지 확인 */
        ifstream fin{ "bookData.txt" };
        if (fin.fail())
        {
            cout << "Input file opening failed.\n";
            exit(1);
        }

        /* ▶ [실습11] 출력파일스트림객체를 선언하고 파일명을 표준스트림으로 입력받고, 파일이 잘 열리는지 확인 */
        ofstream fout;
        string fileName;
        cout << "Enter output file name: ";
        cin >> fileName;
        fout.open(fileName);
        if (fout.fail())
        {
            cout << "Output file opening failed.\n";
            exit(1);
        }

        /* ▶ [실습11] readWriteBookDataFile 함수에 입력파일스트림객체와 출력파일스트림객체를 넣고 호출 */
        readWriteBookDataFile(fin, fout);

        /* ▶ [실습11] 입출력파일스트림객체와 파일의 연결을 끊어줌 (파일을 닫아줌) */
        fin.close();
        fout.close();
        cout << fileName << " written.\n";
    }

    // ============================== 실습 12: 상속, stringstream, fstream ==============================
    {
        cout << "\n----- [lab12] inheritance, stringstream, fstream -----\n";

        /* ▶ [실습12] eBook 객체1 생성, set함수로 원하는 값 넣기, print함수로 출력 */
        eBook e1;
        e1.setTitle("title1");
        e1.setID(1);
        e1.setPrice(10000);
        e1.setRate(70);
        e1.print();

        /* ▶ [실습12] 원하는 값을 넣어 eBook 객체2 생성, 출력연산자로 출력 */
        eBook e2{ "title2", 2, 20000, 80 };
        cout << e2;

        /* ▶ [실습12] stringstream 객체를 선언 */
        stringstream ss;

        /* ▶ [실습12] string 객체를 선언, eBookio.txt의 값으로 초기화 */
        string s{ "title3 3 30000 50" };

        /* ▶ [실습12] stringstream 객체에 string 객체를 써주기 */
        ss << s << '\n';

        /* ▶ [실습12] parsingEBook 함수에 인자 stringstream 객체를 넣어 호출 */
        parsingEBook(ss);

        /* ▶ [실습12] 표준스트림으로 stringstream 객체의 버퍼값을 출력 */
        cout << '\n' << ss.str();

        /* ▶ [실습12] fstream 객체를 선언하고 eBookio.txt 파일을 연결 */
        fstream fs{ "eBookio.txt" };

        /* ▶ [실습12] 파일을 잘 읽었는지 체크 후 parsingEBook 함수에 인자로 fstream 객체를 넣어 호출 */
        if (fs.fail())
        {
            cout << "open file failed.\n";
            exit(1);
        }
        parsingEBook(fs);
        fs.close();
        cout << "\neBookio.txt written.\n";
    }

    // ============================== 실습 13: 가상함수, 슬라이싱 ==============================
    {
        cout << "\n----- [lab13] virtual function, slicing -----\n";

        /* ▶ [실습13] slicing problem: eBook 객체를 원하는 값으로 초기화하여 선언한 후 print함수 호출 */
        eBook ve{ "title1", 10, 20000, 70 };
        ve.print();

        /* ▶ [실습13] book 객체를 eBook 객체로 초기화하여 선언한 후 print함수 호출 */
        book vb{ ve };
        vb.print();

        /* ▶ [실습13] defeated (pointer): eBook 객체를 가리키는 포인터변수 선언한 후 print함수 호출 */
        eBook* pe{ &ve };
        pe->print();

        /* ▶ [실습13] book을 가리키는 포인터변수를 선언, eBook 객체를 가리키는 포인터변수를 할당 후 print함수 호출 */
        book* pb;
        pb = pe;
        pb->print();

        /* ▶ [실습13] defeated (dynamic): book을 가리키는 포인터변수를 선언, eBook으로 동적할당, print함수 호출, 동적할당 해제 */
        book* pdyn{ new eBook{ "title2", 20, 30000, 80 } };
        pdyn->print();
        delete pdyn;

        /* ▶ [실습13] defeated (smart pointer): 스마트포인터로도 테스트 */
        unique_ptr<book> up{ make_unique<eBook>("title3", 30, 40000, 50) };
        up->print();
        shared_ptr<book> sp{ make_shared<eBook>("title4", 40, 45000, 60) };
        sp->print();

        /* ▶ [실습13] book 객체형 std::vector를 선언하고 첫번째에는 book형, 두번째에는 eBook형을 넣어준 후 각각 print함수 호출 */
        vector<book> v;
        v.push_back(book{ "b1", 1, 10000 });
        v.push_back(eBook{ "e2", 2, 20000, 50 });
        for (const auto& vi : v)
            vi.print();

        /* ▶ [실습13] std::vector로 포인터변수 테스트 */
        book b3{ "b3", 3, 30000 };
        eBook e4{ "e4", 4, 40000, 70 };
        vector<book*> vp;
        vp.push_back(&b3);
        vp.push_back(&e4);
        for (const auto& vpi : vp)
            vpi->print();

        /* ▶ [실습13] std::vector로 동적할당 테스트 (다 쓰면 delete) */
        vector<book*> vdyn;
        vdyn.push_back(new book{ "b5", 5, 5000 });
        vdyn.push_back(new eBook{ "e6", 6, 6000, 80 });
        for (const auto& vdi : vdyn)
            vdi->print();
        for (auto& vdi : vdyn)
            delete vdi;

        /* ▶ [실습13] std::vector로 스마트포인터 테스트 */
        vector<unique_ptr<book>> vu;
        vu.push_back(make_unique<book>("b7", 7, 7000));
        vu.push_back(make_unique<eBook>("e8", 8, 8000, 50));
        for (const auto& vui : vu)
            vui->print();
    }

    // ============================== 실습 14: 예외처리 ==============================
    {
        cout << "\n----- [lab14] exception -----\n";

        /* ▶ [실습14] try구문안에 객체를 입력받고, 출력하는 테스트 */
        try
        {
            book b;
            cin >> b;      // 잘못된 값이면 testID / testPrice에서 throw
            cout << b;

            eBook eb;
            cin >> eb;     // 잘못된 값이면 testRate에서 throw
            cout << eb;
        }
        /* ▶ [실습14] catch구문에서는 예외클래스를 잡고, cerr을 이용해 메시지를 콘솔창으로 출력 */
        catch (const bookException& e)
        {
            cerr << e.getMessage() << '\n';
        }
        cout << "End of program.\n";
    }

    return 0;
}
