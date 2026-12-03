# Lab 9 - Files

Until now, everything your programs knew disappeared when they ended. Files fix that: a save game, a high score table, a log. Today you will work with both kinds of files C knows about: **text** and **binary**.

## 1. Streams

In C you never touch a file directly. You work with a **stream**, a `FILE *` returned by `fopen`. `FILE` is a structure from `<stdio.h>` that remembers which file it is, where you are inside it, and a buffer (more on that in section 7).

Three streams are already open when your program starts:

| Stream   | What it is      | You already used it as            |
|----------|-----------------|-----------------------------------|
| `stdin`  | the keyboard    | `scanf("%d", &x)`                 |
| `stdout` | the screen      | `printf("hi\n")`                  |
| `stderr` | the screen, for errors | (new) `fprintf(stderr, ...)` |

`printf(...)` is exactly `fprintf(stdout, ...)`, and `scanf(...)` is exactly `fscanf(stdin, ...)`. The file functions are the ones you already know, with one extra argument: **which stream**.

Every file follows the same four steps:

```c
FILE *f;                       // 1. a stream variable
f = fopen("save.txt", "w");    // 2. open
fprintf(f, "%d\n", money);     // 3. read / write
fclose(f);                     // 4. close
```

## 2. Opening and closing

```c
FILE *fopen(const char *filename, const char *mode);
int fclose(FILE *f);
```

| Mode  | Does                                   | If the file exists     | If it does not exist |
|-------|----------------------------------------|------------------------|----------------------|
| `"r"` | read                                   | starts at the beginning | **fails** (`NULL`)  |
| `"w"` | write                                  | **erases it**          | creates it           |
| `"a"` | append (write at the end)              | keeps it, writes after | creates it           |
| `"r+"`| read and write                         | keeps it               | fails                |
| `"w+"`| read and write                         | erases it              | creates it           |
| `"a+"`| read anywhere, write at the end        | keeps it               | creates it           |

Add `b` for a binary file: `"rb"`, `"wb"`, `"r+b"`. (`t` means text, and it is the default, so `"r"` and `"rt"` are the same.)

**`fopen` can fail.** Wrong name, wrong folder, no permission. Then it returns `NULL`, and using a `NULL` stream crashes the program. Always check:

```c
FILE *f = fopen("save.txt", "r");

if (f == NULL) {
	perror("save.txt");   // prints: save.txt: No such file or directory
	return 1;
}
```

`perror` writes to `stderr` and adds the reason. You can also write the message yourself with `fprintf(stderr, ...)`.

**Close what you open.** `fclose` writes whatever is still in the buffer to disk and frees the stream. A file you forget to close may end up incomplete.

> **Where is the file?** A name like `"save.txt"` is relative to the folder you **run** the program from, not the folder where the `.c` file is.

## 3. Text files

A text file is made of characters, split into lines by `'\n'`. You can open it in any editor. Numbers are stored as digits: `542` takes 3 bytes, `'5' '4' '2'`.

### Formatted: `fprintf` / `fscanf`

```c
fprintf(f, "%s %d\n", name, score);
fscanf(f, "%s %d", name, &score);
```

Same as `printf` / `scanf`, the stream comes first.

### Line by line: `fgets` / `fputs`

```c
char line[100];
fgets(line, sizeof(line), f);   // reads at most 99 chars, stops after '\n'
fputs(line, out);
```

`fgets` **keeps the `'\n'`** in the string (see `demos/04-fgets.c`). It returns `NULL` when there is nothing left to read.

### Character by character: `fgetc` / `fputc`

```c
int c = fgetc(f);   // next character, or EOF at the end
fputc(c, out);
```

`c` is an `int`, not a `char`, because `EOF` (usually `-1`) must be different from every real character.

### Reading until the end

You often don't know how many values a file has. Use the **return value of the read**:

```c
while (fscanf(f, "%d", &x) == 1)       // 1 = how many values I asked for
	sum += x;

while (fgets(line, sizeof(line), f) != NULL)
	...

while ((c = fgetc(f)) != EOF)
	...
```

**Do not write `while (!feof(f))`.** `feof` only becomes true *after* a read has already failed. So the loop runs once more than it should, and the last value gets used twice:

