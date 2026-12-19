#include "Book.hpp"

#include <algorithm>
#include <vector>

// Tutaj funkcja partitionByYear

unsigned int partitionByYear(std::vector<Book>& wektor_ksiazek, unsigned int rok) {
    auto iterator_dzielacy = std::partition(wektor_ksiazek.begin(), wektor_ksiazek.end(), [&](const Book& bibliotekarz) {
        return bibliotekarz.year < rok;
    });

    return std::count_if(iterator_dzielacy, wektor_ksiazek.end(), [&](const Book& bibliotekarz) {
        return bibliotekarz.author[0] == 'A';
    });
}
