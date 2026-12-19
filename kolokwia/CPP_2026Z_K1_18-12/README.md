# Kolokwium - Literatura :book:

_Czas pracy: 90 minut, łącznie 32 pkt_

Dla wszystkich zadań dana jest poniższa struktura `Book`: 

```c++
struct Book {
  std::string author, title;
  unsigned year;
};
```

Jest ona załączona lub zdefiniowana w odpowiednich nagłówkach, nie przepisuj samodzielnie powyższego kodu do rozwiązania.

## Zadanie 1 (6 pkt)
Napisz klasę `Publisher`, reprezentującą wydawnictwo. Klasa ta powinna posiadać następujące elementy:

- prywatne pole `employees_` typu `unsigned`, reprezentujące liczbę pracowników
- prywatne pole `account_` typu `int`, reprezentujące stan konta
- gettery `getEmployees` i `getAccount` dla powyższych 2 pól. Pamiętaj, że z definicji gettery nie zmieniają stanu obiektu - oznacz je odpowiednio.
- metody `void hire()` i `void fire()` odpowiednio inkrementujące i dekrementujące liczbę pracowników o 1
- metoda `void paySalary()`, odejmującą od stanu konta liczbę pracowników
- metoda `int publishBook(const Book&)`, która:
  - zmniejsza stan konta o wartość równą rokowi wydania podzielonemu przez 10 (w arytmetyce całkowitej, bez żadnych dodatkowych konwersji), następnie
  - zwiększa stan konta o iloczyn liczby pracowników i długość tytułu (w znaczeniu liczby znaków), następnie
  - woła metodę `paySalary`
  - zwraca zysk/stratę, tj. różnicę końcowego i początkowego stanu konta
- publiczna, statyczna funkcja `Publisher startBusiness()`, tworzącą nowe wydawnictwo z 10 pracownikami i 100 jednostkami pieniędzy na koncie

**Podpowiedź:** do określenia długości `std::string`a możesz użyć metody `size`.

## Zadanie 2 (7 pkt)
*Na potrzeby tego zadania klasa `Book` została zdefiniowana w pliku, w którym będziesz pisał(a) rozwiązanie. Możesz modyfikować ją bez wpływu na pozostałe zadania.*

Napisz klasy `Novel` i `Poems`, dziedziczące po klasie `Book`. Wypełnij i zmodyfikuj wspomniane klasy tak, aby:

- klasa `Book` posiadała abstrakcyjną metodę `unsigned timeToRead() const` (interfejs)
- klasa `Novel` posiadała dodatkowo prywatne pole `pages_` typu `unsigned`
- klasa `Poems` posiadała dodatkowo prywatne pole `poems_` typu `unsigned`
- obie klasy pochodne posiadały czteroargumentowe konstruktory parametryczne, inicjalizujące (w kolejności definicji) pola klasy bazowej oraz swoje pole (`pages_`/`poems_`). Wymaga to także dopisania odpowiedniego konstruktora parametrycznego dla klasy `Book` (*aggregate initialization*, czyli możliwość inicjalizacji pól struktury w kolejności ich definicji bez jawnego definiowania konstruktora, jest tutaj niewystarczające).
- klasy pochodne nadpisywały metodę `timeToRead` tak, aby zwracały wartość `C * (2026 - year) / 10`, gdzie
  - dla `Novel` `C = pages_ / 5`
  - dla `Poems` `C = poems_`

Następnie napisz funkcję `unsigned estimateTime(const Book&, unsigned&)`, która:

- przyjmuje przez referencję 2 argumenty: książkę i liczbę
- zawsze zwraca wynik zawołania funkcji `timeToRead`
- jeżeli pod podaną referencją znajduje się obiekt typu `Novel` inkrementuje liczbę o 1, w przeciwnym wypadku pozostawia liczbę bez zmian 

## Zadanie 3 (7 pkt)
Napisz szablon klasy `Bookshelf`, mający reprezentować regał:

