/* ▶ [실습14] 예외클래스.h: 예외클래스를 인라인으로 정의 (헤더가드, include) */
#pragma once
#include <exception>
#include <string>

/* ▶ [실습14] 본인이름학번의 네임스페이스 안에 클래스를 정의 */
namespace leedahae2449069
{
    /* ▶ [실습14] 예외클래스는 std::exception을 공개적으로 상속 */
    class bookException : public std::exception
    {
    /* ▶ [실습14] private 멤버변수 std::string형 */
    private:
        std::string message;

    public:
        /* ▶ [실습14] 생성자: std::string형 멤버변수를 초기화 (초기값도 넣어주기) */
        bookException(const std::string& m = "book exception")
            : message{ m } { }

        /* ▶ [실습14] const get 접근함수: std::string형 멤버변수를 리턴 */
        const std::string& getMessage() const { return message; }
    };
}
