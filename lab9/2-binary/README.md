# 2. Binary files

## 3. Save game v2 (Easy)

Take your solution to exercise 1 and switch it to a binary file. Same `struct player`, same keyboard input, same output:

```
Name: Rico
Money: 2500
Wanted level: 3
Game saved.
Loaded: Rico, $2500, 3 stars
```

This time:

- the file is `save.bin`, opened with `"wb"` / `"rb"`;
- the whole struct is written with **one** `fwrite` and loaded with **one** `fread`.

Then look at what you wrote:

```
ls -l save.txt save.bin
xxd save.bin
```

```
00000000: 5269 636f 0000 0000 0000 0000 0000 0000  Rico............
00000010: 0000 0000 0000 0000 0000 0000 0000 0000  ................
00000020: c409 0000 0300 0000                      ........
```

Questions:

- `save.bin` has 40 bytes and `save.txt` only 12. Why is the binary one bigger here? Where do the 40 come from?
- Find `2500` and `3` in the hex dump. Why is `2500` written as `c4 09 00 00` and not `00 00 09 c4`?
- What is stored after `Rico` in the name? Is it always zero? (Hint: who wrote those bytes?)
- Open `save.bin` in the editor and change one letter of the name. Load it again. Now try to change the money the same way.

## 4. Garage (Medium)

```c
struct car {
	char model[16];
	int price;
	int top_speed;
};
```

Write **two** programs.

**`garage_write.c`** has the cars written directly in the code:

```c
struct car cars[] = {
	{"Vortex", 95000, 240},
	{"Neon GT", 105000, 230},
	{"Sandstorm", 45000, 210},
	{"Razorback", 70000, 220},
	{"Scooter", 5000, 90},
};
```

and saves them to `garage.bin`: first the number of cars (an `int`), then the whole array with **one** `fwrite`.

```
Saved 5 cars to garage.bin
```

**`garage_read.c`** knows nothing about these cars. It reads the count, then all the cars with **one** `fread` (into an array of `NMAX` elements), lists them and finds the most expensive one.

```
5 cars in the garage:
  Vortex     $ 95000  240 km/h
  Neon GT    $105000  230 km/h
  Sandstorm  $ 45000  210 km/h
  Razorback  $ 70000  220 km/h
  Scooter    $  5000   90 km/h
Most expensive: Neon GT ($105000)
```

Questions:

- Before running `ls -l garage.bin`, compute its size on paper. Were you right?
- In `xxd garage.bin`, where does the first car start? And the second one?
- What happens if the count at the beginning of the file is bigger than `NMAX`? Protect `garage_read.c` from it.

Bonus: add a car in `garage_write.c`, run only the writer, then only the reader. The reader didn't change. Why does it still work?

## 5. Phone inbox (Medium)

Your in-game phone saves every message in `inbox.bin`. A message can be one of three things, so it is stored as a **tagged union**: a tag that says what it is, plus a union that holds the data.

```c
enum msg_type { MONEY, WAYPOINT, TEXT };

struct message {
	enum msg_type type;
	union {
		int amount;                    /* MONEY    */
		struct { int x, y; } waypoint; /* WAYPOINT */
		char text[24];                 /* TEXT     */
	} data;
};
```

`inbox.bin` holds only `struct message` records, one after another.

Write a program that prints `sizeof(struct message)`, then reads the messages **one at a time** until `fread` can't read a full one, and prints each one according to its `type`:

```
sizeof(struct message) = 28
1. Text: Job tonight. Be ready.
2. Waypoint set at (120, -45)
3. Money received: $5000
4. Text: Cops at the docks!
5. Money received: $12500
6. Waypoint set at (-300, 88)
```

Questions:

- The union has an `int` (4 bytes), two `int`s (8) and 24 `char`s. Why is the whole struct 28 bytes and not 4 + 4 + 8 + 24 = 40? Draw the memory of one message, byte by byte.
- `ls -l inbox.bin` says 168. How many messages is that?
- For message 1 (a text), print `data.amount` anyway. You get a number. Where does it come from? (Hint: `xxd inbox.bin`, and the `'J'` in `Job` is `0x4a`.)
- What would go wrong if the file had no `type` and you only had the union?

Bonus: add a new text message at the end of `inbox.bin` (mode `"ab"`), then run your reader again.

## 6. Save slots (Medium)

`slots.bin` holds the save slots of another player. It contains only records of this type, one after another, **with no count at the beginning**:

```c
struct slot {
	char name[16];
	int money;
	int wanted_level;
};
```

Write a program that:

1. finds out how many slots the file has, using `fseek` and `ftell`;
2. lists them, reading **one slot at a time** (no array);
3. reads a slot number `k` and a new amount of money;
4. changes the money of slot `k` **directly in the file**: open it with `"r+b"`, jump to slot `k`, read it, change it, go back, write it. Don't rewrite the whole file;
5. lists the slots again.

```
slots.bin: 120 bytes, 5 slots
  [0] Rico     $  2500  3 stars
  [1] Mara     $ 18000  0 stars
  [2] Duke     $   750  5 stars
  [3] Nina     $ 42000  1 stars
  [4] Zed      $  9100  2 stars
Slot: 3
New money: 999999
Done.
  [0] Rico     $  2500  3 stars
  [1] Mara     $ 18000  0 stars
  [2] Duke     $   750  5 stars
  [3] Nina     $999999  1 stars
  [4] Zed      $  9100  2 stars
```

For a slot that doesn't exist, print `No such slot.` and stop.

Keep a copy of the original `slots.bin`: your program changes it.

Questions:

- At which byte does slot `k` start?
- Remove the second `fseek` (the one before `fwrite`). Which slot gets changed now?
- Why would this exercise be hard with a text file, where `2500` and `999999` don't have the same length?
