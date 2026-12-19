#include "zad1.hpp"
#include "BookDB.hpp"
#include "catch.hpp"

#include <algorithm>
#include <numeric>
#include <type_traits>

TEST_CASE("Zadanie 1", "[zad1][6pkt]")
{
    auto pub = Publisher::startBusiness();
    CHECK(pub.getAccount() == 100);
    CHECK(pub.getEmployees() == 10);
    pub.fire();
    pub.paySalary();
    CHECK(pub.getEmployees() == 9);
    CHECK(pub.getAccount() == 91);
    pub.hire();
    pub.paySalary();
    CHECK(pub.getEmployees() == 10);
    CHECK(pub.getAccount() == 81);
    auto profits = std::array< int, std::tuple_size_v< std::decay_t< decltype(unique_books) > > >{};
    std::transform(unique_books.begin(),
                   unique_books.end(),
                   profits.begin(),
                   [&pub](const Book& b) { return pub.publishBook(b); });
    CHECK(profits == std::array{51, -24, 5, 124, -103, 37, -54, -88, 191, -19});
    CHECK(pub.getAccount() == std::reduce(profits.begin(), profits.end()) + 81);
}
