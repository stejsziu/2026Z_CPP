#include "zad4.hpp"
#include "BookDB.hpp"
#include "catch.hpp"

#include <algorithm>
#include <type_traits>

auto makeExpected(std::vector< Book > books) -> std::vector< Book >
{
    const auto pp = std::stable_partition(
        books.begin(), books.end(), [](const Book& b) { return b.year < 1980; });
    std::reverse(pp, books.end());
    if (books[4].title.front() == 'A')
        books.erase(books.begin() + 4);
    else
        books.push_back(books[4]);
    return books;
}

TEST_CASE("Zadanie 4", "[zad4][6pkt]")
{
    constexpr auto cmp = [](const Book& b1, const Book& b2) {
        return b1.author == b2.author && b1.title == b2.title && b1.year == b2.year;
    };
    auto books = std::vector< Book >{unique_books.begin(), unique_books.end()};

    static_assert(std::is_invocable_r_v< std::list< Book >,
                                         decltype(processBooks),
                                         const std::vector< Book >& >,
                  "Type error, maybe your forgot a `const`?");

    SECTION("false_case")
    {
        const auto expected = makeExpected(books);
        const auto result   = processBooks(books);
        CHECK(result.size() == expected.size());
        CHECK(std::equal(result.begin(), result.end(), expected.cbegin(), cmp));
    }

    SECTION("true_case")
    {
        std::swap(books[3], books[4]);
        const auto expected = makeExpected(books);
        const auto result   = processBooks(books);
        CHECK(result.size() == expected.size());
        CHECK(std::equal(result.begin(), result.end(), expected.cbegin(), cmp));
    }
}
