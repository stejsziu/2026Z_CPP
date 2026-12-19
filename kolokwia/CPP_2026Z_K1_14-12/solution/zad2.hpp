#pragma once

// Zadanie 2: Impressionism, Surrealism, getPopDeallocSurreal

// --- Dane (z treści zadania) ---
class StyleBase
{
public:
    StyleBase(int year_founded, int members_active)
        : year_founded_{year_founded}, members_active_{members_active}
    {}
    virtual ~StyleBase() = default; // (w treści ukryte w "Dalej nieważne"; bez tego delete przez StyleBase* to UB)
    virtual int computePopularity() const = 0;

protected:
    int year_founded_, members_active_;
};
// --------------------------------

class Impressionism : public StyleBase
{
    public:
        Impressionism(int year_founded, int members_active) : StyleBase{year_founded, members_active} {}

    int computePopularity() const override {
        return year_founded_ + members_active_;
    }

    private:
};

class Surrealism : public StyleBase
{
    public:
        Surrealism(int year_founded, int members_active) : StyleBase{year_founded, members_active} {}

        int computePopularity() const override {
            return year_founded_ * members_active_;
        }

    private:
};

int getPopDeallocSurreal(StyleBase* baza) {
    int wykomputowano = baza->computePopularity();

    if( dynamic_cast<Surrealism*>(baza) )
        delete baza;

    return wykomputowano;
}
