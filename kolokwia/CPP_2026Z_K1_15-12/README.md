# Kolokwium - Geometria
_Czas pracy: 90 minut, łącznie 32 pkt_

**Informacje techniczne znajdziesz w pliku `Instrukcja.md`.**

## Zadanie 1 (5 pkt)
Napisz strukturę `Point2D`, która:
- posiada 2 publiczne pola `x` i `y` typu `double`,
- posiada publiczną, statyczną funkcję `fromPolar`, przyjmującą 2 argumenty typu `double` i zwracającą obiekt typu `Point2D`, o polach będących wynikiem konwersji ze współrzędnych biegunowych na kartezjańskie.

Dodatkowo przeciąż odpowiednio operatory `+` i `*` tak, aby można było dodawać do siebie punkty (zgodnie z algebrą wektorową) oraz mnożyć je skalarnie.

## Zadanie 2 (7 pkt)
Napisz klasę `Figura`, posiadającą publiczną, abstrakcyjną (czysto wirtualną) metodę o sygnaturze `double pole() const`. Następnie napisz 2 dziedziczące po niej klasy: `Kwadrat` i `Kolo`.

Niech `Kwadrat`:
- posiada jedno pole typu `double`, reprezentujące długość boku kwadratu,
- posiada konstruktor parametryczny, inicjalizujący długość boku podaną wartością,
- nadpisuje metodę `pole` klasy bazowej tak, aby zwracała pole kwadratu.

Niech `Kolo`:
- posiada jedno pole typu `double`, reprezentujące promień koła,
- posiada konstruktor parametryczny, inicjalizujący promień podaną wartością,
- nadpisuje metodę `pole` klasy bazowej tak, aby zwracała pole koła.

Na koniec napisz wolnostojącą funkcję `double poleKwadratu(Figura*)`, która:
- jeśli pod wskaźnikiem stanowiącym argument znajduje się `Kwadrat`, zwraca wynik zawołania metody `pole`,
- w przeciwnym wypadku rzuca wyjątkiem typu `std::logic_error` (string podawany jako argument konstruktora wyjątku dowolny).

## Zadanie 3 (7 pkt)
Napisz szablon klasy `VectorN`, sparametryzowany liczbą całkowitą `N`, który posiada publiczne pole `coefs`, będące (statycznie zaalokowaną) tablicą `double`'i o rozmiarze `N`. Klasa ta reprezentuje wektor N-wymiarowy.

Następnie napisz szablon funkcji `projectOntoCartPlane`, sparametryzowany liczbą całkowitą `M`, który:
- przyjmuje przez stałą referencję jako pierwszy argument obiekt typu `VectorN<M>`,
- przyjmuje jako drugi argument liczbę całkowitą `i`,
- zwraca wynik projekcji podanego wektora na podprzestrzeń będącą hiperpłaszczyzną prostopadłą do wersora e_i. Zwróć uwagę, że wektor ten ma wymiar o jeden mniejszy, zatem typ zwracanego wektora będzie inny od typu wektora podanego jako argument.

**Podpowiedź:** zauważ, że opisaną projekcję można osiągnąć po prostu „wycinając” `i`-ty element z tablicy współrzędnych. Możesz założyć, że `M > 1` oraz `i < M`.

## Zadanie 4 (6 pkt)
Dana jest następująca struktura, której pola reprezentują długości boków trójkąta:

```c++
struct Triangle {
    double a, b, c;
};
```

Napisz funkcję `filterTriangles`, która:
- przyjmuje przez stałą referencję jako jedyny argument listę (w znaczeniu `std::list`) obiektów typu `Triangle`,
- tworzy drugą, początkowo pustą listę obiektów typu `Triangle`,
- rozważa podaną listę w kolejności odwrotnej (tzn. od końca) i dodaje do tyłu drugiej listy te trójkąty, które zdefiniowane są w sposób poprawny geometrycznie,
- zwraca utworzoną listę.

**Podpowiedź:** jako kryterium poprawności geometrycznej przyjmij nierówność trójkąta.

## Zadanie 5 (7 pkt)
Dana jest następująca struktura, reprezentująca odcinek na płaszczyźnie (współrzędne wierzchołków):

```c++
struct Segment {
    double x1, x2, y1, y2;
};
```

Napisz funkcję o sygnaturze `void rotate(std::vector<Segment>&)`, która:
- przyjmuje przez referencję wektor odcinków,
- znajduje w wektorze pierwsze wystąpienie odcinka krótszego niż 1.0,
- przesuwa wszystkie obiekty występujące przed znalezionym odcinkiem na koniec wektora, w niezmienionej względnej kolejności, tak aby znaleziony odcinek był pierwszy.

Przykładowo, jeżeli do funkcji podany zostanie wektor odcinków oznaczonych ABCDEF, a pierwszym odcinkiem krótszym niż 1.0 będzie E, elementy po wykonaniu funkcji powinny być ułożone w kolejności EFABCD.

**Podpowiedzi:**
- do znajdywania odcinka możesz użyć algorytmu [`std::find_if`](https://en.cppreference.com/w/cpp/algorithm/find),
- do „obracania” wektora wykorzystaj algorytm [`std::rotate`](https://en.cppreference.com/w/cpp/algorithm/rotate).
