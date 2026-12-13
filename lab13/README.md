# Языки программирования
## Лабораторная работа 13

**Основные задания этой работы требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя защищенными полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Защищенные поля задаются с использованием ключевого
слова* **protected:**.

*В первой строке файла с определением класса запишите директиву для запрета повторного включения*
```
#pragma once
```

*Добавьте в класс инициализирующий
конструктор и метод* **volume** *для вычисления объема коробки.*

*Добавьте в класс метод* **addr** *для вывода адреса объекта и адресов всех его полей.*

*Добавьте в класс метод* **print** для вывода размеров коробки.

*Проверьте работу методов. Вызовите методы базового класса у объекта.*

*Выведите размер объекта в байтах.*

**Решение**

`protected` закрывает поля для внешнего кода, но оставляет их доступными внутри наследника. Конструктор записывает три размера. `#pragma once` не даёт включить заголовок повторно. В `addr` указатель `this` содержит адрес объекта. Для размеров 10, 8 и 5 объём равен 400. На моём Mac объект занял 24 байта.

Файл [box.hpp](01/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    double volume();
    double surface();
    void print();
    void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [01.cpp](01/01.cpp).

```cpp
#include "box.hpp"

int main() {
    box a(10, 8, 5);
    a.box::print();
    a.box::addr();
    std::cout << "volume = " << a.box::volume() << '\n';
    std::cout << "size = " << sizeof(a) << '\n';
}
```

Вывод программы.

```text
length = 10, width = 8, height = 5
this = 0x16efba1e8, &length = 0x16efba1e8, &width = 0x16efba1f0, &height = 0x16efba1f8
volume = 400
size = 24
```

### Задание 2 **(2)**

*Запишите класс* **extbox**, *наследующий класс* **box**. *Добавьте в новый класс еще одно поле*
**thickness**. *Добавьте в класс инициализирующий конструктор. Переопределите метод* **volume**,
*чтобы объем коробки считался с учетом толщины.*

*Переопределите методы* **addr** и **print** *так, чтобы они работали со всеми полями класса наследника, но при этом
использовали методы класса предка.*

*Проверьте работу методов.*

**Решение**

`extbox` вызывает конструктор `box` для трёх размеров и сохраняет толщину отдельно. Из каждого размера вычитаю две толщины, потому что стенка есть с обеих сторон. В примере внутренний объём равен `6 * 4 * 1 = 24`. В `addr` и `print` сначала вызываю методы `box`, затем вывожу толщину. Вызов `a.box::volume()` явно берёт метод базового класса и даёт 400.

Файл [box.hpp](02/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    double volume();
    double surface();
    void print();
    void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [extbox.hpp](02/extbox.hpp).

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick):
        box(len,wid,hei), thickness(thick){
    }
    double volume();
    void addr();
    void print();
};

