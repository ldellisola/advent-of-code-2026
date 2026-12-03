# advent-of-code-2026

## Other languages via Dev Containers

Toolchains live in Docker containers, not on the host. You need Docker (OrbStack) running
and the VS Code **Dev Containers** extension.

1. Open the repo in VS Code → Command Palette → **Dev Containers: Reopen in Container**.
2. Pick a config:
   - **AoC - C**: gcc, gdb, make, cmake, valgrind, clangd (language server; flags in `compile_flags.txt`).
   - **AoC - Haskell**: GHC, cabal, Haskell Language Server (via ghcup) + the Haskell extension.
     `split` and `containers` are preinstalled so `runghc` scripts can import them.
     For other packages run `cabal update` once, then `cabal install --lib <pkg>`.
3. To switch languages: **Dev Containers: Switch Container** (or reopen locally and pick the other one).

The first build of each container takes a few minutes (Haskell is the slow one); after that it's cached.

### Running / debugging

Put solutions next to the input, e.g. `day02/part01/c/main.c` or `day02/part01/haskell/Main.hs`,
with `input.txt` in the same folder. Tasks and launch configs run with the file's folder as cwd.

- **C**: open the `.c` file and press **F5** to compile with `-g` and debug with gdb
  (breakpoints, watches, etc.). `Tasks: Run Task → C: run current file` just runs it.
- **Haskell**: `Tasks: Run Task → Haskell: run current file` (`runghc`),
  `Haskell: load current file in GHCi` for interactive poking (`:r` to reload, `:break`/`:step` to debug),
  or `Haskell: build current file (optimised)` for slow puzzles.