```c
while (!feof(f)) {          // WRONG
	fscanf(f, "%d", &x);    // the last call fails, x keeps its old value
	sum += x;               // ... and the last number is added twice
}
```

## 4. Binary files

A binary file stores bytes **exactly as they are in memory**. No conversion, no spaces, no newlines. An `int` always takes `sizeof(int)` bytes (4), whether it is `3` or `2000000000`.

```c
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *f);
size_t fread(void *ptr, size_t size, size_t count, FILE *f);
```

Read it as: "from address `ptr`, write `count` things of `size` bytes each". Both return how many things they actually wrote / read.

```c
int n = 3;
int v[3] = {1, 2, 3};

fwrite(&n, sizeof(int), 1, f);   // one int
fwrite(v, sizeof(int), n, f);    // a whole array in one call
```

A struct is just a block of bytes, so it works the same way:

```c
struct player p;
fwrite(&p, sizeof(struct player), 1, f);
fread(&p, sizeof(struct player), 1, f);
```

### Looking inside

A binary file looks like garbage in a text editor. Use a hex viewer:

```
$ xxd numbers.bin
00000000: 0300 0000 0100 0000 0200 0000 0300 0000  ................
```

(No `xxd`? `od -A d -t x1 numbers.bin` shows the same bytes.)

Each pair of hex digits is one byte, 4 bytes make an `int`: `03 00 00 00` is the number `3`. The **smallest** byte comes first. That is **little-endian** (x86 and most ARM machines), the same thing you saw with unions in lab 8. A file written on a little-endian machine and read on a big-endian one gives wrong numbers.

### Unions, again

A union is like a struct, except **all members start at the same address**. It is as big as its biggest member, and only one member makes sense at a time.

```c
struct s { int a; char c[4]; };   // 8 bytes: a, then c
| a | a | a | a | c | c | c | c |

union u { int a; char c[4]; };    // 4 bytes: a and c overlap
| a | a | a | a |
| c | c | c | c |
```

That's why a union is a nice way to look at the bytes of an `int`, the same bytes `fwrite` puts in a file (`demos/11-union-bytes.c`):

```c
union number { int value; unsigned char bytes[4]; };
union number n;
n.value = 2500;   // bytes: c4 09 00 00
```

The union itself doesn't remember which member you wrote last. So when a record can hold different kinds of data, you keep a **tag** next to it, usually an `enum`. This is a **tagged union**:

```c
enum kind { INT, TEXT };

struct value {
	enum kind kind;      // which member is valid
	union {
		int number;
		char text[8];
	} data;
};

if (v.kind == INT)
	printf("%d\n", v.data.number);
else
	printf("%s\n", v.data.text);
```

Every `struct value` has the same size, whatever it holds, so an array of them goes into a binary file with one `fwrite` (exercise 5).

### Text or binary?

|                        | Text                     | Binary                         |
|------------------------|--------------------------|--------------------------------|
| Open with an editor    | yes                      | no                             |
| Size of an `int`       | depends on the digits    | always `sizeof(int)`           |
| Functions              | `fprintf`, `fscanf`, `fgets`, `fgetc` | `fwrite`, `fread` |
| Jump to the k-th record | no, lines have different lengths | yes, `k * sizeof(record)` |
| Portable between machines | yes                   | only with the same layout and endianness |

## 5. Moving inside a file

The stream remembers a **position**: where the next read or write happens. Every read or write moves it forward.

```c
int fseek(FILE *f, long offset, int whence);
long ftell(FILE *f);
void rewind(FILE *f);
```

| `whence`   | `offset` is counted from |
|------------|--------------------------|
| `SEEK_SET` | the beginning            |
| `SEEK_CUR` | the current position     |
| `SEEK_END` | the end                  |

```c
fseek(f, 0, SEEK_END);       // go to the end
long size = ftell(f);        // position = number of bytes before it = file size
rewind(f);                   // back to the beginning, same as fseek(f, 0, SEEK_SET)

fseek(f, k * sizeof(struct player), SEEK_SET);   // jump to the k-th record
```

`ftell` gives a byte count only for files opened in **binary** mode. Use `"rb"` when you want the size.

`fgetpos` / `fsetpos` do the same job as `ftell` / `fseek`: save a position in an `fpos_t` and come back to it later.