inline double extbox::volume(){
    return(length - 2*thickness) * (width -2*thickness) * (height -2*thickness);
}
inline void extbox::addr(){
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

inline void extbox::print(){
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

Файл [02.cpp](02/02.cpp).

```cpp
#include <iostream>
#include "extbox.hpp"

int main(){
    extbox a(10,8,5,2);
    a.print();
    a.addr();
    std::cout << "volume = " << a.volume() << std::endl;
    std::cout << "box method " << std::endl;
    a.box::print();
    a.box::addr();
    std::cout << "volume = " << a.box::volume() << std::endl;
    return 0;
}
```

Вывод программы.

```text
length = 10, width = 8, height = 5
thick = 2
this = 0x16d3d61d8, &length = 0x16d3d61d8, &width = 0x16d3d61e0, &height = 0x16d3d61e8
&thick = 0x16d3d61f0
volume = 24
box method 
length = 10, width = 8, height = 5
this = 0x16d3d61d8, &length = 0x16d3d61d8, &width = 0x16d3d61e0, &height = 0x16d3d61e8
volume = 400
```

### Задание 3 **(2)**

*Создайте по два объекта классов* **box** и **extbox** *на стеке и в куче. Выведите адреса 
самих объектов и адреса их полей. Проверьте работу метода* **volume**.
*Найдите размер объектов. Нарисуйте расположение полей объектов в памяти.*

*В отчет запишите выводы.*

**Решение**

На стеке созданы `a` и `b`, в куче — объекты по адресам `x` и `y`. Способ создания объекта не меняет его размер. На моём Mac `box` занимает 24 байта, а `extbox` — 32. Объёмы обычных коробок равны 400, внутренние объёмы коробок со стенками — 24.

Смещения полей от начала объекта в этом запуске.

```text
box     [0: length][8: width][16: height]
extbox  [0: length][8: width][16: height][24: thickness]
```

Файл [box.hpp](03/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    double volume();
    double surface();
    void print();
    void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [extbox.hpp](03/extbox.hpp).

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick):
        box(len,wid,hei), thickness(thick){
    }
    double volume();
    void addr();
    void print();
};

inline double extbox::volume(){
    return(length - 2*thickness) * (width -2*thickness) * (height -2*thickness);
}
inline void extbox::addr(){
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

inline void extbox::print(){
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

Файл [03.cpp](03/03.cpp).

```cpp
#include <iostream>
#include "extbox.hpp"

int main(){
    box a(10,8,5);
    extbox b(10,8,5,2);
    box *x = new box(10,8,5);
    extbox *y = new extbox(10,8,5,2);
    std::cout << "&a = " << &a << " size = " << sizeof(a) << std::endl;        
    a.addr();
    std::cout << "&b = " << &b << " size = " << sizeof(b) << std::endl;
    b.addr();
    std::cout << "x = " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();
    std::cout << "y = " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();
    std::cout << "a.volume = " << a.volume() << std::endl;
    std::cout << "b.volume = " << b.volume() << std::endl;
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;
    delete x;
    delete y;
    return 0;
}
```

Вывод программы.

```text
&a = 0x16d3ba1d0 size = 24
this = 0x16d3ba1d0, &length = 0x16d3ba1d0, &width = 0x16d3ba1d8, &height = 0x16d3ba1e0
&b = 0x16d3ba1b0 size = 32
this = 0x16d3ba1b0, &length = 0x16d3ba1b0, &width = 0x16d3ba1b8, &height = 0x16d3ba1c0
&thick = 0x16d3ba1c8
x = 0x102a74d20 size = 24
this = 0x102a74d20, &length = 0x102a74d20, &width = 0x102a74d28, &height = 0x102a74d30
y = 0x102a74d40 size = 32
this = 0x102a74d40, &length = 0x102a74d40, &width = 0x102a74d48, &height = 0x102a74d50
&thick = 0x102a74d58
a.volume = 400
b.volume = 24
x->volume = 400
y->volume = 24
```

### Задание 4 **(2)**

*Измените создание одного из объектов* **extbox** *так, чтобы он создавался в куче в куче через указатель на* **box**.
```
box *y = new extbox(10, 6, 3, 1);
```
*Найдите объемы коробок, используя метод* **volume**. *Проверьте, какие из методов были вызваны.*

*Как компилятор определяет из какого класса следует вызвать метод?*

*В отчет запишите выводы.*

**Решение**

Хотя `y` указывает на `extbox`, его объявленный тип — `box *`. Метод `volume` пока обычный. Компилятор выбирает `box::volume` по типу указателя, поэтому вызов через `y` даёт внешний объём `10 * 6 * 3 = 180`. Внутренний объём был бы `8 * 4 * 1 = 32`. Выражение `sizeof(*y)` также использует тип `box`. При освобождении возвращаю указателю тип `extbox *`, поскольку у `box` здесь деструктор ещё не виртуальный.

Файл [box.hpp](04/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    double volume();
    double surface();
    void print();
    void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [extbox.hpp](04/extbox.hpp).

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick):
        box(len,wid,hei), thickness(thick){
    }
    double volume();
    void addr();
    void print();
};

inline double extbox::volume(){
    return(length - 2*thickness) * (width -2*thickness) * (height -2*thickness);
}
inline void extbox::addr(){
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

inline void extbox::print(){
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

Файл [04.cpp](04/04.cpp).

```cpp
#include <iostream>
#include "extbox.hpp"

int main(){
    box *x = new box(10,8,5);
    box *y = new extbox(10,6,3,1);
    std::cout << "x = " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();
    std::cout << "y = " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;
    delete x;
    delete static_cast<extbox *>(y);
    return 0;
}
```

Вывод программы.

```text
x = 0x1027c8d20 size = 24
this = 0x1027c8d20, &length = 0x1027c8d20, &width = 0x1027c8d28, &height = 0x1027c8d30
y = 0x1027c8d40 size = 24
this = 0x1027c8d40, &length = 0x1027c8d40, &width = 0x1027c8d48, &height = 0x1027c8d50
x->volume = 400
y->volume = 180
```

### Задание 5 **(2)**

*Измените класс* **box** *из предыдущего задания, сделав метод* **volume** *виртуальным.*

* *Проверьте, как изменились адреса объектов* **box** и **extbox** *и адреса их полей. 
Изменился ли размер объектов?*

* *Нарисуйте расположение полей объектов в памяти.*

* *Проверьте изменился ли вызываемый метод* **volume**.

*В отчет запишите выводы.*

**Решение**

После добавления `virtual` вызов через `box *` выбирает метод по фактическому классу. Для `x` получается 400, для `y` — 32. Виртуальный деструктор позволяет вызвать `delete y` через указатель на базовый класс.

На моём Mac размер `box` вырос с 24 до 32 байт, а `extbox` — с 32 до 40. В начале объекта появился служебный указатель на таблицу виртуальных методов. Первое поле теперь находится на 8 байт дальше начала объекта. Сами абсолютные адреса могут меняться между запусками.

```text
box     [0: указатель на таблицу][8: length][16: width][24: height]
extbox  [0: указатель на таблицу][8: length][16: width][24: height][32: thickness]
```

Файл [box.hpp](05/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    virtual double volume();
    virtual ~box() = default;
    double surface();
    virtual void print();
    virtual void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [extbox.hpp](05/extbox.hpp).

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick):
        box(len,wid,hei), thickness(thick){
    }
    double volume() override;
    void addr() override;
    void print() override;
};

inline double extbox::volume(){
    return(length - 2*thickness) * (width -2*thickness) * (height -2*thickness);
}
inline void extbox::addr(){
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

inline void extbox::print(){
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

Файл [05.cpp](05/05.cpp).

```cpp
#include "extbox.hpp"

int main() {
    box a(10, 8, 5);
    extbox b(10, 6, 3, 1);
    box *x = new box(10, 8, 5);
    box *y = new extbox(10, 6, 3, 1);

    std::cout << "box size = " << sizeof(a) << '\n';
    std::cout << "extbox size = " << sizeof(b) << '\n';
    a.addr();
    b.addr();
    x->addr();
    y->addr();

    std::cout << "x->volume = " << x->volume() << '\n';
    std::cout << "y->volume = " << y->volume() << '\n';
    delete x;
    delete y;
}
```

Вывод программы.

```text
box size = 32
extbox size = 40
this = 0x16bcd21c8, &length = 0x16bcd21d0, &width = 0x16bcd21d8, &height = 0x16bcd21e0
this = 0x16bcd21a0, &length = 0x16bcd21a8, &width = 0x16bcd21b0, &height = 0x16bcd21b8
&thick = 0x16bcd21c0
this = 0x104748d20, &length = 0x104748d28, &width = 0x104748d30, &height = 0x104748d38
this = 0x104748d40, &length = 0x104748d48, &width = 0x104748d50, &height = 0x104748d58
&thick = 0x104748d60
x->volume = 400
y->volume = 32
```

### Задание 6 **(3)**

*Напишите программу, в которой будет создаваться вектор из 8 объектов классов* **box** и **extbox**. 
*В векторе должны храниться указатели на объекты различных классов. Далее требуется упорядочить коробки
в векторе по возрастанию их объема.* *После сортировки программа должна выводить размеры коробок.*

**Решение**

В векторе восемь указателей `box *`. При сравнении вызываю `volume`. Для обычной коробки берётся полный объём, для `extbox` — внутренний. После сортировки `print` выводит размеры и для `extbox` добавляет толщину. Объекты живут до конца `main`, поэтому указатели действительны всё время работы с вектором.

Файл [box.hpp](06/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    virtual double volume();
    virtual ~box() = default;
    double surface();
    virtual void print();
    virtual void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [extbox.hpp](06/extbox.hpp).

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick):
        box(len,wid,hei), thickness(thick){
    }
    double volume() override;
    void addr() override;
    void print() override;
};

inline double extbox::volume(){
    return(length - 2*thickness) * (width -2*thickness) * (height -2*thickness);
}
inline void extbox::addr(){
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

inline void extbox::print(){
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

Файл [06.cpp](06/06.cpp).

```cpp
#include <algorithm>
#include <vector>
#include "extbox.hpp"

int main() {
    box a(2, 2, 2), b(3, 4, 5), c(5, 5, 5), d(6, 5, 4);
    extbox e(5, 5, 5, 1), f(10, 6, 3, 1);
    extbox g(7, 6, 5, 1), h(8, 8, 8, 1);
    std::vector<box *> v = {&a, &b, &c, &d, &e, &f, &g, &h};

    std::sort(v.begin(), v.end(), [](box *x, box *y) {
        return x->volume() < y->volume();
    });

    for (box *x : v) {
        x->print();
        std::cout << "volume = " << x->volume() << '\n';
    }
}
```

Вывод программы.

```text
length = 2, width = 2, height = 2
volume = 8
length = 5, width = 5, height = 5
thick = 1
volume = 27
length = 10, width = 6, height = 3
thick = 1
volume = 32
length = 3, width = 4, height = 5
volume = 60
length = 7, width = 6, height = 5
thick = 1
volume = 60
length = 6, width = 5, height = 4
volume = 120
length = 5, width = 5, height = 5
volume = 125
length = 8, width = 8, height = 8
thick = 1
volume = 216
```

### Задание 7 **(4)**

*Запишите класс* **contents** *с полями* **price** и
**fragility**. *Добавьте в класс инициализирующий конструктор и виртуальный метод* **delivery_price**. *Реализация 
метода может быть произвольной, но при этом она должна разумно следовать из названия.*
*Добавьте метод* **addr**, *работающий как в предыдущих заданиях*.

* *Создайте класс* **package**, *унаследовав его от классов* **extbox** и **contents**.
*Добавьте в класс инициализирующий конструктор.*
*Переопределите метод* **delivery_price**, *чтобы учесть размеры коробки.*
*Переопределите метод* **addr**, *чтобы он выводил все адреса полей посылки.*

* *Создайте объект класса* **package** *в куче и на стеке. Выведите адреса полей.
Найдите размер объекта. Нарисуйте расположение полей объекта в памяти.*

* *Создайте три указателя типа* **box**, **extbox**, **contents** *и присвойте им
указатель на созданный объект типа* **package**. *Выведите адреса, хранящиеся в указателях.*

* *Поясните, какие сложности могут возникнуть с реализацией множественного наследования в эффективном компилируемом языке, таком как С++*

*В отчет запишите выводы.*

**Решение**

Цена доставки состоит из базовой суммы, небольшой доли цены содержимого, доплаты за хрупкость и доплаты за внешний объём коробки. Для примера выходит `50 + 2 + 20 + 18 = 90`.

Объект содержит две базовые части. В моём запуске указатели `box *` и `extbox *` содержат адрес начала посылки. Указатель `contents *` находится на 40 байт дальше, где начинается вторая базовая часть. При преобразовании указателя компилятор должен учесть это смещение. При виртуальном вызове через вторую базовую часть ему может понадобиться скорректировать `this`, чтобы метод получил адрес всей посылки. Если у родителей совпадают имена методов, может понадобиться явно указать, метод какого класса вызывается.

Схема для проверенной сборки. Объект `package` занимает 64 байта и на стеке, и в куче.

```text
часть extbox
  0: указатель на таблицу виртуальных методов
  8: length
 16: width
 24: height
 32: thickness

часть contents
 40: указатель на таблицу виртуальных методов
 48: price
 56: fragility
```

Файл [box.hpp](07/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    virtual double volume();
    virtual ~box() = default;
    double surface();
    virtual void print();
    virtual void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [extbox.hpp](07/extbox.hpp).

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick):
        box(len,wid,hei), thickness(thick){
    }
    double volume() override;
    void addr() override;
    void print() override;
};

inline double extbox::volume(){
    return(length - 2*thickness) * (width -2*thickness) * (height -2*thickness);
}
inline void extbox::addr(){
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

inline void extbox::print(){
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

Файл [contents.hpp](07/contents.hpp).

```cpp
#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;

public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual ~contents() = default;

    virtual double delivery_price() {
        return 50 + 0.01 * price + 10 * fragility;
    }

    virtual void addr() {
        std::cout << "contents this = " << this
                  << ", &price = " << &price
                  << ", &fragility = " << &fragility << '\n';
    }
};
```

Файл [package.hpp](07/package.hpp).

```cpp
#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents {
public:
    package(double l, double w, double h, double t, double p, double f)
        : extbox(l, w, h, t), contents(p, f) {}

    double delivery_price() override {
        return contents::delivery_price() + box::volume() * 0.1;
    }

    void addr() override {
        extbox::addr();
        contents::addr();
    }
};
```

Файл [07.cpp](07/07.cpp).

```cpp
#include "package.hpp"

int main() {
    package a(10, 6, 3, 1, 200, 2);
    package *p = new package(10, 6, 3, 1, 200, 2);

    std::cout << "stack: " << &a << '\n';
    a.addr();
    std::cout << "heap: " << p << '\n';
    p->addr();
    std::cout << "size = " << sizeof(a) << '\n';

    box *x = p;
    extbox *y = p;
    contents *z = p;
    std::cout << "box * = " << x << '\n';
    std::cout << "extbox * = " << y << '\n';
    std::cout << "contents * = " << z << '\n';
    std::cout << "delivery = " << z->delivery_price() << '\n';

    delete p;
}
```

Вывод программы.

```text
stack: 0x16f3521a8
this = 0x16f3521a8, &length = 0x16f3521b0, &width = 0x16f3521b8, &height = 0x16f3521c0
&thick = 0x16f3521c8
contents this = 0x16f3521d0, &price = 0x16f3521d8, &fragility = 0x16f3521e0
heap: 0x101370d20
this = 0x101370d20, &length = 0x101370d28, &width = 0x101370d30, &height = 0x101370d38
&thick = 0x101370d40
contents this = 0x101370d48, &price = 0x101370d50, &fragility = 0x101370d58
size = 64
box * = 0x101370d20
extbox * = 0x101370d20
contents * = 0x101370d48
delivery = 90
```

### Задание 8 **(3)**

*Напишите программу, в которой объявите вектор из указателей типа* **box**. *Создайте несколько объектов разных типов*
**box**, **extbox**, **package** *и занесите указатели на них в вектор.
Напишите программу, которая найдет количество объектов каждого из типов в векторе.*

*В отчет запишите пояснения к работе программы.*

**Решение**

`box` содержит виртуальные методы, поэтому `typeid(*x)` узнаёт фактический тип объекта. Проверяю именно `*x`, потому что `x` сам по себе всегда имеет тип `box *`. Так каждый объект попадает только в свой счётчик. Например, `package` учитывается отдельно от `extbox`.

Файл [box.hpp](08/box.hpp).

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    virtual double volume();
    virtual ~box() = default;
    double surface();
    virtual void print();
    virtual void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
```

Файл [extbox.hpp](08/extbox.hpp).

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick):
        box(len,wid,hei), thickness(thick){
    }
    double volume() override;
    void addr() override;
    void print() override;
};

inline double extbox::volume(){
    return(length - 2*thickness) * (width -2*thickness) * (height -2*thickness);
}
inline void extbox::addr(){
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

inline void extbox::print(){
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

Файл [contents.hpp](08/contents.hpp).

```cpp
#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;

public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual ~contents() = default;

    virtual double delivery_price() {
        return 50 + 0.01 * price + 10 * fragility;
    }

    virtual void addr() {
        std::cout << "contents this = " << this
                  << ", &price = " << &price
                  << ", &fragility = " << &fragility << '\n';
    }
};
```

Файл [package.hpp](08/package.hpp).

```cpp
#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents {
public:
    package(double l, double w, double h, double t, double p, double f)
        : extbox(l, w, h, t), contents(p, f) {}

    double delivery_price() override {
        return contents::delivery_price() + box::volume() * 0.1;
    }

    void addr() override {
        extbox::addr();
        contents::addr();
    }
};
```

Файл [08.cpp](08/08.cpp).

```cpp
#include <typeinfo>
#include <vector>
#include "package.hpp"

int main() {
    box a(2, 3, 4), b(4, 5, 6);
    extbox c(5, 5, 5, 1), d(7, 6, 5, 1), e(6, 6, 6, 1);
    package f(10, 6, 3, 1, 200, 2);
    std::vector<box *> v = {&a, &b, &c, &d, &e, &f};

    int n = 0, m = 0, k = 0;
    for (box *x : v) {
        if (typeid(*x) == typeid(box))
            n++;
        else if (typeid(*x) == typeid(extbox))
            m++;
        else if (typeid(*x) == typeid(package))
            k++;
    }

    std::cout << "box: " << n << '\n';
    std::cout << "extbox: " << m << '\n';
    std::cout << "package: " << k << '\n';
}
```

Вывод программы.

```text
box: 2
extbox: 3
package: 1
```
