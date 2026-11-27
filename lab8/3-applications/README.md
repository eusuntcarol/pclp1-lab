# 3. Applications

## 1. Wanted level

You just robbed a bank. Police units are around you, and every unit that sees you adds a star to your wanted level. Drive until nobody sees you.

```c
#define NMAX 16
#define NUNITS 8
#define RADIUS 50
#define MAX_STARS 5

typedef struct {
	int x;
	int y;
} Position;

typedef struct {
	char callsign[NMAX];
	Position pos;
} Unit;
```

A unit sees you if the distance between you is at most `RADIUS`. Compare the **squared** distance with `RADIUS * RADIUS`, so you do not need `sqrt`. Your wanted level is the number of units that see you, but at most `MAX_STARS`.

Write these functions:

```c
int dist2(Position a, Position b);                          // squared distance
Position move(Position p, int dx, int dy);                  // returns the new position
int count_stars(Position me, const Unit *units, int n);
void report(Position me, const Unit *units, int n);         // prints one line, see below
```

`report` prints your position, the stars (`*` for each star, `.` for the rest, `MAX_STARS` characters in total) and the callsigns of the units that see you.

Read your position, the number of units, and every unit as `callsign x y`. Print the report. Then, as long as you have at least one star, read a move `dx dy`, move, and print the report again. A move of `0 0` means you stop the car: you are busted. If the stars drop to 0, you got away.

```
you: 0 0
units: 3
Adam-12 30 10
Lincoln-7 -20 -20
Chopper 0 45
(0, 0) ***.. Adam-12 Lincoln-7 Chopper
move: 40 0
(40, 0) *.... Adam-12
move: 30 -20
(70, -20) *.... Adam-12
move: 30 -30
(100, -50) .....
you lost them.
```

```
you: 0 0
units: 1
Chopper 0 10
(0, 0) *.... Chopper
move: 0 0
busted.
```

Questions:

- At `(70, -20)`, `Adam-12` still sees you. What is the squared distance? Would it see you if you compared with `<` instead of `<=`?
- `move` takes a `Position` by value, changes it, and returns it. Why does that work, while `pay_by_value` from the heist did not?
- `dist2` takes two `Position`s by value, but `count_stars` takes `const Unit *`. Why the difference? How many bytes does each call copy?

## 2. Street race leaderboard

Every lap of tonight's street race is recorded as `name time`, with the time in milliseconds. A racer drives several laps. The leaderboard shows each racer once, with the number of laps and their **best** lap, fastest first.

```c
#define NMAX 16
#define NRACERS 10

typedef struct {
	char name[NMAX];
	int best;     // ms
	int laps;
} Racer;

typedef struct {
	int min;
	int sec;
	int ms;
} Time;
```

Write these functions:

```c
Time to_time(int ms);                                     // 79950 -> 1 min, 19 s, 950 ms
int find(const Racer *racers, int n, const char *name);   // index, or -1
int cmp_best(const void *a, const void *b);               // for qsort
```

Read laps until you read `end`. For each lap, look the racer up with `find`. If they are new, add them to the array; if the array is full, print `grid is full` and skip the lap. Then count the lap and keep the best time. At the end, sort the racers with `qsort` and print the leaderboard, with the time as `m:ss.mmm` (`%d:%02d.%03d`).

```
> Rico 83412
> Mara 81007
> Rico 79950
> Duke 95000
> Mara 80500
> Rico 82000
> end

 pos  name      laps  best
  1.  Rico        3   1:19.950
  2.  Mara        2   1:20.500
  3.  Duke        1   1:35.000
```

Questions:

- `qsort` moves whole `Racer`s around in the array. How many bytes does it move each time it swaps two of them? (`sizeof`)
- `to_time` returns three values at once. How would you do it without a structure?
- `find` returns an index. Why not a `Racer` (a copy)? Could it return a `Racer *` instead? What would change in `main`?

Bonus: print the gap to the leader for everyone else, like `+0.550`.
