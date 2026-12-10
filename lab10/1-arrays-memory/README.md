# 1. Arrays and memory

Compile every exercise with `-fsanitize=address -g` (see the theory README).

## 1. Growing garage (Easy)

Tonight's crew doesn't know how many cars it will steal. Neither does your program.

```c
struct car {
	char model[16];
	int price;
};
```

Write a program that:

1. reads cars from the keyboard, `model price`, until the model is `end`;
2. keeps them in an array that starts with room for **1** car and doubles with `realloc` every time it is full. Print a line every time it grows;
3. prints how many cars there are and their total price;
4. sorts them by price, most expensive first, with `qsort`, and prints them;
5. frees the array.

No `NMAX` this time (no defined constant). You start from 1 and keep growing.

```
Stolen cars (model price), end to stop:
Vortex 45000
Neon 12000
  capacity 1 -> 2
Bolt 30500
  capacity 2 -> 4
Mirage 8000
Hawk 61000
  capacity 4 -> 8
end
5 cars, total $156500
Most expensive first:
  Hawk     $61000
  Vortex   $45000
  Bolt     $30500
  Neon     $12000
  Mirage   $8000
```

Questions:

- How many times does `realloc` run for 100 cars? What if you grew the array by 1 every time?
- In the example, how many places are still free at the end? Is that a problem?
- Why `tmp = realloc(v, ...)` and not `v = realloc(v, ...)`?
- Remove `sizeof(struct car)` from the `realloc` call. What does the sanitizer say? Why at the second car and not at the first?

## 2. Heat map (Medium)

The police keep a map of the city, split into blocks. `heat.txt` has the number of police cars seen in each block last night. The first line is the size of the map (rows, columns):

```
5 6
1 0 2 3 1 0
0 4 1 0 2 1
2 3 0 1 7 6
1 0 2 0 8 5
0 1 1 2 0 1
```

The size can be anything, so the matrix goes on the heap. Use an **array of rows** (`int **`).

Write a program that:

1. reads the size, allocates the matrix and reads it from the file;
2. prints the busiest block;
3. finds the hottest **2x2 zone** (four neighbouring blocks with the largest sum) and prints where it is;
4. frees everything.

```
Map: 5 x 6
Busiest block: row 3, col 4 (8 sightings)
Hottest 2x2 zone: rows 2-3, cols 4-5 (26 sightings)
```

Rows and columns are counted from 0.

Questions:

- For this file, how many times does your program call `malloc`? And `free`?
- Free `m` before the rows. What does the sanitizer say?
- Delete the loop that frees the rows. What does the sanitizer say at the end of the program?
- At step 3, where does your `j` stop? What happens if it goes one step further?

Bonus: rewrite it with the matrix in **one block** (`m[i * cols + j]`). How many `malloc` calls now?
