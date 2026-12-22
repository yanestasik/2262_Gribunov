# Языки программирования
## Лабораторная работа 14


### Задание 1 **(2)**

*Напишите шаблонные функции для нахождения модуля числа*
```T abs(T x)```, *минимума из двух чисел* ```T min(T x,T y)```, *знака числа*
```int sign(T x)```. 

*Напишите программу для проверки работы каждой из
функций со значениями типов* **int**, **double**, **string**, **complex**.
*Ответьте на вопросы по написанным программам.*
* *Сколько функций abs будет в исполняемом коде? Обоснуйте ответ.*
* *Какие из вызовов приводят к ошибкам компиляции? Почему?*
* *Какие требования к типам предъявляет каждая из написанных вами функций?*

**Решение**

- `abs` сравнивает `x` с `T{}` и при необходимости меняет знак. Для чисел `T{}` даёт ноль. Нужны сравнение `<` и унарный минус, результат которого можно вернуть как `T`.
- `min` требует только сравнения `<` для двух значений одного типа. Для строк это сравнение по алфавиту.
- `sign` проверяет, с какой стороны от `T{}` находится значение. Нужны создание `T{}` и сравнение `<`. Для строки `T{}` даёт пустую строку, поэтому непустая строка даёт 1, но это результат сравнения строк.

Закомментированные вызовы дают ошибки. Для строки нет унарного минуса. У комплексных чисел нет оператора `<`, поэтому ни один из этих трёх шаблонов для них не подходит. Библиотечная `std::abs` для комплексного числа работает отдельно и для `3 + 4i` возвращает 5.

У своего шаблона здесь две специализации, `abs<int>` и `abs<double>`. В отладочной сборке они могут лежать отдельно, а при оптимизации компилятор может подставить код прямо в место вызова. Библиотечная `std::abs` в эти две специализации не входит.

Файл [01.cpp](01/01.cpp).

```cpp
#include <iostream>
#include <string>
#include <complex>

template <typename T>
T abs(T x) {
    return x < T{} ? -x : x;
}

template <typename T>
T min(T x, T y) {
    return y < x ? y : x;
}

template <typename T>
int sign(T x) {
    return (T{} < x) - (x < T{});
}

int main() {
    std::cout << ::abs<>(-5) << ' ' << ::min<>(2, 5) << ' '
              << ::sign(-5) << '\n';
    std::cout << ::abs<>(-2.5) << ' ' << ::min<>(1.5, 2.5) << ' '
              << ::sign(2.5) << '\n';

    std::string a = "cat", b = "dog";
    std::cout << ::min<>(a, b) << ' ' << ::sign(a) << '\n';
    // ::abs<>(a);

    std::complex<double> z(3, 4);
    // ::abs<>(z);
    // ::min<>(z, z);
    // ::sign(z);
    std::cout << std::abs(z) << '\n';
}
```

Пример вывода.

```text
5 2 -1
2.5 1.5 1
cat 1
5
```

### Задание 2 **(2)**

*Напишите шаблонную функцию*
```std:vector<T> filter(const std::vector<T> &V, P pred)``` 
*для создания нового вектора из значений, для которых выполняется некоторое условие. 
Условие задается* **callable** *объектом* **pred**.

*Проверьте работу функции на нескольких примерах с различными типами и предикатами.*

**Решение**

Иду по элементам и вызываю `pred(x)`. Если условие выполняется, добавляю элемент в новый вектор. Исходный вектор остаётся прежним. В примерах проверяю чётность, положительные числа и длину слова.

Файл [02.cpp](02/02.cpp).

```cpp
#include <iostream>
#include <string>
#include <vector>

template <typename T, typename P>
std::vector<T> filter(const std::vector<T> &v, P pred) {
    std::vector<T> a;
    for (const T &x : v) {
        if (pred(x))
            a.push_back(x);
    }
    return a;
}

bool positive(double x) {
    return x > 0;
}

int main() {
    std::vector<int> a = {1, 2, 3, 4, 5};
    std::vector<double> b = {-2.5, 1.5, 0, 3.5};
    std::vector<std::string> c = {"cat", "hello", "dog", "world"};

    for (int x : filter(a, [](int x) { return x % 2 == 0; }))
        std::cout << x << ' ';
    std::cout << '\n';

    for (double x : filter(b, positive))
        std::cout << x << ' ';
    std::cout << '\n';

    for (const auto &x : filter(c, [](const std::string &x) {
             return x.size() > 3;
         }))
        std::cout << x << ' ';
    std::cout << '\n';
}
```

