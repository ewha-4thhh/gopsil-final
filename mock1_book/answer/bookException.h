/* ▶ 2-1 bookException.h를 새로 작성 (헤더가드, 필요한 include) */
#pragma once
#include <exception>
#include <string>

/* ▶ 2-1 본인 이름학번의 namespace 안에 */
namespace leedahae2449069
{
    /* ▶ 2-1 std::exception을 공개 상속하는 bookException 클래스 */
    class bookException : public std::exception
    {
    /* ▶ 2-1 std::string형 private 멤버변수 */
    private:
        std::string message;

    public:
        /* ▶ 2-1 생성자 (기본값 "book exception") */
        bookException(const std::string& m = "book exception")
            : message{ m } { }

        /* ▶ 2-1 const get 접근함수 */
        const std::string& getMessage() const { return message; }
    };
}
