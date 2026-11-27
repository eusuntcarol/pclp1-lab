# 2. Unions and enums

## 1. Weapon wheel

Hold the button, scroll, pick a weapon.

```c
enum weapon { FISTS, KNIFE, PISTOL, SHOTGUN, RPG, WEAPON_COUNT };
```

Write `const char *weapon_name(enum weapon w)`, which returns the name of a weapon with a `switch`. Keep the damage of each weapon in an array indexed by the enum:

```c
int damage[WEAPON_COUNT] = { 5, 15, 40, 90, 200 };
```

You start with `FISTS`. Read scroll steps (any integer, positive or negative) until you read 0. After each step, move on the wheel and print the selected weapon. The wheel wraps around: after `RPG` comes `FISTS`, before `FISTS` comes `RPG`.

```
[FISTS] damage 5
scroll: 1
[KNIFE] damage 15
scroll: 3
[RPG] damage 200
scroll: 1
[FISTS] damage 5
scroll: -1
[RPG] damage 200
scroll: -7
[PISTOL] damage 40
scroll: 0
```

To wrap around, compute with an `int`, not with the enum: `int next = ((int)w + step) % WEAPON_COUNT;`, and if `next` is negative, add `WEAPON_COUNT`.

Questions:

- What values do `FISTS`, `RPG` and `WEAPON_COUNT` have? Print them with `%d`.
- Add a `GRENADE` weapon right before `WEAPON_COUNT`. What else do you have to change in your program? What did you **not** have to change, thanks to `WEAPON_COUNT`?
- Remove the `default` from your `switch` (if you have one) and one `case`. What does the compiler say?
- Why is `-7 % 5` equal to `-2` in C, and not `3`?

## 2. Money cheat

The game keeps your money in the save file as an `unsigned int`. You have a hex editor, which changes the file **one byte at a time**. Let's see what one byte does to your money.

```c
typedef union {
	unsigned int money;
	unsigned char bytes[4];
} Save;
```

1. Print `sizeof(Save)`. Print, with `%p`, the addresses of `s`, `s.money`, `s.bytes[0]`, `s.bytes[1]`, `s.bytes[2]` and `s.bytes[3]`. (The addresses change from run to run, so they are not in the example output below.)
2. Set `s.money = 1500;`. Print every byte, in hex (`%02X`) and in decimal.
3. **Draw the memory of `s`**, as a comment in your `main.c`. Fill in this template with the addresses you printed and the values of the bytes:

   ```
   address:    ......   ......   ......   ......
   s.money:  [ 1500                              ]
   s.bytes:    [0]      [1]      [2]      [3]
   value:      ..       ..       ..       ..
   ```

4. The cheat: set `s.bytes[2] = 1;` and print `s.money`. Then set `s.bytes[3] = 0x7F;` and print `s.money` again.
5. Do the same with a **structure** with the same two fields: set `money = 1500`, `bytes[2] = 1`, and print `sizeof` and `money`.

```
sizeof(Save) = 4
money = 1500
bytes[0] = DC (220)
bytes[1] = 05 (5)
bytes[2] = 00 (0)
bytes[3] = 00 (0)
after bytes[2] = 1: money = 67036
after bytes[3] = 0x7F: money = 2130773468
struct: sizeof = 8, money = 1500
```

Questions:

- 1500 is `0x000005DC`. Why is `DC` in `bytes[0]` and not in `bytes[3]`?
- Why did `money` grow by exactly 65536 when you set `bytes[2]` to 1? Which byte would you change to add exactly 256? And to add 16777216?
- Why does the cheat work with the union, but not with the structure? Draw the memory of the structure too.
- The hex editor can only set whole bytes. What is the most money you can get, and which bytes do you set for it?

## 3. Phone

Your in-game phone gets three kinds of messages: a text, a money transfer, and a waypoint on the map. One `Message` type has to hold any of them.

```c
#define NMAX 16
#define NMSG 10

enum msg_type { MSG_TEXT, MSG_MONEY, MSG_WAYPOINT };

typedef struct {
	int x;
	int y;
} Position;

typedef struct {
	enum msg_type type;          // which field of data is valid
	union {
		char text[NMAX];         // MSG_TEXT
		int money;               // MSG_MONEY
		Position waypoint;       // MSG_WAYPOINT
	} data;
} Message;
```