Пример вывода.

```text
2 4
1.5 3.5
hello world
```

### Задание 3 **(2)**

*В чем ошибка следующей программы? Можно ли ее исправить?*
```
#include <iostream>
#include <tuple>
int main () {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    for (int i = 0; i < 4; i++) {
        std::cout << std::get<i>(t);
    }
    return 0;
}
```

**Решение**

`std::get<i>` требует индекс, известный при компиляции. Счётчик цикла меняется во время работы программы. У кортежа элементы могут иметь разные типы, поэтому компилятор должен заранее знать, какой элемент возвращать. Здесь достаточно записать четыре вызова с индексами от 0 до 3.

Файл [03.cpp](03/03.cpp).

```cpp
#include <iostream>
#include <tuple>

int main() {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    std::cout << std::get<0>(t) << ' ' << std::get<1>(t) << ' '
              << std::get<2>(t) << ' ' << std::get<3>(t) << '\n';
}
```

Пример вывода.

```text
1 2 3.5 4.5
```

### Задание 4 **(2)**

*В примере приведены четыре различных объявления вектора.*
*Три из них допустимы в С++, начиная со стандарта 2017 года. Два из
них допустимы, начиная со стандарта 2011 года. Объясните, чем
отличаются допустимые объявления от недопустимых.*
```
std::vector <int> v(100);
std::vector v(100);
std::vector <int> v(100, 0);
std::vector v(100, 0);
```

**Решение**

- `std::vector<int> v(100)` и `std::vector<int> v(100, 0)` работают и в C++11, и в C++17. Тип указан явно. В первом случае 100 элементов типа `int` инициализируются нулями, во втором ноль указан как значение для заполнения.
- `std::vector v(100, 0)` работает с C++17. Компилятор выводит тип `int` из второго аргумента, а первый задаёт размер.
- `std::vector v(100)` не работает и в C++17. Число 100 задаёт размер, из него нельзя вывести тип элемента.

Файл [04.cpp](04/04.cpp).

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> a(100);
    // std::vector b(100);
    std::vector<int> c(100, 0);
    std::vector d(100, 0);
    std::cout << a.size() << ' ' << c.size() << ' ' << d.size() << '\n';
}
```

Пример вывода.

```text
100 100 100
```

### Задание 5 **(3)**

*Напишите программу с использованием кортежей С++.*

*В файле input.txt в первой строке записано число* **n**, *и далее в* **2n**
*строках информационные записи о* **n** автомобилях. Каждая запись
состоит из двух строк: в первой строке записана марка автомобиля, во
второй строке через пробел три целых числа: год выпуска, пробег,
цена.*

*Требуется вывести в файл output.txt ту же информацию в таком же
формате, но все записи должны быть отсортированы по возрастанию
цены.*

*В ходе решения необходимо создать вектор из кортежей, упорядочить
его в нужном порядке и вывести ответ в файл. Для ввода и вывода
можно использовать потоки.*

*Ниже приведен пример использования потоков для ввода и вывода в файлы.*
```
#include <fstream>
#include <string>
int main () {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");
    std::string s;
    getline(in, s);
    out << s;  
    return 0;
}
```

**Решение**

Марку читаю целой строкой, чтобы в ней могли быть пробелы. Запись храню в кортеже из марки, года, пробега и цены. У цены индекс 3. Сортирую по ней, а при равной цене записи остаются в исходном порядке. В выходной файл сначала записываю количество машин, затем сами записи.

Файл [05.cpp](05/05.cpp).

```cpp
#include <algorithm>
#include <fstream>
#include <string>
#include <tuple>
#include <vector>

