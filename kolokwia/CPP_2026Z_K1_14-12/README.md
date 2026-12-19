# Kolokwium - Malarstwo
_Czas pracy: 90 minut, łącznie 32 pkt_

**Informacje techniczne znajdziesz w pliku `Instrukcja.md`.**

## Zadanie 1 (6 pkt)
Napisz klasę `Painting`, która:
- posiada prywatne pola: `title_` typu `std::string`, `author_` typu `std::string`, `year_` typu `int`, `num_paintings` typu `int` (statyczne pole o początkowej wartości 0),
- posiada publiczny konstruktor parametryczny `Painting(const std::string&, const std::string&, int)`, który inicjalizuje pola klasy oraz inkrementuje `num_paintings`,
- posiada publiczną statyczną metodę `int numPaintings()`, która zwraca wartość pola `num_paintings`.

Następnie przeciąż (najlepiej poza klasą `Painting`) operator `&` tak, aby można było nim określić, czy dany człowiek jest autorem obrazu. Przykładowo:

```c++
Painting p{"The Woman at the Piano", "Natan Altman", 1914};
bool b1 = p & "Natan Altman"; // prawda
bool b2 = p & "Jan Kowalski"; // fałsz
```

**Podpowiedź:** aby operator `&` miał dostęp do prywatnego pola `author_`, musisz odpowiednio go zaprzyjaźnić albo dopisać getter.

## Zadanie 2 (7 pkt)
Dana jest klasa

```c++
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
};
```

Napisz klasy `Impressionism` oraz `Surrealism`, które:
- dziedziczą (publicznie) po `StyleBase`,
- posiadają publiczne konstruktory przyjmujące 2 argumenty typu `int`, którymi inicjalizowane są pola klasy bazowej (przy pomocy zdefiniowanego w niej konstruktora),
- nadpisują metodę `computePopularity` tak, aby zwracała: `Impressionism` - sumę pól klasy bazowej, `Surrealism` - iloczyn pól klasy bazowej.

Napisz funkcję `int getPopDeallocSurreal(StyleBase*)`, która:
- przyjmuje jako jedyny argument wskaźnik `StyleBase*`,
- zapisuje do zmiennej lokalnej wartość zwróconą przez zawołanie metody `computePopularity`,
- jeżeli obiekt, na który wskazuje argument, jest typu `Surrealism`, dealokuje go (`delete`); w przeciwnym wypadku nie robi nic,
- zwraca zapisany wcześniej do zmiennej lokalnej wynik metody `computePopularity`.

**Podpowiedź:** przy nadpisywaniu pamiętaj, że `const` jest częścią sygnatury metody.

## Zadanie 3 (6 pkt)
Hashowanie jest to proces przypisania wartości (liczby) o konkretnej wielkości do danych, których wielkość jest dowolna. Przykładowo, gdy logujemy się do portalu internetowego przy pomocy loginu i hasła, nasze hasło (o dowolnej długości) jest hashowane do liczby całkowitej o konkretnej liczbie bitów (np. 256). Następnie hash naszego hasła porównywany jest do hasha przechowywanego na serwerze. Dzięki temu serwer nie przechowuje bezpośrednio naszego hasła, co mityguje konsekwencje ewentualnego wycieku danych.

W bibliotece standardowej funkcjonalność hashowania dostępna jest poprzez szablon klasy `std::hash`. Szablon ten posiada specjalizacje dla podstawowych typów takich jak `int`, `std::string`, `double` itd. Specjalizacje te posiadają przeciążenie operatora nawiasów, które pozwala na użycie obiektów tych specjalizacji jako funktorów, hashujących obiekty typu danej specjalizacji. Zwracane liczby całkowite są typu `size_t` (`unsigned long long` na systemach 64-bitowych). Poniższy przykład demonstruje zastosowanie szablonu `std::hash`.

