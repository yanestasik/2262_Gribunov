# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

**Решение**

```cpp
#include <iostream>

class box {
private:
    double length, width, height;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}
};

int main() {
    box x(2, 3, 4);
    std::cout << sizeof(x) << '\n';
}
```

```text
24
```

Поля закрыты через `private`. Конструктор записывает в них размеры. `sizeof(x)` показывает размер объекта в байтах. На моём компьютере это 24 байта, по 8 байт на каждое поле.

### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

**Решение**

```cpp
#include <iostream>

class box {
private:
    double length, width, height;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}

    double volume() const {
        return length * width * height;
    }

    double surface() const {
        return 2 * (length * width + length * height + width * height);
    }
};

int main() {
    box x(2, 3, 4);
    std::cout << x.volume() << ' ' << x.surface() << '\n';
    std::cout << sizeof(x) << '\n';
}
```

```text
24 52
24
```

Объём равен произведению трёх размеров. У коробки три пары одинаковых граней, поэтому площадь равна `2 * (length * width + length * height + width * height)`. Для размеров 2, 3 и 4 объём равен 24, площадь равна 52. Размер объекта по-прежнему 24 байта. Обычные методы хранятся отдельно, их код не копируется в каждый объект.

### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

**Решение**

```cpp
#include <iostream>

class box {
private:
    double length, width, height;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}

    double volume() const {
        return length * width * height;
    }

    double surface() const {
        return 2 * (length * width + length * height + width * height);
    }
};

int main() {
    box *x = new box(2, 3, 4);
    box *y = new box(1, 2, 3);

    std::cout << x->volume() << ' ' << x->surface() << '\n';
    std::cout << y->volume() << ' ' << y->surface() << '\n';

    delete x;
    delete y;
}
```

```text
24 52
6 22
```

В C++ `new` создаёт объект в куче. Методы через указатель вызываются с `->`. После работы каждый объект освобождаю через `delete`. В Java объект тоже создаётся через `new`, но метод вызывается через точку. Память объектов без доступных ссылок освобождает сборщик мусора, поэтому вручную вызывать `delete` не нужно.

### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

**Решение**

```cpp
#include <iostream>

class box {
private:
    double length, width, height;
    static int count;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}

    void addresses() const {
        std::cout << &length << ' ' << &width << ' '
                  << &height << ' ' << &count << '\n';
    }
};

int box::count = 0;

int main() {
    box *x = new box(2, 3, 4);
    static box y(1, 2, 3);
    box z(4, 5, 6);

    std::cout << "Heap: ";
    x->addresses();
    std::cout << "Static: ";
    y.addresses();
    std::cout << "Stack: ";
    z.addresses();

    delete x;
}
```

Пример вывода на моём компьютере.

```text
Heap: 0x1056e8d20 0x1056e8d28 0x1056e8d30 0x104e7c000
Static: 0x104e7c008 0x104e7c010 0x104e7c018 0x104e7c000
Stack: 0x16af8a218 0x16af8a220 0x16af8a228 0x104e7c000
```

Первые три адреса принадлежат обычным полям. У каждого объекта свои поля, поэтому адреса различаются. Четвёртый адрес одинаковый. Статическое поле `count` одно на весь класс. Объект `x` создан в куче, `y` имеет статическое время хранения, а локальный `z` обычно размещается на стеке. Конкретные адреса зависят от запуска.

### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.

**Решение**

```cpp
#include <iostream>

class box {
private:
    double length, width, height;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}

    double volume() const {
        return length * width * height;
    }

    double surface() const {
        return 2 * (length * width + length * height + width * height);
    }
};

int main() {
    box a(2, 3, 4), b(1, 2, 3);
    box *x = &a, *y = &b;

    x = y;
    std::cout << (x == y) << ' ' << a.volume() << '\n';

    x = &a;
    *x = *y;
    std::cout << (x == y) << ' ' << a.volume() << '\n';
}
```

```text
1 24
0 6
```

При `x = y` копируется адрес. Оба указателя смотрят на `b`, а объём `a` остаётся равным 24. Потом возвращаю `x` на `a`. При `*x = *y` копируются поля коробки. Адреса разные, но теперь у коробки `a` такие же размеры, как у `b`, и объём равен 6.

### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*
```
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```
*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* ```0/1```;
* *работала инициализация* ```rational r = 3;```
* *работала инициализация* ```rational r(-2, 3);```
* *работала инициализация* ```rational t = r;```

**Решение**

```cpp
#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;

public:
    rational() : nom(0), denom(1) {}
    rational(long long n) : nom(n), denom(1) {}
    rational(long long n, unsigned long long d) : nom(n), denom(d) {}
    rational(const rational &r) = default;

    void print() const {
        std::cout << nom << '/' << denom << '\n';
    }
};

int main() {
    rational a;
    rational b = 3;
    rational r(-2, 3);
    rational t = r;

    a.print();
    b.print();
    r.print();
    t.print();
}
```

```text
0/1
3/1
-2/3
-2/3
```

Первый конструктор создаёт дробь 0/1. Конструктор с одним числом ставит знаменатель 1. Конструктор с двумя числами сохраняет оба значения. Конструктор копирования переносит поля из готовой дроби. В примере получаются 0/1, 3/1, −2/3 и −2/3.

### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

**Решение**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"


p = Point(2, 3)
print(p)
print(p.__dict__)
print(p.__class__)
```

```text
(2, 3)
{'x': 2, 'y': 3}
<class '__main__.Point'>
```

При создании точки Python вызывает `__init__`, который записывает координаты в `self.x` и `self.y`. Вызов `print(p)` берёт строку из `__str__`. В словаре `p.__dict__` видны поля этой точки, а `p.__class__` ссылается на класс `Point`. Имена полей появляются при присваивании.

### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.* 

*Напишите программу для проверки работы методов.*

**Решение**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"


class Rectangle:
    def __init__(self, a, b):
        self.a = a
        self.b = b

    def __str__(self):
        return f"Rectangle {self.a}, {self.b}"


r = Rectangle(Point(1, 5), Point(4, 1))
print(r)
```

```text
Rectangle (1, 5), (4, 1)
```

Прямоугольник хранит две точки. Поле `a` обозначает левый верхний угол, а `b` — правый нижний. При печати прямоугольника Python использует строковое представление обеих точек.

### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

**Решение**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"


class Rectangle:
    def __init__(self, a, b):
        self.a = a
        self.b = b

    def __str__(self):
        return f"Rectangle {self.a}, {self.b}"


def area(self):
    w = abs(self.b.x - self.a.x)
    h = abs(self.b.y - self.a.y)
    return w * h


Rectangle.area = area
r = Rectangle(Point(1, 5), Point(4, 1))
print(r.area())
```

```text
12
```

Объявляю обычную функцию `area` и присваиваю её классу через `Rectangle.area = area`. После этого функция доступна как метод. При вызове `r.area()` Python сам передаёт объект `r` в параметр `self`. Ширина равна 3, высота равна 4, площадь равна 12.

### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*

**Решение**

```python
from math import sqrt


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"


class Rectangle:
    def __init__(self, a, b):
        self.a = a
        self.b = b

    def __str__(self):
        return f"Rectangle {self.a}, {self.b}"


def area(self):
    w = abs(self.b.x - self.a.x)
    h = abs(self.b.y - self.a.y)
    return w * h


Rectangle.area = area


class Segment:
    def __init__(self, a, b):
        self.a = a
        self.b = b

    def __str__(self):
        return f"Segment {self.a}, {self.b}"

    def length(self):
        x = self.b.x - self.a.x
        y = self.b.y - self.a.y
        return sqrt(x * x + y * y)


r = Rectangle(Point(1, 5), Point(4, 1))
print(r)
print(r.area())

r.__class__ = Segment
print(r)
print(r.length())
```

```text
Rectangle (1, 5), (4, 1)
12
Segment (1, 5), (4, 1)
5.0
```

До смены класса объект печатается как прямоугольник и даёт площадь 12. После присваивания `r.__class__ = Segment` тот же объект использует методы отрезка. Конструктор повторно не вызывается, поэтому остаются прежние точки `a` и `b`. В примере классы устроены одинаково и используют одни и те же имена полей. Длина отрезка равна квадратному корню из суммы квадратов разностей координат. Здесь получается 5.

## Дополнительные задания

### Задание 1 **(20)**

*Напишите на языке С++ класс* **matrix** для работы с матрицами квадратного вида. Напишите методы для нахождения 
определителя матрицы, для сложения и умножения матриц, для умножения матрицы на число.

