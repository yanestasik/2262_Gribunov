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