Read messages into `Message inbox[NMSG] = { 0 };` until you read `end`. Each line starts with the kind of message (compare it with `strcmp`):

- `text docks`: a text of one word;
- `money 5000`: a money transfer;
- `waypoint 120 -45`: a waypoint.

Set `type` and fill **only** the matching field of `data`. On any other word, print `unknown message` and read the next one.

Then write:

```c
void print_message(const Message *m);
```

It **must** choose what to read from the union with a `switch` on `m->type`: for `MSG_TEXT` it reads `data.text`, for `MSG_MONEY` it reads `data.money`, for `MSG_WAYPOINT` it reads `data.waypoint`, and never anything else. Print the inbox with it.

At the end, print `sizeof(Message)` and `sizeof(inbox[0].data)`. Then break the rule on purpose: read the first message (a text) as `money` (in decimal and with `%08X`) and as `waypoint`.

```
> text docks
> money 5000
> waypoint 120 -45
> selfie
unknown message
> end

inbox:
[1] TEXT      docks
[2] MONEY     $5000
[3] WAYPOINT  (120, -45)

sizeof(Message) = 20, sizeof(data) = 16
message 1 read as money: 1801678692 (0x6B636F64)
message 1 read as waypoint: (1801678692, 115)
```

Questions:

- **Draw the memory of `data`** for the first message, byte by byte, as a comment: the 16 bytes of `text`, and on top of them which bytes `money`, `waypoint.x` and `waypoint.y` cover. Use the ASCII table from lab 7.
- Using your drawing, explain `0x6B636F64` and `115`. Why are the letters of `"dock"` "reversed" in the hex number?
- Why is `sizeof(data)` 16 and not 16 + 4 + 8? What would `sizeof(Message)` be with a `struct` instead of a `union`?
- Why do we need the `type` field at all? Could `print_message` find out by itself which kind of message it got?
- The waypoint `y` read from the text is 115, not garbage. Which line of the program made sure of that?

## 4. Memory budget

The city needs a crowd: `NCROWD` NPCs walking around (`#define NCROWD 1000`), and every byte counts on the console. Before you optimize, you have to know how big things are.

```c
enum vehicle_type { CAR, BOAT, HELI };

typedef struct {
	char alive;
	double x;
	char armed;
	int health;
	char mood;
} NPC;

typedef union {
	char plate[10];
	int id;
	double fuel;
} Tag;

typedef struct {
	enum vehicle_type type;
	Tag tag;
} Vehicle;
```

1. **Before you run anything**, predict the values below with the rules from the README and write your predictions as a comment in `main.c`. Draw the memory of `NPC` byte by byte, with the padding.
2. Then print them:
   - `sizeof(NPC)`, and the offset of every field of `NPC`, with `offsetof` from `stddef.h`;
   - `sizeof(Tag)`;
   - `sizeof(Vehicle)` and the offset of `tag`;
   - `sizeof(crowd)` for `NPC crowd[NCROWD];`, and `sizeof(NPC *)`;
   - `sizeof(crowd)` inside a function `void spawn(NPC crowd[])`, called with your array.
3. Write `SlimNPC`: the same fields, in an order that wastes as little memory as possible. Print its `sizeof` and how many bytes the whole crowd saves.

Print `sizeof` with `%zu`.

```
sizeof(NPC)     = 32
offsets: alive 0, x 8, armed 16, health 20, mood 24
sizeof(Tag)     = 16
sizeof(Vehicle) = 24, tag at offset 8
sizeof(crowd)   = 32000
sizeof(NPC *)   = 8
sizeof(crowd) in spawn = 8
sizeof(SlimNPC) = 16
saved for 1000 NPCs: 16000 bytes
```

Questions:

- How many of your predictions were right? For each wrong one, which rule did you miss?
- `NPC` has 1 + 8 + 1 + 4 + 1 = 15 bytes of data. Where are the other 17?
- `Tag`'s largest field has 10 bytes. Why is `sizeof(Tag)` 16? Why does `tag` start at offset 8 in `Vehicle`, and not at 4?
- What does the compiler say about `sizeof` in `spawn`? Why is the answer 8 there and 32000 in `main`?
- Is there an order of the fields that makes `NPC` smaller than 16? Why not?
