#ifndef KOLOKWIUM_BOOKDB_HPP
#define KOLOKWIUM_BOOKDB_HPP

#include "Book.hpp"

#include <array>

inline const auto unique_books =
    std::array{Book{"Cao Xueqin", "Dream of the Red Chamber", 1791},
               Book{"Charles Dickens", "A Christmas Carol", 1843},
               Book{"Charles Dickens", "A Tale of Two Cities", 1859},
               Book{"Lewis Carroll", "Alice's Adventures in Wonderland", 1865},
               Book{"J. R. R. Tolkien", "The Hobbit", 1937},
               Book{"Agatha Christie", "And Then There Were None", 1939},
               Book{"Antoine de Saint-Exupery", "Le Petit Prince", 1943},
               Book{"Paulo Coelho", "O Alquimista", 1988},
               Book{"J. K. Rowling", "Harry Potter and the Philosopher's Stone", 1997},
               Book{"Arthur Golden", "Memoirs of a Geisha", 1997}};

#endif // KOLOKWIUM_BOOKDB_HPP
