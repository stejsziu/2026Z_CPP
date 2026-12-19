#include "zad3.hpp"
#include "catch.hpp"

TEST_CASE("Zadanie 3", "[zad3][7pkt]")
{
    Bookshelf< int, 4 > b1;
    b1.shelf[0] = 42;

    Bookshelf< Book, 4 > b2;
    b2.shelf[1]                        = Book{"Haruki Murakami", "Kronika Ptaka Nakręcacza", 1995};
    b2.shelf[3]                        = Book{"Timothy Snyder", "The Road to Unfreedom", 2018};
    const std::string expected_summary = R"(
1) HK 1995

3) TT 2018
)";
    CHECK(b2.summary() == expected_summary);
}
