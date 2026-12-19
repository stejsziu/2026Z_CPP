#pragma once
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

// Zadanie 4: collectBig

// --- Dane (z treści zadania) ---
struct Receipt
{
    std::string customer;
    double amount;
};
// --------------------------------

double collectBig(const std::vector<Receipt>& receipts, std::list<Receipt>& big, double threshold)
{
    double suma = 0.;
    for (auto it = receipts.rbegin(); it != receipts.rend(); ++it) {
        if (it->amount < 0)
            throw std::invalid_argument{"ujemna kwota"};
        if (it->amount >= threshold) {
            big.push_back(*it);
            big.back().amount *= 0.9;
        }
        suma += it->amount;
    }
    return suma;
}
