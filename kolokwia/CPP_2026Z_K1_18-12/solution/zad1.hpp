#include "Book.hpp"

// Tutaj klasa Publisher

class Publisher
{
    public:
        Publisher(unsigned int employees, int account) : employees_{employees}, account_{account} {}

        unsigned int getEmployees() const { return employees_; }
        int getAccount() const { return account_; }

        void hire() { employees_++; }
        void fire() { employees_--; }

        void paySalary() { account_ -= employees_; }

        int publishBook(const Book& ksiazka){
            int stan_konta_poczatkowy = account_;
            account_ -= ksiazka.year / 10;
            account_ += employees_ * ksiazka.title.size();
            paySalary();

            return account_ - stan_konta_poczatkowy;
        }

        inline static Publisher startBusiness() {
            Publisher nowe_wydawnictwo{10, 100};
            return nowe_wydawnictwo;
        }

    private:
        unsigned int employees_;
        int account_;
};
