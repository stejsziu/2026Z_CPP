#include "Book.hpp"

// Tutaj szablon Bookshelf i jego częściowa specjalizacja

template<typename T, unsigned int N>
class Bookshelf
{
    public:
        T shelf[N];
};

template<unsigned int N>
class Bookshelf<Book, N>
{
    public:
       Book shelf[N];

    std::string summary() const {
        std::string podsumowanie;
        for(int i = 0; i< N; i++){
            if( shelf[i].author != "")
                podsumowanie += std::to_string(i) + ") " + shelf[i].author[0] + shelf[i].title[0] + ' ' + std::to_string(shelf[i].year) + '\n';
            else
                podsumowanie += '\n';
        }

        return podsumowanie;
    }
};
