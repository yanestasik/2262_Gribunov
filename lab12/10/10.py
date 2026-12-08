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
