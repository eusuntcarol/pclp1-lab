# 1. Structures

## 1. Character select (write and observe)

Write a program that does the following, step by step.

1. Define the type:

   ```c
   #define NMAX 16

   typedef struct {
   	char name[NMAX];
   	int health;
   	int armor;
   	int money;
   } Player;
   ```

   Declare `Player p1 = { "Rico", 100, 50, 500 };` and print all its fields.
2. Print `sizeof(Player)`.
3. Declare `Player p2 = p1;`. Change `p2.name` to `"Mara"` (with `strcpy`) and `p2.money` to 0. Print the name and money of both players.
4. Declare `Player *p = &p1;`. Do `p->health -= 30;`. Print `p1.health` and `(*p).health`.
5. Print, with `%p`, the addresses of `p1`, `p1.name`, `p1.health`, `p1.armor` and `p1.money`. Cast each one to `(void *)`.
6. Define the two structures below and print their `sizeof`:

   ```c
   struct A { char c; int x; char d; };
   struct B { int x; char c; char d; };
   ```

Questions:

- In step 3, `p2 = p1` copied the name. Why did changing `p2.name` not change `p1.name`?
- How many bytes are between `p1.name` and `p1.health`? Between `p1.health` and `p1.armor`? Does that match `sizeof(Player)`?
- Why do `struct A` and `struct B` have different sizes, with the same fields? Draw the memory of both, byte by byte, with the padding (like in the README).
- What does `*p.health` mean, and why does it not compile?

## 2. The garage

You have a garage full of stolen cars, and some cash. Which car should you take tonight?

```c
typedef struct {
	char model[NMAX];
	int top_speed;    // km/h
	int price;        // $
} Car;
```

Read `n` (at most `NCARS`, `#define NCARS 10`), then `n` cars as `model top_speed price`, then your money. Print:

- the cheapest car and the fastest car;
- every car you can afford (price at most your money);
- the fastest car among the ones you can afford, or `nothing. walk.` if there is none.

```
cars: 5
Bolt 290 105000
Scooty 80 4000
Taxi 160 18000
Hearse 140 30000
Rocket 320 250000
money: 40000

cheapest: Scooty ($4000)
fastest:  Rocket (320 km/h)

you can afford:
  Scooty    80 km/h  $4000
  Taxi     160 km/h  $18000
  Hearse   140 km/h  $30000

best ride: Taxi
```

To print aligned columns: `printf("  %-8s %3d km/h  $%d\n", ...)`. `%-8s` pads the string to 8 characters, on the right.

Questions:

- You could keep three separate arrays: `models`, `speeds`, `prices`. What would be harder with three arrays than with one array of `Car`? Think about swapping two cars.
- Your loop to find the cheapest car: does it keep the car (a `Car`) or its index (an `int`)? Which one is cheaper to copy?

## 3. Heist payout

The heist went well. Now the crew wants their money.

```c
typedef struct {
	char name[NMAX];
	int cut;       // percent of the loot
	int wallet;    // $
} Member;
```

Write these functions:

```c
Member make_member(const char *name, int cut);     // returns a member with an empty wallet
void pay_by_value(Member m, int amount);           // adds amount / 100 * cut to the wallet
void pay(Member *m, int amount);                   // the same, but through a pointer
int total_cut(const Member *crew, int n);          // the sum of all cuts
```

In `main`, read a crew of `NCREW` members (`#define NCREW 3`) as `name cut`, and build each one with `make_member`. If the cuts do not add up to 100, the heist is off. Otherwise read the loot, pay everyone with `pay_by_value` and print the crew, then pay everyone with `pay` and print the crew again. The dollars lost to integer division go to the first member.

```
member 1 (name cut): Boss 50
member 2 (name cut): Driver 30
member 3 (name cut): Hacker 20
loot: 999950

after pay_by_value:
  Boss      50%  $0
  Driver    30%  $0
  Hacker    20%  $0

after pay:
  Boss      50%  $499950
  Driver    30%  $299970
  Hacker    20%  $199980

leftover $50 goes to Boss
```

```
member 1 (name cut): Boss 50
member 2 (name cut): Driver 30
member 3 (name cut): Hacker 30
cuts add up to 110%. the crew argues, no heist.
```

Questions:

- Why did `pay_by_value` not pay anyone? Where did the money go?
- `make_member` returns a local variable. Why is that fine here, but returning `&m` would not be?
- Why does `total_cut` take `const Member *` and not `Member *`?
- The formula is `amount / 100 * cut`, not `amount * cut / 100`. Try the second one with a loot of `50000000`. What happens, and why?

## 4. Bug hunt: the chop shop

[4-bug-hunt/main.c](4-bug-hunt/main.c) takes a stolen car, makes a clone of it with a fake plate, repaints the clone (which makes it lose 20% of its value), prints both cars and frees everything. It has **5 bugs**.

The correct output is:

```
original: LS-1337 | red | $50000
clone:    VC-0420 | black | $40000
```

Find them with the compiler warnings, the address sanitizer, and by reading the code: not all of them are caught by a tool. Some bugs only show up after you fix others.

Questions:

- For every bug: which tool found it (compiler, sanitizer, you)?
- One of the bugs makes both cars share the same plate. Which kind of copy was that, and what does the sanitizer say at the end of the program?