**Switching between reading and writing** on the same stream (`"r+"`, `"w+"`, `"a+"`) needs an `fseek` in between, even `fseek(f, 0, SEEK_CUR)`:

```c
fread(&p, sizeof(p), 1, f);               // read a record
p.money = 999999;
fseek(f, -(long)sizeof(p), SEEK_CUR);     // go back to its start
fwrite(&p, sizeof(p), 1, f);              // overwrite it
```

## 6. Linux vs Windows

**End of line.** Linux ends a line with one byte, `LF` (`'\n'`, 10). Windows uses two, `CR LF` (`'\r' '\n'`, 13 10).
On Windows, a file opened in **text** mode converts automatically: writing `'\n'` puts `13 10` on disk, and reading `13 10` gives you `'\n'`. In **binary** mode nothing is converted.
On Linux there is no conversion at all, so `"r"` and `"rb"` behave the same, and a file made on Windows shows an extra `'\r'` before each `'\n'` (`demos/09-crlf.c`).

This is why the `b` matters even if your code "works" without it on Linux: a binary file opened in text mode on Windows gets bytes changed every time a `10` appears in it.

**End of file.** There is no special "end of file" character stored in a file. The file simply ends, and the read functions report `EOF`. `Ctrl+D` (Linux) and `Ctrl+Z` (Windows) only tell the **terminal** that you finished typing.

## 7. Buffering

`fprintf` and `fwrite` don't go to the disk right away. They go into the stream's buffer, and the buffer is written when it fills up, when you call `fclose`, or when you ask for it:

```c
fflush(f);   // write the buffer to disk now
```

If the program crashes before that, whatever was still in the buffer is lost. And if you open the same file again for reading before closing (or flushing) the first stream, you may not see what you just wrote.

## 8. Two more

```c
freopen("out.txt", "w", stdout);   // from now on, printf writes to out.txt
ungetc(c, f);                      // "un-read" c: the next fgetc(f) returns it
```

`freopen` is a handy way to read input from a file with plain `scanf`, without changing the rest of the code: `freopen("input.txt", "r", stdin);`.

## Demos

Each demo shows one idea. Run them from inside `demos/`, since they use the `.txt` files there.

```
cd demos
gcc -Wall -Wextra 01-fprintf.c -o main && ./main && cat hello.txt
```

| Demo              | Shows                                                     |
|-------------------|-----------------------------------------------------------|
| `01-fprintf.c`    | write a text file, then open `hello.txt` in the editor    |
| `02-fopen-fail.c` | `fopen` returns `NULL`, `perror` says why                 |
| `03-fscanf.c`     | read numbers until there are none left                    |
| `04-fgets.c`      | `fgets` keeps the `'\n'`: look where the `]` lands        |
| `05-append.c`     | run it 3 times, then `cat log.txt`; change `"a"` to `"w"` and run again |
| `06-fwrite.c`     | write ints in binary, then `xxd numbers.bin`              |
| `07-fread.c`      | read them back (run 06 first)                             |
| `08-file-size.c`  | file size with `fseek` + `ftell` (run 06 first)           |
| `09-crlf.c`       | a Windows file on Linux: spot the `13` before each `10`   |
| `10-freopen.c`    | `printf` that ends up in `out.txt`                        |
| `11-union-bytes.c`| the bytes of an `int`, seen through a union: the same bytes as the money in `save.bin` (exercise 3) |

## Cheatsheet

| Function | Use |
|----------|-----|
| `fopen(name, mode)` / `fclose(f)` | open / close, check `NULL` |
| `fprintf(f, ...)` / `fscanf(f, ...)` | formatted text |
| `fgets(s, size, f)` / `fputs(s, f)` | one line (`fgets` keeps `'\n'`) |
| `fgetc(f)` / `fputc(c, f)` | one character, `EOF` at the end |
| `fwrite(p, size, count, f)` / `fread(...)` | raw bytes, binary files |
| `fseek(f, off, whence)` / `ftell(f)` / `rewind(f)` | move / ask the position |
| `fflush(f)` | write the buffer now |
| `perror(msg)` | print the last error to `stderr` |

## Exercises

- `1-text/` - save game, leaderboard
- `2-binary/` - save game v2, garage, phone inbox (unions), save slots
- `3-bug-hunt/` - crew payroll
