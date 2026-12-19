#include "Book.hpp"

#include <list>
#include <vector>
#include <algorithm>

// Tutaj funkcja processBooks

std::list<Book> processBooks(const std::vector<Book>& wektor_ksiazek) {
    std::list<Book> lista_ksiazek;

    for_each(wektor_ksiazek.rbegin(), wektor_ksiazek.rend(), [&](const Book& bibliotekarz) {
        if (bibliotekarz.year < 1980)
            lista_ksiazek.push_front(bibliotekarz);
        else
            lista_ksiazek.push_back(bibliotekarz);
    });

    std::list<Book>::iterator iterator_usuniecia = lista_ksiazek.begin();

    for(int i = 0; i < 4; i++)
        iterator_usuniecia++;

    if( iterator_usuniecia->title[0] == 'A')
        lista_ksiazek.erase(iterator_usuniecia);

    else
        lista_ksiazek.push_back(*iterator_usuniecia);


    return lista_ksiazek;
}
