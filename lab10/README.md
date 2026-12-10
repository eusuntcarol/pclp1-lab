# Lab 10: Arrays, memory, strings, structs and files

Nothing really new this time. You already know every piece: arrays, `malloc`, strings, structs, unions, files. This lab is about putting them together in the same program, and about the few problems that only show up when you do.

## 1. A matrix on the heap

When the size of a matrix comes from a file, you can't write `int m[n][cols]` (no VLAs, remember). There are two ways to do it with `malloc`.

### Array of rows

```c
int **m = malloc(n * sizeof(int *));      // n pointers, one per row
for (i = 0; i < n; i++)
	m[i] = malloc(cols * sizeof(int));    // each row on its own

m[i][j] = 7;                              // same syntax as a normal matrix
```

```
 m
+---+      +---+---+---+---+
| --+----> | ---------------+--> [ row 0: cols ints ]
+---+      +---+
           | ---------------+--> [ row 1: cols ints ]
           +---+
           | ---------------+--> [ row 2: cols ints ]
           +---+
```

That is `n + 1` calls to `malloc`, so you need `n + 1` calls to `free`. Rows first, then the array of pointers:

```c
for (i = 0; i < n; i++)
	free(m[i]);
free(m);
```

The other way round does not work: after `free(m)` you are not allowed to read `m[i]` anymore.

### One block

```c
int *m = malloc(n * cols * sizeof(int));

m[i * cols + j] = 7;                      // row i, column j
free(m);                                  // one malloc, one free
```

The rows sit one after another, exactly like in a normal 2D array. Less to allocate and free, but you write the index yourself.

## 2. An array that grows

You don't know how many records the file has. Keep two numbers:

- `n` - how many elements you have;
- `cap` - how many fit in the memory you allocated.

When `n == cap`, the array is full: make it twice as big with `realloc`.

```c
struct car *v = malloc(cap * sizeof(struct car));
...
if (n == cap) {
	struct car *tmp = realloc(v, 2 * cap * sizeof(struct car));
	if (tmp == NULL) {
		free(v);
		return 1;
	}
	v = tmp;
	cap = 2 * cap;
}
v[n] = new_car;
n++;
```

Three details:

- the size given to `realloc` is in **bytes**, not in elements;
- `realloc` may move the array somewhere else and returns the new address. The old one is no longer valid;
- if `realloc` fails it returns `NULL`, but the old array is still there. Writing `v = realloc(v, ...)` would lose the only pointer to it. That's why `tmp`.

Why double and not `+1`? Each `realloc` may copy the whole array. Doubling means very few of them: 1000 elements need about 10.

## 3. Strings inside structs

Two ways to keep a name in a struct:

```c
struct a { char name[32]; };      // always 32 bytes, max 31 letters
struct b { char *name; };         // only a pointer, the text is somewhere else
```

With `char *name`, you allocate exactly what you need:

```c
char buf[64];
scanf("%63s", buf);
p.name = malloc(strlen(buf) + 1);   // + 1 for '\0'
strcpy(p.name, buf);
```

Now an array of such structs owns many small blocks:

```
 v
+------+------+------+
| name | name | name |      v:  1 block
+--+---+--+---+--+---+
   |      |      |
   v      v      v
 "Rico" "Mara" "MaximilianTheFixer"   names: n blocks
```

Free the names first, while you can still reach them through `v`, then `v`:

```c
for (i = 0; i < n; i++)
	free(v[i].name);
free(v);
```

## 4. enum + union: one record, several kinds

Sometimes the records in an array are not all the same kind. A police radio reports crashes (a position), robberies (an amount) and chases (a plate and a speed). A struct with all these fields wastes memory: every record uses only some of them. A union keeps them in the same bytes, and an `enum` says which one is valid:

```c
enum kind { CRASH, ROBBERY, CHASE, KIND_COUNT };

struct event {
	enum kind kind;          // which member of data is valid
	union {
		int amount;
		struct { int x, y; } pos;
	} data;
};
```

