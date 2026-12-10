# 3. Bug hunt

## 6. Crew registry (Medium)

`main.c` reads the crew from `crew.txt`, sorts them by their cut and prints them. `crew.txt`:

```
Rico 5000
Mara 3000
Duke 2000
Nina 4500
Zed 1500
```

What it should print:

```
5 members, total $16000
  Rico   $5000
  Nina   $4500
  Mara   $3000
  Duke   $2000
  Zed    $1500
```

What it does: it crashes before printing anything. On our machine:

```
double free or corruption (!prev)
Aborted
```

There are **5 bugs**. Compile with the sanitizer:

```
gcc -Wall -Wextra -g -fsanitize=address main.c -o main
```

It stops at the first bug and shows you the line. Fix that one, compile, run again. The sanitizer finds four bugs this way, one at a time. The fifth one never shows up when you run the program: find it by reading the code.

For each bug, write down: the line, what goes wrong and why, and the fix. Don't rewrite the program, just fix it.

Questions:

- The program crashes with `double free`, but there is no double `free` anywhere in the code. How is that possible?
- Make `crew.txt` 2 lines long and run the original program with the sanitizer. Which bugs are gone? What does this tell you about testing with small files?
- When would the fifth bug matter? What would the program lose?
- Did `gcc -Wall` warn you about any of the bugs before running?
