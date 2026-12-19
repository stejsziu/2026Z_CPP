#include <string>

// Możesz modyfikować
struct Book
{
    public:
        Book(std::string author, std::string title, unsigned int year) : author_{author}, title_{title}, year_{year} {}

        std::string author_, title_;
        unsigned int year_;

        virtual unsigned int timeToRead() const = 0;

    private:
};

// Tutaj klasy Novel i Poems

class Novel : public Book
{
    public:
        Novel(std::string author, std::string title, unsigned int year, unsigned int pages) : Book{author, title, year}, pages_{pages} {}

        unsigned int timeToRead() const override { return pages_ / 5 * (2026 - year_) / 10;  }


    private:
        unsigned int pages_;
};

class Poems : public Book
{
    public:
        Poems(std::string author, std::string title, unsigned int year, unsigned int poems) : Book{author, title, year}, poems_{poems} {}

        unsigned int timeToRead() const override { return poems_ * (2026 - year_) / 10;  }


    private:
        unsigned int poems_;
};


 unsigned estimateTime(const Book& ksiazka, unsigned int& liczba) {
     if ( dynamic_cast<const Novel*>(&ksiazka) )
         ++liczba;

     return ksiazka.timeToRead();
 }
