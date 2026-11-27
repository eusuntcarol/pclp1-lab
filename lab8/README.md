# Lab 8: Structures, unions, enums

Welcome to Vice Port. Every exercise in this lab takes place in an open-world crime city: players, cars, heists, cops, weapon wheels and phone messages. The C underneath is serious, though: you will group data in **structures**, save memory with **unions**, name things with **enums**, and you will see exactly where every byte lives.

Compile everything with:

```
gcc -Wall -Wextra -g -fsanitize=address main.c -o main
```

There is no starting code, except for the bug hunt. For each exercise, create a directory named after it, with a `main.c` inside (e.g. `1-structs/2-garage/main.c`). Write the answers to the questions as comments at the end of the file.

Sections:

1. [1-structs](1-structs/README.md): character select, the garage, the heist payout, bug hunt
2. [2-unions-enums](2-unions-enums/README.md): the weapon wheel, the money cheat, the phone, the memory budget
3. [3-applications](3-applications/README.md): the wanted level, street race leaderboard

Rules from previous labs still apply: no variable array sizes (`#define NMAX`), initialize pointers when you declare them, check what `malloc` returns, `free` what you allocate.

---

## 1. Structures

A structure groups several variables, possibly of **different types**, under one name. An array holds many values of the same type; a structure holds a few values of different types.

```c
struct player {
	char name[16];
	int health;
	int money;
};
```

`name`, `health` and `money` are the **fields** (members) of the structure. This only describes a type; no memory is allocated yet. Variables:

```c
struct player a = { "Rico", 100, 500 };   // fields in order
struct player b;                          // uninitialized, like any local
struct player crew[4];                    // array of structures
```

Fields are accessed with `.`:

```c
b.health = 100;
strcpy(b.name, "Mara");
crew[0].money = 50;
```

## 2. `typedef`

Writing `struct player` everywhere is long. `typedef` gives a type a new name:

```c
typedef struct player Player;

Player a, b;          // same as: struct player a, b;
```

It is usually written together with the definition:

```c
typedef struct player {
	char name[16];
	int health;
	int money;
} Player;             // both "struct player" and "Player" work
```

Watch what the name after `}` means. It depends on whether `typedef` is in front:

| code | what `X` is | `X a;` | `struct X a;` |
|---|---|---|---|
| `struct X { ... };` | a struct tag | no | yes |
| `typedef struct { ... } X;` | a type | yes | no |
| `typedef struct X { ... } X;` | both | yes | yes |
| `struct { ... } X;` | **a variable**, not a type | no | no |

In this lab we use `typedef struct { ... } Name;`.

## 3. Pointers to structures

With a pointer, you reach a field with `->`:

```c
Player *p = &a;

(*p).health = 70;     // dereference, then take the field
p->health = 70;       // exactly the same, easier to write
```

`*p.health` is wrong: `.` binds stronger than `*`, so it means `*(p.health)`.

A pointer to a structure is just a pointer: it must point somewhere valid before you use `->`.

```c
Player *p = malloc(sizeof(*p));   // sizeof(Player), not sizeof(p)!
if (p == NULL)
	return 1;
p->health = 100;
free(p);
```

## 4. Structures and functions

A structure is passed to a function **by value**, like an `int`: the function gets a copy of all its bytes.

```c
void heal_wrong(Player p) { p.health = 100; }   // changes the copy
void heal(Player *p)      { p->health = 100; }  // changes the original
```

A function can also **return** a structure. This is a way to return several values at once:

```c
Player make_player(const char *name)
{
	Player p = { "", 100, 0 };

	strcpy(p.name, name);
	return p;                     // fine: the whole struct is copied out
}
```

Returning a local structure is fine (it is copied). Returning a **pointer** to a local is not (lab 6).

When a function only reads a large structure, pass `const Player *`: no copy, and the compiler stops you from modifying it.

## 5. Copying structures

Assignment copies a structure byte by byte:

```c
Player b = a;     // b gets a copy of every field, including the name array
```

Arrays inside the structure are copied too (you cannot do that with arrays alone). But a **pointer** field is copied as an address: both structures now point to the same memory.

```c
typedef struct {
	char *plate;
	int price;
} Car;

Car a = { strdup("LS-1337"), 50000 };   // strdup = malloc + strcpy
Car b = a;                              // b.plate == a.plate
b.plate[0] = 'X';                       // a.plate is now "XS-1337" too
```

```
a: | plate: 0x5010 | price: 50000 |          heap 0x5010: "XS-1337"
b: | plate: 0x5010 | price: 50000 |   ------^
```

This is a **shallow copy**. If you then `free(a.plate)` and `free(b.plate)`, you free the same memory twice. A **deep copy** gives the copy its own memory:

```c
Car b = a;
b.plate = strdup(a.plate);   // now each car owns its own plate
```

You cannot compare structures with `==`. Compare them field by field.

## 6. Structures in memory

Fields are stored **in the order you declare them**. The compiler may add unused bytes (**padding**) between them, so that every field starts at an address that is a multiple of its size (an `int` at a multiple of 4).

```c
struct A { char c; int x; char d; };   // sizeof = 12
struct B { int x; char c; char d; };   // sizeof = 8
```

```
struct A:  | c | . | . | . | x | x | x | x | d | . | . | . |
offset:      0   1   2   3   4   5   6   7   8   9  10  11

struct B:  | x | x | x | x | c | d | . | . |
offset:      0   1   2   3   4   5   6   7
```

