# 1. Text files

## 1. Save game (Easy)

Vice Port finally gets a save button.

```c
struct player {
	char name[32];
	int money;
	int wanted_level;
};
```

Write a program that:

1. reads a player from the keyboard (the name is a single word);
2. writes it to `save.txt` on **one line**, then closes the file;
3. opens `save.txt` again, this time for reading, and loads it into a **different** `struct player` variable;
4. prints the loaded player.

```
Name: Rico
Money: 2500
Wanted level: 3
Game saved.
Loaded: Rico, $2500, 3 stars
```

`save.txt` after the run:

```
Rico 2500 3
```

Don't forget to check every `fopen`.

Questions:

- Open `save.txt` in the editor and change the money. Run only the loading part (comment out the rest). What do you get?
- Run the program twice with different players. How many lines does `save.txt` have? What one-letter change makes it keep both?
- Delete `save.txt` and open it with `"r"`. What does your program print?

## 2. Leaderboard (Medium)

`scores.txt` has the results of last night's street races, one racer per line:

```
Rico 7200
Mara 9800
Duke 9150
...
```

You **don't know** how many lines it has (at most 100, use `#define NMAX 100`).

```c
struct racer {
	char name[32];
	int score;
};
```

Write a program that:

1. reads all the racers from `scores.txt` into an array, stopping when `fscanf` can't read a full line anymore;
2. prints how many racers it read;
3. sorts them by score, highest first, with `qsort`;
4. writes the first 10 into `top10.txt`, with their rank.

```
Read 14 racers.
Top 10 written to top10.txt
```

`top10.txt`:

```
 1. Nina        9990
 2. Mara        9800
 3. Duke        9150
 4. Lola        8800
 5. Valentina   8120
 6. Remy        7700
 7. Rico        7200
 8. Ivy         6650
 9. Tess        6000
10. Zed         5400
```

Hint: `%2d` and `%-10s` align the columns.

Questions:

- What does `fscanf` return on a good line? And at the end of the file?
- Rewrite the reading loop with `while (!feof(in))` and print the count. Do you still get 14? Why?
- Delete lines from `scores.txt` until it has 6 racers. Does `top10.txt` still look right?

Bonus: a file with 150 racers must not write past the end of your array. Make sure it doesn't.
