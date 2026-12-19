# Instrukcja
Zadania wykonuj uzupełniając pliki `.hpp` w folderze `include`.
Nie modyfikuj zawartości katalogu `src`.
Po rozwiązaniu wszystkich zadań (lub upłynięciu czasu pracy) oddaj kolokwium `git push`ując do zdalnego repozytorium.
Projekt definiuje zasady kompilacji dla 5 osobnych plików wykonywalnych odpowiadających poszczególnym zadaniom.


## Kompilacja w IDE
Kolokwium kompilujemy w IDE podobnie do zadań domowych z laboratorium.
Różnica polega na tym, że mamy teraz 5 plików wykonywalnych pomiędzy którymi musimy się przełączać przy pomocy odpowiedniej rozwijanej listy.
W razie wątpliwości poproś o pomoc osobę prowadzącą zajęcia.


## Kompilacja z konsoli
Aby kompilować kolokwium z konsoli należy najpierw stworzyć w katalogu projektu folder roboczy wspólny dla wszystkich zadań (w tym przykładzie `build`):

```bash
mkdir build
cd build
```

Drzewo projektu wygląda teraz następująco:

```
kolokwium
|
\-build <- folder roboczy, tutaj jesteśmy
|
\-include
|
\-src
|
\-CMakeLists.txt
```

Następnie konfigurujemy projekt (wystarczy zrobić to raz)

```
cmake ..
```

Gdy chcemy skompilować zadanie nr X, piszemy:

```bash
cmake --build . --target zadX
```

Możemy teraz uruchomić utworzony plik wykonywalny:

```bash
./zadX
```

Jeżeli kompilacja powiodła się i testy zostały zaakceptowane możemy przejśc do pracy nad kolejnym zadaniem.


## Punktacja i sprawdzanie (32 pkt)
Punkty za zadania podane są w treści (`README.md` i PDF).
Każdy test w `src/zadX.cpp` ma w tagach swoją wartość, np. `[zad1][2pkt]`.

Wszystkie zadania naraz można sprawdzić z katalogu kolokwium:

```bash
../check.sh .          # wszystkie zadania
../check.sh . 2        # tylko zadanie 2
../check.sh -v . 2     # ze szczegółami (błędy kompilacji, nieudane asercje)
```

Zadanie, które się nie kompiluje, daje 0 pkt. Przykładowe rozwiązania są w katalogu `solution`.
