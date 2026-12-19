class StyleBase
{
public:
    StyleBase(int year_founded, int members_active)
        : year_founded_{year_founded}, members_active_{members_active}
    {}
    virtual int computePopularity() const = 0;

protected:
    int year_founded_, members_active_;

    // Dalej nieważne
public:
    virtual ~StyleBase() = default;
};

// Tutaj klasy Impressionism i Surrealism oraz funkcja getPopDeallocSurreal
