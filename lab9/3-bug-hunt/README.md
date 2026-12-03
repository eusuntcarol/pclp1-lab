# 3. Bug hunt

## 7. Crew payroll (Medium)

After a heist, `main.c` pays the crew. It should:

1. add up everybody's cut from `crew.txt`;
2. add one line to `history.txt`, so there is a record of **every** heist;
3. save the total in `total.bin`, then load it back to check it was saved.

`crew.txt`:

```
Rico 5000
Mara 3000
Duke 2000
```

What it should print:

```
Total payout: $10000
Saved total: $10000
```

What it prints:

```
Total payout: $12000
Saved total: $0
```

And after running it 3 times, `history.txt` has only one line.

There are **5 bugs**. Three of them you can see in the output above. One shows up only if `crew.txt` is missing (rename it and run). And one never shows up on Linux, but on Windows it corrupts `total.bin` for some totals.

For each bug, write down: the line, what goes wrong and why, and the fix. Don't rewrite the program, just fix it.

Questions:

- Who counted Duke twice? Explain it step by step, from the last `fscanf`.
- `total.bin` has 4 bytes after the program ends, so the total *was* written. Why did the check read `0`? Name two different ways to fix it.
- Which bug is the Windows-only one? What would Windows change in the file, and for which totals? Give one example.
