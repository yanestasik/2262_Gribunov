# Практикум по Python 5

## 1.

```python
n, m = map(int, input().split())
a = list(map(float, input().split()))

for _ in range(m):
    b = [(2 * a[0] + a[1]) / 3]

    for i in range(1, n - 1):
        b.append((a[i - 1] + a[i] + a[i + 1]) / 3)

    b.append((a[n - 2] + 2 * a[n - 1]) / 3)
    a = b

print(*a)
```

## 2.

```python
n = int(input())
a = list(map(int, input().split()))

a.sort(key=lambda x: (abs(x), x))
print(*a)
```

## 3.

```python
s = input()
n = int(input())
d = {}

for _ in range(n):
    x = input()
    d[x] = input()

for i in range(1, len(s)):
    a = s[:i]
    b = s[i:]

    if a in d and b in d:
        print(d[a] + d[b])
        break
```

## 4.

```python
n, m = map(int, input().split())
a = []

for _ in range(n):
    a.append(list(map(int, input().split())))

for j in range(m):
    b = []
    for i in range(n):
        b.append(a[i][j])
    print(*b)
```

## 5.

```python
import sys
from math import hypot

f = sys.stdin.buffer
w, h, s = map(int, f.readline().split())
n = int(f.readline())
a = []

for _ in range(n):
    x, y = map(int, f.readline().split())
    k = x // s
    if k % 2 == 1:
        y = -y
    a.append((k, y, x))

a.sort()

k, y, x = a[0]
x0, y0 = x, abs(y)
d = 0.0

for i in range(1, n):
    k, y, x = a[i]
    y = abs(y)
    d += hypot(x - x0, y - y0)
    x0, y0 = x, y

print(d)
```