The values of an `enum` are just `0, 1, 2, ...`, so they work as array indexes. A last value like `KIND_COUNT` tells you how many kinds there are:

```c
const char *names[KIND_COUNT] = { "CRASH", "ROBBERY", "CHASE" };
int count[KIND_COUNT] = { 0 };

count[e.kind]++;                       // no if/switch needed
printf("%s\n", names[e.kind]);         // enum -> text
```

Going from text to enum is a simple loop over `names` with `strcmp`.

## 5. Sorting records and binary search

`qsort` sorts any array, if you tell it how to compare two elements. For records sorted by a string, the comparison is `strcmp`:

```c
int by_name(const void *a, const void *b)
{
	const struct contact *x = a;
	const struct contact *y = b;
	return strcmp(x->name, y->name);
}

qsort(v, n, sizeof(struct contact), by_name);
```

Once the array is sorted, you don't need to check every element to find one. **Binary search**:

1. look at the element in the middle of the part you still search;
2. if it is the one, done;
3. if what you search is smaller, it can only be in the left half: keep searching only there;
4. otherwise, only in the right half;
5. if the part you search becomes empty, the element is not there.

Searching `Kiki` among 10 sorted names:

```
 0      1     2    3     4     5      6     7     8     9
Bruno  Duke  Ivy  Kiki  Mara  Maxi.. Nina  Otto  Rico  Zed
[0..9]  middle 4: Mara.  Kiki < Mara  -> keep [0..3]
[0..3]  middle 1: Duke.  Kiki > Duke  -> keep [2..3]
[2..3]  middle 2: Ivy.   Kiki > Ivy   -> keep [3..3]
[3..3]  middle 3: Kiki.  found, 4 steps
```

Each step throws away half of what is left, so 1000 names need at most 10 steps. You will write it yourself in exercise 4.

## 6. Reading an unknown number of records from a file

The loop from lab 9, with the array from section 2:

```c
while (fscanf(f, "%63s %d", buf, &price) == 2) {
	// grow v if n == cap
	// copy buf and price into v[n]
	n++;
}
```

No `NMAX` anymore: the file decides how big the array gets.

## 7. Saving a struct that holds a pointer

In lab 9, `fwrite` saved a whole struct in one go. That worked because everything was **inside** the struct. Here it is not:

```c
struct contact {
	char *name;          // 8 bytes: an address
	char phone[16];
};

fwrite(v, sizeof(struct contact), n, f);
```

The file gets the **address** of each name, not the letters. The next time the program runs, the names are long gone and those addresses point nowhere.

To save a string you have to write the letters themselves. Since the names have different lengths, write the length first, so the program that reads knows how many letters follow:

```
+-----+---------+--------------+-----+---------+--------------+---
|  4  | R i c o | phone (16 B) |  4  | M a r a | phone (16 B) | ...
+-----+---------+--------------+-----+---------+--------------+---
 int    4 chars                  int    4 chars
```

When loading: read the length, `malloc(len + 1)`, read the letters, put the `'\0'` yourself.

## Checking your memory

The sanitizer checks every memory access while the program runs:

```
gcc -Wall -Wextra -g -fsanitize=address main.c -o main
./main
```

If something is wrong, it stops at the first problem and tells you what happened and on which line:

- `heap-buffer-overflow` - you wrote or read past the end of a block;
- `heap-use-after-free` - you used a block after `free`;
- `detected memory leaks` (at the end) - you forgot some `free`.

Use it for every exercise in this lab.

To see the bytes of a binary file: `xxd file.bin`, or `od -A d -t x1 file.bin` if you don't have `xxd`.

## Exercises

- `1-arrays-memory/` - growing garage, heat map
- `2-records/` - police radio, contacts, save contacts
- `3-bug-hunt/` - crew registry
