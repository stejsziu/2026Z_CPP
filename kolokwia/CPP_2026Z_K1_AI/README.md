# Kolokwium - Kawiarnia
_Czas pracy: 90 minut, łącznie 32 pkt_

**Informacje techniczne znajdziesz w pliku `Instrukcja.md`.**

## Zadanie 1 (6 pkt)
Napisz klasę `Coffee`, która:
- posiada prywatne pola: `name_` typu `std::string`, `shots_` typu `int` (liczba porcji espresso), `price_` typu `double` oraz `num_coffees` typu `int` (statyczne pole o początkowej wartości 0),
- posiada publiczny konstruktor parametryczny `Coffee(const std::string&, int, double)` (kolejno: nazwa, liczba porcji, cena), który inicjalizuje pola klasy przy pomocy listy inicjalizacyjnej oraz inkrementuje `num_coffees`,
- posiada publiczną statyczną metodę `int numCoffees()`, zwracającą wartość pola `num_coffees`,
- posiada publiczne metody `getName()`, `getShots()` oraz `getPrice()`, zwracające wartości odpowiednich pól i możliwe do zawołania na stałym obiekcie.

Następnie przeciąż (poza klasą `Coffee`) operator `+` tak, aby można było „dolać” do kawy dodatkowe porcje espresso. Wynikiem `kawa + n` jest nowy obiekt `Coffee` o tej samej nazwie, liczbie porcji większej o `n` i cenie większej o 2.5 za każdą dodatkową porcję. Oryginalny obiekt nie może się zmienić. Przykładowo:

```c++
Coffee c{"Latte", 1, 12.0};
Coffee d = c + 2;   // "Latte", 3 porcje, cena 17.0
// c nadal: "Latte", 1 porcja, cena 12.0
int n = Coffee::numCoffees(); // 2
```

**Podpowiedź:** pamiętaj, gdzie definiuje się wartość pola statycznego.

## Zadanie 2 (7 pkt)
Napisz klasę `Drink`, posiadającą publiczną, czysto wirtualną (abstrakcyjną) metodę o sygnaturze `double caffeine() const`. Następnie napisz 2 dziedziczące (publicznie) po niej klasy: `Espresso` i `Tea`.

Niech `Espresso`:
- posiada prywatne pole `shots_` typu `int`,
- posiada publiczny konstruktor `Espresso(int)`, inicjalizujący to pole,
- nadpisuje metodę `caffeine` tak, aby zwracała `63.0 * shots_`.

Niech `Tea`:
- posiada prywatne pole `minutes_` typu `double` (czas parzenia),
- posiada publiczny konstruktor `Tea(double)`, inicjalizujący to pole,
- nadpisuje metodę `caffeine` tak, aby zwracała `8.0 * minutes_`.

Napisz wolnostojącą funkcję `double drinkEspresso(Drink*)`, która:
- jeżeli obiekt, na który wskazuje argument, jest typu `Espresso`: zapisuje do zmiennej lokalnej wynik metody `caffeine`, dealokuje obiekt (`delete`) i zwraca zapisany wynik,
- w przeciwnym wypadku rzuca wyjątkiem typu `std::logic_error` (string podawany do konstruktora wyjątku dowolny) i nie dealokuje obiektu.

Na koniec dokonaj modyfikacji klasy `Drink` potrzebnej do poprawnego usuwania obiektów klas pochodnych przez wskaźnik na `Drink`.

```c++
Drink* e = new Espresso{2};
Drink* t = new Tea{3.0};
double mg = drinkEspresso(e);      // 126, e zwolniony
drinkEspresso(t);                  // rzuca std::logic_error, t nadal istnieje
delete t;
```

## Zadanie 3 (7 pkt)
Napisz szablon struktury `Tray`, sparametryzowany typem `T` oraz liczbą `N` typu `std::size_t`, reprezentujący tacę z `N` przedmiotami, który:
- posiada publiczne pole `items`, będące (statycznie zaalokowaną) tablicą `N` elementów typu `T`,
- posiada publiczną metodę `T total() const`, zwracającą sumę wszystkich elementów tablicy (zacznij sumowanie od `T{}`).

Następnie napisz szablon funkcji `addToTray`, który:
- przyjmuje przez stałą referencję jako pierwszy argument obiekt typu `Tray<T, N>`,
- przyjmuje przez stałą referencję jako drugi argument obiekt typu `T`,
- zwraca nową tacę typu `Tray<T, N + 1>`, zawierającą najpierw wszystkie elementy podanej tacy, a na końcu podany element.

```c++
Tray<int, 3> t{1, 2, 3};
int s = t.total();             // 6
auto u = addToTray(t, 10);     // typ: Tray<int, 4>, elementy: 1 2 3 10
Tray<std::string, 2> w{"ab", "cd"};
std::string z = w.total();     // "abcd"
```

**Podpowiedź:** parametry `T` i `N` zostaną wydedukowane z typu argumentu.

## Zadanie 4 (6 pkt)
Dana jest struktura opisująca paragon

```c++
struct Receipt
{
    std::string customer;
    double amount;
};
```

Paragony leżą w stosie w kolejności, w jakiej były wydawane (a zatem będziesz je zdejmować w odwrotnej). Duże zakupy dostają 10% rabatu.

Napisz funkcję `double collectBig(const std::vector<Receipt>&, std::list<Receipt>&, double)`, która:
- przyjmuje jako pierwszy argument stałą referencję do wektora paragonów,
- przyjmuje jako drugi argument referencję do listy paragonów, a jako trzeci - próg kwoty,
- rozważa paragony w kolejności od ostatniego do pierwszego:
  - jeżeli pole `amount` rozważanego paragonu jest ujemne, natychmiast rzuca wyjątkiem typu `std::invalid_argument`,
  - jeżeli pole `amount` jest większe lub równe progowi, dodaje kopię paragonu na koniec listy, a następnie zmniejsza pole `amount` dodanej kopii o 10%,
- zwraca sumę pól `amount` wszystkich rozważonych paragonów (oryginalnych, bez rabatu).

```c++
std::vector<Receipt> v{{"Ala", 100}, {"Ola", 20}, {"Ela", 50}};
std::list<Receipt> big;
double sum = collectBig(v, big, 50);   // 170
// big: {"Ela", 45}, {"Ala", 90}
```

## Zadanie 5 (6 pkt)
Napisz funkcję `int prepareMenu(std::vector<int>&, int)`, która:
- przyjmuje przez referencję wektor cen (w groszach) oraz limit,
- znajduje pierwszą cenę większą niż limit,
- sortuje malejąco wszystkie ceny leżące przed znalezioną (znaleziona i dalsze pozostają nieruszone); jeżeli żadna cena nie przekracza limitu, sortuje malejąco cały wektor,
- zwraca liczbę cen większych niż limit w całym wektorze.

```c++
std::vector<int> p{300, 500, 1200, 100, 2000, 700};
int n = prepareMenu(p, 1000);   // 2
// p: 500 300 1200 100 2000 700
```

**Podpowiedź:** `std::find_if`, `std::sort`, `std::count_if` oraz lambda przechwytująca limit.
