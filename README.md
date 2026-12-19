# CPP 2026Z – Programowanie obiektowe w C++

```
laby/       CPP_2026Z_labN/          kod z laboratorium (+ zaliczenie/ jeśli było)
kolokwia/   CPP_2026Z_K1_*/          kolokwia: treść (README + PDF), testy, rozwiązania
            check.sh, make_pdf.py    sprawdzarka (32 pkt) i generator PDF
projekty/   CPP_2026Z_P1, P2         projekty
```

## Laby
Pojedyncze pliki: `g++ -std=c++23 -Wall -Wextra labN.cpp -o labN && ./labN`.
Zaliczenia (`laby/*/zaliczenie/`) to projekty CMake z testami:
`cmake -S . -B build && cmake --build build`.

| Lab | Zaliczenie |
|-----|------------|
| 1 | Wektor2D |
| 2 | ResourceManager (RAII) |
| 3 | transportujFlota (polimorfizm) |
| 5 | foo – lista `Human` |
| 6 | foo – algorytmy (bez pętli for) |

## Kolokwia
Wszystkie w formacie kolokwiów od prowadzącego: treść w `README.md` i PDF,
rozwiązania wpisuje się w `include/zadX.hpp`, testy (Catch2) są w `src/`,
przykładowe rozwiązania w `solution/`, instrukcja kompilacji w `Instrukcja.md`.

| Kolokwium | Temat | Punkty (zad. 1–5) |
|-----------|-------|-------------------|
| `CPP_2026Z_K1_treningowe` | Makarony (treningowe, od prowadzącego) | 5 / 8 / 5 / 7 / 7 |
| `CPP_2026Z_K1_14-12` | Malarstwo | 6 / 7 / 6 / 6 / 7 |
| `CPP_2026Z_K1_15-12` | Geometria | 5 / 7 / 7 / 6 / 7 |
| `CPP_2026Z_K1_18-12` | Literatura (od prowadzącego) | 6 / 7 / 7 / 6 / 6 |
| `CPP_2026Z_K1_AI` | Kawiarnia (wygenerowane przez AI) | 6 / 7 / 7 / 6 / 6 |

Z katalogu kolokwium: `../check.sh .` sprawdza zadania i liczy punkty (z 32).
Po zmianie treści w `README.md`: `python3 make_pdf.py CPP_2026Z_K1_xxx` odświeża PDF.

Wymagania: g++ ≥ 14, cmake ≥ 3.28.