- szablon powinien posiadać 2 parametry:
  - typ trzymanych na nim obiektów `T`
  - maksymalną liczbę obiektów, które mogą się na nim zmieścić `N`
- szablon powinien posiadać jedno pole o zawie `shelf` - publiczną, statycznie alokowaną tablicę obiektów typu `T` o rozmiarze `N`

Dodatkowo napisz częściową specjalizację tego szablonu dla klasy `Book` (`N` pozostaje wolnym parametrem):

- specjalizacja posiada analogiczne pole, jak ogólna definicja szablonu (`N`-elementowa tablica książek)
- dodatkowo specjalizacja posiada metodę `std::string summary() const`, która:
  - zwraca podsumowanie zawartości półki, będące jednym stringiem
  - zwracany string składa się z `N` linijek, z których każda ma format `I) AB Y` gdzie:
    - `I` to indeks książki na półce (w tablicy), liczony od 0
    - `A` to pierwsza litera imienia autora
    - `B` to pierwsza litera tytułu książki
    - `Y` to rok wydania książki
  - jeżeli dana pozycja na półce jest pusta (sprawdź to patrząc, czy imię autora jest pustym stringiem), odpowiadająca jej linijka także powinna być pusta
  - po ostatniej linijce także następuje znak końca linii

Przykład:

```c++
Bookshelf<int, 4> b1;
b1.shelf[0] = 42;

Bookshelf<Book, 4> b2;
b2.shelf[1] = Book{"Haruki Murakami", "Kronika Ptaka Nakręcacza", 1995};
b2.shelf[3] = Book{"Timothy Snyder", "The Road to Unfreedom", 2018};
std::cout << b2.summary();
```
Wydrukuje (zwróć uwagę na spacje):
```

1) HK 1995

3) TT 2018
```

**Podpowiedzi:**

- Klasa `std::string` wyposażona jest w operator `+` (i `+=`), pozwalający na sklejanie stringów. Np.: `std::string{"ABC"} + "123" == "ABC123"`.
- Możesz łatwo zamienić liczbę na tekst używając funkcji `std::to_string`. Np.: `std::to_string(42) == "42"`

## Zadanie 4 (6 pkt)
Napisz funkcję `std::list<Book> processBooks(const std::vector<Book>&)`, która:

- przyjmuje przez stałą referencję wektor książek, a zwraca listę książek
- rozważa podane książki w kolejności odwrotnej (od tyłu):
  - jeżeli książka została wydana przed 1980 r., dopisuje ją z przodu zwracanej listy
  - w przeciwnym wypadku dopisuje ją do tyłu listy
- na samym końcu patrzy na piąty element listy (piąty w znaczeniu codziennym, nie indeksowanym od zera - piątą dodatnią liczbą naturalną jest 5)
  - jeżeli tytuł tej książki zaczyna się na literę A, jest ona usuwana z listy
  - w przeciwnym wypadku książka nie jest usuwana, a jej kopia dopisywana jest z tyłu listy
  - możesz założyć, że wektor zawiera co najmniej 5 książek

**Podpowiedź:** Do usuwania elementu z listy użyj metody [`erase`](https://en.cppreference.com/w/cpp/container/list.html).
Pierwszą literę `std::string`a możesz uzyskać operatorem `[]`, albo metodą `front`.

## Zadanie 5 (6 pkt)
Napisz funkcję `unsigned partitionByYear(std::vector<Book>&, unsigned)`, która:
- przyjmuje jako pierwszy argument referencję do wektora książek, a jako drugi liczbę reprezentującą rok
- przestawia książki tak, aby na początku wektora znalazły się wszystkie opublikowane **ściśle przed** podanym rokiem
- zwraca liczbę książek opublikowanych **w lub po** podanym roku, których imię autora zaczyna się na literę A. Możesz założyć, że wszystkie imiona zaczynają się od wielkich liter.

**Podpowiedź:** Użyj algorytmów [`std::partition`](https://en.cppreference.com/w/cpp/algorithm/partition) i [`std::count_if`](https://en.cppreference.com/w/cpp/algorithm/count_if)
