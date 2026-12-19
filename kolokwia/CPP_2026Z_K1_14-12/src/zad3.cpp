#include "zad3.hpp"
#include "catch.hpp"

#include <concepts>
#include <functional>
#include <string>

template < class H, class A >
concept ConstCallable = requires(const H& h, const A& a) {
    { h(a) } -> std::same_as< std::size_t >;
};
template < class H >
concept ConstCallableVoid = requires(const H& h) {
    { h() } -> std::same_as< std::size_t >;
};

TEST_CASE("HashWrapper dla double i int", "[zad3][2pkt]")
{
    HashWrapper< double > hd;
    CHECK(hd(42.) == std::hash< double >{}(42.));
    CHECK(hd(-1.5) == std::hash< double >{}(-1.5));
    HashWrapper< int > hi;
    CHECK(hi(7) == std::hash< int >{}(7));
}

TEST_CASE("HashWrapper dla std::string", "[zad3][1pkt]")
{
    HashWrapper< std::string > h;
    const std::string          s{"Hello, World!"};
    CHECK(h(s) == std::hash< std::string >{}(s));
}

TEST_CASE("Sygnatura operatora nawiasow", "[zad3][1pkt]")
{
    // wymagane: std::size_t operator()(const T&) const
    CHECK(ConstCallable< HashWrapper< double >, double >);
    CHECK(ConstCallable< HashWrapper< std::string >, std::string >);
}

TEST_CASE("Specjalizacja dla void", "[zad3][2pkt]")
{
    const HashWrapper< void > h;
    CHECK(h() == 0u);
    CHECK(ConstCallableVoid< HashWrapper< void > >); // std::size_t operator()() const
}
