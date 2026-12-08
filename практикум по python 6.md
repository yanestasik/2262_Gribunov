# Практикум по Python 6

## 1.

```python
n = int(input())
a = list(map(int, input().split()))

for i in range(n):
    if a[i] >= 270:
        print('Crash', i + 1)
        break
else:
    print('No crash')
```

## 2.

```python
n = int(input())
a = [input() for _ in range(n)]
b = []

for i in range(1, n - 1):
    if a[i - 1] == a[i + 1]:
        b.append(i + 1)

if b:
    print(*b)
else:
    print(-1)
```

## 3.

```python
n = int(input())
a = map(int, input().split())
b = []
m = 0
k = 0

for x in a:
    if k == 0 or x > m:
        m = x
        k = 1
    elif x == m:
        k += 1

    b.append(str(m))
    b.append(str(k))

print(' '.join(b))
```

## 4.

```python
n = int(input())
a = list(map(int, input().split()))

b = []
i = 1

while i != 0:
    b.append(i)
    i = a[i - 1]

print(*(b + b[-2::-1]))
```

## 5.

```python
a = [input() for _ in range(8)]


def count_moves(c, enemy, d, start):
    k = 0

    for i in range(1, 7):
        for j in range(8):
            if a[i][j] != c:
                continue

            r = i + d
            if a[r][j] == '.':
                k += 1
                if i == start and a[r + d][j] == '.':
                    k += 1

            if j > 0 and a[r][j - 1] == enemy:
                k += 1
            if j < 7 and a[r][j + 1] == enemy:
                k += 1

    return k


print(count_moves('w', 'b', -1, 6), count_moves('b', 'w', 1, 1))
```
