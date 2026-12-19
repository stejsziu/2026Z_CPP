#pragma once
#include <string>

// Zadanie 1: klasa Painting + operator &

class Painting
{
    public:
        Painting(const std::string& title, const std::string& author, int year) : title_{title}, author_{author}, year_{year}
        {
            ++num_paintings;
        }
        // ~Painting() { --num_paintings; }

        static unsigned int numPaintings() { return num_paintings; }
        std::string getAuthor() const { return author_; }

    private:
        std::string title_, author_;
        int year_ = 0;
        inline static unsigned int num_paintings = 0;
};

bool operator& (const Painting& malunek, std::string autorek) {
    if ( autorek == malunek.getAuthor() )
        return true;
    else
        return false;
}
