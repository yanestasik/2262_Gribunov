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
