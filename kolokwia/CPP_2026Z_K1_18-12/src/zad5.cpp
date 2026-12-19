#include "zad5.hpp"
#include "BookDB.hpp"
#include "catch.hpp"

#include <random>
#include <unordered_map>

bool cmpBooks(const Book& b1, const Book& b2)
{
    return b1.author == b2.author && b1.title == b2.title && b1.year == b2.year;
}

std::size_t hashBook(const Book& b)
{
    return std::hash< std::string >{}(b.author + b.title + std::to_string(b.year));
}

TEST_CASE("Zadanie 5", "[zad5][6pkt]")
{
    auto prng      = std::mt19937{std::random_device{}()};
    auto dist_year = std::uniform_int_distribution< unsigned >{1791, 1997};
    auto dist_reps = std::uniform_int_distribution< unsigned >{0, 12};
    auto books     = std::vector< Book >{};
    books.reserve(dist_reps.max() * unique_books.size());
    auto book_hist = std::unordered_map< Book, unsigned, decltype(&hashBook), decltype(&cmpBooks) >{
        unique_books.size(), &hashBook, &cmpBooks};
    for (unsigned run = 0; run != 1000; ++run)
    {
        books.clear();
        book_hist.clear();
        const unsigned year = dist_year(prng);
        unsigned       num_before{}, num_a{};
        for (const auto& b : unique_books)
        {
            const auto num = dist_reps(prng);
            if (b.year < year)
                num_before += num;
            else if (b.author.front() == 'A')
                num_a += num;
            std::fill_n(std::back_inserter(books), num, b);
            book_hist[b] = num;
        }
        std::shuffle(books.begin(), books.end(), prng);
        const auto original_size = books.size();

        const auto computed_a = partitionByYear(books, year);

        // Check that elements have not been modified
        REQUIRE(books.size() == original_size);
        for (const Book& b : books)
        {
            const auto book_iter = book_hist.find(b);
            REQUIRE(book_iter != book_hist.end());
            book_iter->second--;
        }
        for (const auto& [book, h] : book_hist)
            REQUIRE(h == 0);

        // Don't use is_partitioned to avoid giving away the answer - use a raw loop :/
        auto iter = books.begin();
        for (; iter != books.end() && iter->year < year; ++iter)
            ;
        const auto computed_before = static_cast< unsigned >(std::distance(books.begin(), iter));
        CHECK(computed_before == num_before);
        CHECK(computed_a == num_a);
    }
}