```c++
std::hash<std::string> hasher_str;
std::string str{"Hello, World!"};
size_t str_hash = hasher_str(str);
std::println("{}", str_hash);

std::hash<double> hasher_double;
double d = 42.;
size_t double_hash = hasher_double(d);
std::println("{}", double_hash);
```

Przykładowy wynik:

```
18371290486108036847
3535062431529909971
```

Twoim zadaniem jest napisanie szablonu klasy `HashWrapper`, sparametryzowanego jednym typem. Zdefiniuj dla tego szablonu operator nawiasów `size_t operator()(const T&) const` (gdzie `T` jest typem, którym sparametryzowany jest `HashWrapper`), który zwraca wynik hashowania podanego argumentu przy użyciu `std::hash`. Przykładowo:

```c++
HashWrapper<double> hasher_double;
double d = 42.;
size_t double_hash = hasher_double(d); // woła pod maską std::hash<double>
```

Dodatkowo napisz specjalizację klasy `HashWrapper` dla typu `void`. Zdefiniuj dla niej operator nawiasów `std::size_t operator()() const`, który nie przyjmuje żadnych argumentów i zwraca wartość 0. Przykładowo:

```c++
HashWrapper<void> hasher_void;
size_t void_hash = hasher_void();
bool zero = void_hash == 0; // prawda
```

## Zadanie 4 (6 pkt)
Dana jest struktura opisująca pędzel

```c++
struct Brush
{
    int handle_length;
    int num_bristles;
};
```

Otrzymujesz pudełko (listę) pędzli, opisane w kolejności, w której były one do niego wkładane (a zatem będziesz wyjmować je w odwrotnej). Twoim zadaniem jest podzielenie ich na dwa zbiory (wektory): krótkie (`handle_length < 10`) i długie (`handle_length >= 10`). Przy przekładaniu pędzli wyrywasz z nich po 3 włosy (`num_bristles -= 3`). Dodatkowo zauważyłeś, że niestety wierzchni pędzel wypadł z pudełka.

Napisz funkcję `void repackageBrushes(const std::list<Brush>&, std::vector<Brush>&, std::vector<Brush>&)`, która:
- przyjmuje jako pierwszy argument stałą referencję do listy obiektów typu `Brush`,
- przyjmuje jako drugi i trzeci argument referencje do wektorów obiektów typu `Brush`,
- rozważa w kolejności od przedostatniego do pierwszego elementy listy:
  - jeżeli pole `handle_length` rozważanego pędzla jest mniejsze niż 10, dodaje jego kopię do tyłu pierwszego wektora,
  - w przeciwnym wypadku dodaje jego kopię do tyłu drugiego wektora,
  - w obu przypadkach dekrementuje pole `num_bristles` dodanego elementu o 3.

## Zadanie 5 (7 pkt)
Napisz funkcję `void sortSubstrs(std::string&, const std::string&)`, która:
- przyjmuje jako pierwszy argument referencję do obiektu typu `std::string`, zwanego dalej „stogiem”,
- przyjmuje jako drugi argument stałą referencję do obiektu typu `std::string`, zwanego dalej „igłą”,
- znajduje wszystkie wystąpienia igły w stogu i sortuje je w kolejności malejącej alfabetycznie.

Przykładowo:

```c++
std::string haystack =
        "Przedmiot C++ jest moim ulubionym przedmiotem.\n"
        "Inne przedmioty nie będą tak przydatne w mojej karierze.\n";
const std::string needle = "przedmiot";
sortSubstrs(haystack, needle);
std::println("{}", haystack);
```

powinno wydrukować

```
Przedmiot C++ jest moim ulubionym ztrpomiedem.
Inne ztrpomiedy nie będą tak przydatne w mojej karierze.
```

**Podpowiedź:** użyj algorytmów [`std::search`](https://en.cppreference.com/w/cpp/algorithm/search) oraz [`std::sort`](https://en.cppreference.com/w/cpp/algorithm/sort). Algorytmy musisz zawołać wielokrotnie (dla każdego wystąpienia igły) - zwróć uwagę, jaki iterator zwraca `std::search`.