(`.` is padding.) The same fields, in another order, take less memory. `sizeof` of a structure is **at least** the sum of its fields, never assume it is equal.

### Predicting `sizeof`

On 64-bit Linux, every basic type has to start at an offset that is a multiple of its own size: `char` anywhere, `int` at a multiple of 4, `double` and pointers at a multiple of 8. To compute `sizeof` of a structure by hand:

1. Place the fields one after the other, in order. Before each field, skip bytes until its offset is a multiple of its size.
2. At the end, add padding until the total is a multiple of the **largest** field size. That way, in an array, the next element is aligned too.

For `struct A`: `c` at 0, `x` at 4 (skip 1, 2, 3), `d` at 8. That is 9 bytes, rounded up to a multiple of 4: **12**.

For a union: take its largest field, then round up to a multiple of the largest field size. `union { char s[10]; double d; }` is 10 rounded up to a multiple of 8: **16**.

`offsetof(type, field)`, from `stddef.h`, tells you where a field starts:

```c
printf("%zu\n", offsetof(struct A, x));   // 4
```

`sizeof` is computed by the compiler, from the type alone. Two traps from earlier labs, which still apply:

- `sizeof(p)` for a pointer is 8, whatever it points to. `malloc(sizeof(p))` is a bug; `malloc(sizeof(*p))` is right.
- An array passed to a function becomes a pointer: inside the function, `sizeof` of it is 8.

## 7. Unions

A union looks like a structure, but **all its fields start at the same address**. They share the same bytes, so only one of them holds a meaningful value at a time.

```c
typedef union {
	unsigned int money;        // 4 bytes
	unsigned char bytes[4];    // the same 4 bytes, one at a time
} Save;
```

- `sizeof` of a union is the size of its **largest** field (plus padding, if needed).
- Writing one field overwrites the others.
- `&s.money` and `&s.bytes[0]` are the same address.

Compare the same two fields in a structure and in a union:

```
struct { unsigned int money; unsigned char bytes[4]; }    sizeof = 8

offset:  0    1    2    3    4    5    6    7
       [      money        ][b[0] b[1] b[2] b[3]]     two separate zones


union { unsigned int money; unsigned char bytes[4]; }     sizeof = 4

offset:  0    1    2    3
       [      money        ]
       [b[0] b[1] b[2] b[3]]                           one zone, two views
```

### What the bytes look like

```c
Save s;
s.money = 0x11223344;
```

```
address:      &s+0   &s+1   &s+2   &s+3
s.money:    [ 0x11223344                 ]
s.bytes:      [0]    [1]    [2]    [3]
value:        44     33     22     11
```

The bytes look reversed. Your computer (x86, ARM) is **little-endian**: the least significant byte of a number is stored first, at the lowest address. Read the number from right to left: `11 22 33 44`.

Now the other direction: change one byte, and the number changes.

```c
s.bytes[3] = 0x00;        // money is now 0x00223344
```

### Read what you wrote

If you write `s.money` and then read `s.bytes`, you see its bytes: that is on purpose, and it is how you inspect memory. If you write one field and read an unrelated one (say, a `float` and an `int`), you get the same bits interpreted as another type: usually garbage. **The union does not remember which field you wrote last.** You have to keep track of it yourself.

Unions can contain structures and structures can contain unions.

## 8. Enums

An `enum` gives names to a set of integer constants:

```c
enum weapon { FISTS, KNIFE, PISTOL, WEAPON_COUNT };
//              0      1      2         3
```

- Values start at 0 and grow by 1. You can set them: `enum { LOW = 1, HIGH = 10 };`.
- An enum value is an `int`: you can print it with `%d` and use it as an array index.
- A last constant like `WEAPON_COUNT` is a common trick: it is automatically the number of values before it.

```c
int damage[WEAPON_COUNT] = { 5, 15, 40 };
printf("%d\n", damage[PISTOL]);   // 40
```

Enums are perfect for `switch`:

```c
switch (w) {
case FISTS:  printf("punch\n"); break;
case KNIFE:  printf("stab\n");  break;
default:     printf("bang\n");
}
```

With `-Wall`, if you `switch` on an enum, forget a case, and have no `default`, the compiler warns you.

## 9. Tagged unions

The usual way to use a union: put it in a structure, next to an enum that says **which field is valid**.

```c
enum shape_type { CIRCLE, RECTANGLE };

typedef struct {
	enum shape_type type;          // the tag
	union {
		int radius;                    // valid if type == CIRCLE
		struct { int w, h; } rect;     // valid if type == RECTANGLE
	} data;
} Shape;
```

```
Shape:   | type | data                |
              4   [ radius |         ]
                  [ rect.w | rect.h  ]     sizeof(Shape) = 4 + 8 = 12
```

Every function that reads a `Shape` first checks `type`, then reads the matching field. You get one type that can hold different kinds of values, and it takes only as much memory as the largest one.

---

## Demos

Small programs in [demos/](demos/), one idea each. Compile and run them, then change them.

| demo | shows |
|---|---|
| `1-struct.c` | a structure, its fields, copying it, its `sizeof` |
| `2-arrow.c` | a pointer to a structure, `->`, changing the original from a function |
| `3-shallow-copy.c` | copying a structure copies the pointer, not the string |
| `4-union.c` | the fields of a union have the same address; the bytes of an `int` |
| `5-enum.c` | enum values are integers; `switch` on an enum |
| `6-sizeof.c` | the same fields in another order: different `sizeof`, different offsets |
