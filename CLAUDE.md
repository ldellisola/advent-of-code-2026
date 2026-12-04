# Advent of Code 2026

Solutions in several languages. C is built and run inside the C dev container (gcc, gdb at `/usr/bin/gdb`).

## Layout

```
dayNN/            # lowercase "day", two-digit number: day05, day12
  input.txt       # puzzle input (gitignored)
  c/
    Part1.c
    Part2.c
    *.c / *.h     # optional helpers with no main(), shared by both parts
```

## Adding a new day (C)

1. Copy the template: `cp -R dayXX dayNN`. Don't change `dayXX` itself unless asked.
   - Never copy over a `dayNN` folder that already exists: it may have uncommitted work.
2. Add to `.vscode/tasks.json` four tasks, copying the `Day 04` ones and changing the day:
   - `Day NN: build Part 1` / `Day NN: build Part 2`: same gcc command, `cwd` `${workspaceFolder}/dayNN/c`.
   - `Day NN: run Part 1` / `Day NN: run Part 2`: `./PartN.out "${workspaceFolder}/dayNN/input.txt"`,
     `dependsOn` the matching build task.
3. Add to `.vscode/launch.json` two `cppdbg` configs, copying the `Day 04` ones:
   `Day NN: Part 1` / `Day NN: Part 2`, with `program` `${workspaceFolder}/dayNN/c/PartN.out`,
   `args` `["${workspaceFolder}/dayNN/input.txt"]`, `cwd` `${workspaceFolder}/dayNN/c`,
   `preLaunchTask` the matching build task.
4. Leave the Part files as the template has them; the user writes the solution.

## Conventions

- The input file path is passed as the first argument: `argv[1]` in C (`argv[0]` is the program name).
  Every run and debug config must pass it.
- The build command links every other `.c` file in the folder that has no `main()`, so helpers
  can be shared between Part1 and Part2 without a Makefile.
- Build outputs (`*.out`) and `input.txt` are gitignored, apart from the template's empty `dayXX/input.txt`.
