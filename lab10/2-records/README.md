# 2. Records

## 3. Police radio (Medium)

All night, the police radio reports what happens in Vice Port. `radio.txt` has one event per line, and the first word says what kind of event it is:

```
CRASH 3 4
ROBBERY 5000
CHASE VX-221 180
...
```

- `CRASH x y` - a crash at position (x, y);
- `ROBBERY amount` - how much money was taken;
- `CHASE plate speed` - the plate of the car being chased and its speed in km/h.

Every kind needs different data, so each event keeps only its own, in a union. Please write them by hand, so you get familiar with the syntax:

```c
enum kind { CRASH, ROBBERY, CHASE, KIND_COUNT };

struct event {
	enum kind kind;
	union {
		struct { int x, y; } pos;                     // CRASH
		int amount;                                   // ROBBERY
		struct { char plate[8]; int speed; } chase;   // CHASE
	} data;
};

const char *names[KIND_COUNT] = { "CRASH", "ROBBERY", "CHASE" };
```

Write a program that:

1. reads all the events from `radio.txt` into an array that grows with `realloc` (you don't know how many there are). Read the first word, turn it into an `enum kind` using `names`, then read the rest of the line depending on the kind;
2. prints every event;
3. counts the events of each kind in an array `int count[KIND_COUNT]`, **without** an `if` or `switch` on the kind;
4. prints the total money stolen and the fastest chase;
5. prints `sizeof(struct event)`.

```
9 events on the radio tonight:
  CRASH    at (3, 4)
  ROBBERY  $5000
  CHASE    VX-221, 180 km/h
  ROBBERY  $12500
  CRASH    at (1, 7)
  CHASE    NEON-7, 215 km/h
  ROBBERY  $800
  CRASH    at (3, 4)
  ROBBERY  $2200
CRASH: 3, ROBBERY: 4, CHASE: 2
Total stolen: $20500
Fastest chase: NEON-7 (215 km/h)
sizeof(struct event) = 16 bytes
```

Questions:

- Explain the 16 bytes. How many would it be with all the fields in the struct and no union? How much memory does the union save for one million events?
- Print `data.amount` of the first `CHASE` event. You get `841832534`. Where does this number come from? (Hint: print it in hex with `%x` and look at an ASCII table.)
- The radio gets a new kind of event: `ARREST name`. Which lines of your program have to change? Which ones don't, thanks to `KIND_COUNT` and `names`?

## 3b. Police radio v2 (Easy)

In exercise 3 you printed each event with an `if` or a `switch` on its kind. There is another way: since `kind` is a number from `0` to `KIND_COUNT - 1`, it can choose a **function** from an array.

Write one function for each kind:

```c
void print_crash(struct event *e);
void print_robbery(struct event *e);
void print_chase(struct event *e);
```

Each one prints only the data of its event, for example `at (3, 4)` or `$5000`.

Put them in an array of pointers to functions, in the same order as the `enum`:

```c
void (*print[KIND_COUNT])(struct event *) = { print_crash, print_robbery, print_chase };
```

Now change the printing loop from exercise 3 so it has **no** `if` and **no** `switch` on the kind: one call through `print` does the job. The output must be the same as before:

```
  CRASH    at (3, 4)
  ROBBERY  $5000
  CHASE    VX-221, 180 km/h
  ...
```

Questions:

- Swap `print_crash` and `print_robbery` in the array. What gets printed for a crash? Why does the compiler not complain?
- What do `print`, `print[1]` and `print[1](&e)` mean? Which one is a function, which one is a call?
- The radio gets `ARREST name`. Compare: how many places change with the `switch`, and how many with the array?

## 4. Contacts (Medium)

Every fixer in Vice Port has a phone book. `contacts.txt` has one contact per line, `name phone`:

```
Rico 555-0142
Mara 555-0199
MaximilianTheFixer 555-0666
...
```

Names can be short or very long, so each one gets exactly the memory it needs:

```c
struct contact {
	char *name;
	char phone[16];
};
```

Write a program that:

1. reads all the contacts into an array that grows with `realloc`. Read each name into a `char buf[64]`, then copy it into a block allocated with `malloc`, just big enough;
2. sorts the contacts by name with `qsort` and prints them;
3. reads names from the keyboard until `end` and searches each one with **your own** binary search (see the theory README). Count the steps: every name you compare with counts once;
4. frees everything.

Your search function:

```c
int find(struct contact *v, int n, const char *name, int *steps);
```

returns the position of the contact, or `-1` if it's not there, and puts the number of steps in `*steps`.

```
Loaded 10 contacts:
  Bruno                555-0123
  Duke                 555-0110
  Ivy                  555-0105
  Kiki                 555-0150
  Mara                 555-0199
  MaximilianTheFixer   555-0666
  Nina                 555-0177
  Otto                 555-0188
  Rico                 555-0142
  Zed                  555-0101
Search: Otto
  Otto: 555-0188 (2 steps)
Search: Kiki
  Kiki: 555-0150 (4 steps)
Search: Tony
  Tony: not found (4 steps)
Search: end
```

Questions:

- How many bytes do the 10 names take in total? How much would `char name[64]` use?
- What is the largest number of steps for these 10 contacts? For 1000? For 1000000?
- Search before `qsort`. Which names can you still find? Why?
- Who frees the names: is `free(v)` enough?

## 5. Save contacts (Hard)

Now the phone book goes into a binary file. Write **two** programs:

- `save.c` reads `contacts.txt` (like in exercise 4, no sorting needed) and writes `contacts.bin`;
- `load.c` reads `contacts.bin` and prints the contacts.

The file starts with the number of contacts, as an `int`.

**Part 1.** Save the array the way you did in lab 9:

```c
fwrite(&n, sizeof(int), 1, f);
fwrite(v, sizeof(struct contact), n, f);
```

and load it the same way with `fread`. Run `save`, then `load`. What happens?

Questions:

- Look at `contacts.bin` with `xxd`. Can you find any name in it? What is in its place?
- `contacts.bin` has 244 bytes. Explain the number.
- Make `save` load the file back and print the contacts right after saving, in the same run. Does it work now? Why?

**Part 2.** Save each contact as: the length of the name (`int`), the letters of the name (no `'\0'`), then the 16 bytes of the phone. `load.c` reads them back the same way, allocating each name.

```
$ ./save
Saved 10 contacts, 257 bytes
$ ./load
Loaded 10 contacts:
  Rico                 555-0142
  Mara                 555-0199
  Duke                 555-0110
  Nina                 555-0177
  Zed                  555-0101
  MaximilianTheFixer   555-0666
  Bruno                555-0123
  Kiki                 555-0150
  Otto                 555-0188
  Ivy                  555-0105
```

`ftell(f)` before closing the file tells you how many bytes you wrote.

Questions:

- Explain the 257 bytes.
- The file is bigger than in part 1. Why is that fine?
- Why do you need the length before the letters? Couldn't `load` just read until the next phone number?
