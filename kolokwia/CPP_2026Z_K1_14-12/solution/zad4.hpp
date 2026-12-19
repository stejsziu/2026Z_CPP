#pragma once
#include <list>
#include <algorithm>
#include <vector>

// Zadanie 4: repackageBrushes

// --- Dane (z treści zadania) ---
struct Brush
{
    int handle_length;
    int num_bristles;
};
// --------------------------------

void repackageBrushes(const std::list< Brush >& pudelko, std::vector<Brush>& krotkie, std::vector<Brush>& dlugie ){

    std::for_each(++pudelko.rbegin(), pudelko.rend(), [&](const Brush& macacz_pedzli) {
        if (macacz_pedzli.handle_length < 10) {
            krotkie.push_back(macacz_pedzli);
            krotkie.back().num_bristles -= 3;
        }
        else {
            dlugie.push_back(macacz_pedzli);
            dlugie.back().num_bristles -= 3;
        }
    });
}