int main() {
    std::ifstream in("input.txt");
    int n;
    if (!(in >> n))
        return 1;

    std::vector<std::tuple<std::string, int, int, int>> a;
    for (int i = 0; i < n; i++) {
        std::string s;
        int y, m, p;
        std::getline(in >> std::ws, s);
        if (!(in >> y >> m >> p))
            return 1;
        a.emplace_back(s, y, m, p);
    }

    std::stable_sort(a.begin(), a.end(), [](const auto &x, const auto &y) {
        return std::get<3>(x) < std::get<3>(y);
    });

    std::ofstream out("output.txt");
    out << n << '\n';
    for (const auto &[s, y, m, p] : a)
        out << s << '\n' << y << ' ' << m << ' ' << p << '\n';
}
```

Пример [input.txt](05/input.txt). Запускаю программу из папки `05`, где лежит этот файл.

```text
4
Lada Vesta
2020 65000 900000
Toyota
2017 120000 1250000
Ford Focus
2011 190000 500000
Renault
2014 160000 500000
```

Результат в `output.txt`.

```text
4
Ford Focus
2011 190000 500000
Renault
2014 160000 500000
Lada Vesta
2020 65000 900000
Toyota
2017 120000 1250000
```

### Задание 6 **(3)**

*Напишите шаблонную функцию*
```auto range(const T &container)``` *для нахождения размаха ряда
чисел в произвольном контейнере.* 

*Размахом называется разность
между максимальным и минимальным значением.*

*Проверьте ее
работу с контейнерами* **list**, **vector**, **set** *и типами* **int** *и* **double**.
```
#include <iostream>
#include <vector>
#include <set>
#include <list>
int main () {
    std::vector v1 ={1, 2, 3, 4, 5};
    std::vector v2 ={1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(v1) << ' ' << range(v2) << std::endl;
    std::set s1 ={1 , 2, 3 , 4, 5};
    std::set s2 ={1.1 , 2.2 , 3.3 , 4.4 , 5.5};
    std::cout << range (s1) << ' ' << range(s2) << std::endl;
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range (l1) << ' ' << range(l2) << std::endl;
    return 0;
}
```

**Решение**

`minmax_element` находит позиции минимума и максимума, а размах получается их вычитанием. Контейнер может быть списком, вектором или множеством. Для пустого контейнера минимума и максимума нет, поэтому функция выдаёт исключение.

Файл [06.cpp](06/06.cpp).

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <set>
#include <stdexcept>
#include <vector>

template <typename T>
auto range(const T &container) {
    auto a = std::begin(container);
    auto b = std::end(container);
    if (a == b)
        throw std::invalid_argument("Empty container");

    auto p = std::minmax_element(a, b);
    return *p.second - *p.first;
}

int main() {
    std::vector v1 = {1, 2, 3, 4, 5};
    std::vector v2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::set s1 = {1, 2, 3, 4, 5};
    std::set s2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};

    std::cout << range(v1) << ' ' << range(v2) << '\n';
    std::cout << range(s1) << ' ' << range(s2) << '\n';
    std::cout << range(l1) << ' ' << range(l2) << '\n';
}
```

Пример вывода.

```text
4 4.4
4 4.4
4 4.4
```

### Задание 7 **(3)**

*Рассмотрите две следующие шаблонные функции.*

* *Есть ли различия в результатах их работы?*
* *Есть ли различия в способе выполнения?*
* *Чем вторая функция лучше первой?*
* *Чем первая функция лучше второй?*
* *Являются ли эти функции рекурсивными?*

*Напишите пример программы, использующий эти функции.
Обратите внимание, что* ```__attribute__((always_inline))``` *является
специфическим атрибутом компилятора gcc. Если вы используете
другой компилятор, то можно заменить этот атрибут на ключевое
слово* **inline**.
```
constexpr __attribute__(( always_inline )) T ipow(T x){
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N/2>(x*x);
    else
        return ipow<N/2>(x*x) * x ;
}
```
```
template < typename T>
constexpr inline T ipow (int N, T x){
    if (N == 1)
        return x;
     else if (N % 2 == 0)
        return ipow(N/2, x*x);
     else
        return ipow (N/2 , x*x) * x;
}
```

**Решение**

Обе версии считают одну и ту же степень при положительном показателе. На каждом шаге основание возводится в квадрат, а показатель делится пополам. При нечётном показателе домножаю результат на основание.

В первой версии показатель известен при компиляции. `if constexpr` оставляет только нужную ветку. Вызов `ipow<N / 2>` создаёт другую специализацию шаблона, поэтому это рекурсия по шаблонным параметрам. При раскрытии специализаций компилятор может убрать цепочку вызовов.

Во второй версии обычная рекурсия. Для одного типа основания используется одна специализация функции и показатель можно ввести с клавиатуры. Первая версия удобна для заранее известной степени, вторая — для степени из входных данных. При константных аргументах обе версии могут вычислиться при компиляции. При вводе 5 обе строки показывают `32`.

Файл [07.cpp](07/07.cpp).

```cpp
#include <iostream>

template <int N, typename T>
constexpr inline T ipow(T x) {
    static_assert(N > 0, "N must be positive");
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int n, T x) {
    if (n == 1)
        return x;
    if (n % 2 == 0)
        return ipow(n / 2, x * x);
    return ipow(n / 2, x * x) * x;
}

int main() {
    int n;
    std::cin >> n;
    if (n < 1)
        return 1;

    constexpr double x = ipow<5>(2.0);
    std::cout << x << '\n';
    std::cout << ipow(n, 2.0) << '\n';
}
```

Пример вывода.

```text
32
32
```

### Задание 8 **(3)**

*Запишите шаблонный класс* **numerator** *с одним шаблонным
параметром* **T**. 

*В классе должно быть одно открытое статическое поле*
```int count``` *и два скрытых поля* ```int id``` *и* ```T value```. 

*Поле* **id** *должно
хранить порядковый номер объекта. Первый созданный объект должен
получить номер 0, следующий — номер 1 и так далее.*

*Запишите методы для доступа к полям объекта и инициализирующий
конструктор с одним параметром типа* **T**. *В частности должен работать
следующий код.*
```
numerator x = 10 , y = 20;
std::cout << "x " << x.getid () << " " << x.getval() << std::endl;
std::cout << "y " << y.getid () << " " << y.getval() << std::endl;
std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
```
*Для инициализации статического поля count после объявления класса
можно записать следующий код.*
```
template < typename T >
int numerator<T>::count = 0;
```
*В функции main создайте по нескольку объектов с несколькими
шаблонными параметрами. Проверьте, как работает нумерация. В
частности, является ли нумерация объектов с разными типами сквозной. Объясните результаты.*

**Решение**

У каждого типа свой счётчик. Объекты с `int`, `double` и `std::string` получают номера в отдельных очередях, каждая начинается с нуля. Конструктор берёт текущий `count` и увеличивает его. Копия получает отдельный номер, а присваивание меняет только значение. В примере со списком сначала создаются пять временных объектов, потом вектор копирует их. Поэтому номера элементов вектора начинаются с 7.

Файл [08.cpp](08/08.cpp).

```cpp
#include <iostream>
#include <string>
#include <vector>

template <typename T>
class numerator {
private:
    int id;
    T value;

public:
    static int count;

    numerator(T x) : id(count++), value(x) {}

    numerator(const numerator &x) : numerator(x.value) {}

    numerator &operator=(const numerator &x) {
        value = x.value;
        return *this;
    }

    int getid() const {
        return id;
    }

    const T &getval() const {
        return value;
    }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator x = 10, y = 20;
    numerator a = 1.5, b = 2.5;
    numerator c = std::string("cat"), d = std::string("dog");

    std::cout << "x " << x.getid() << ' ' << x.getval() << '\n';
    std::cout << "y " << y.getid() << ' ' << y.getval() << '\n';
    std::cout << "double " << a.getid() << ' ' << b.getid() << '\n';
    std::cout << "string " << c.getid() << ' ' << d.getid() << '\n';

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
    for (const auto &z : v)
        std::cout << z.getid() << ' ' << z.getval() << '\n';
}
```

Пример вывода.

```text
x 0 10
y 1 20
double 0 1
string 0 1
7 5
8 4
9 3
10 2
11 1
```
