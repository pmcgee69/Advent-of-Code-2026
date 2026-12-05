# Advent of Code 2026, in Delf

[Advent of Code 2026](https://adventofcode.com/2026), written in **Delf**: Delphi with the type
system it should have had, translated to plain Delphi and built by Delphi's own compiler.

- Delf: [github.com/pmcgee69/DelfPascal](https://github.com/pmcgee69/DelfPascal), and its website,
  [pmcgee69.github.io/DelfPascal](https://pmcgee69.github.io/DelfPascal/).
- Earlier years: [2022](https://github.com/pmcgee69/Advent-of-Code-2022) (Delphi, Rust,
  C++Builder), [2024](https://github.com/pmcgee69/Advent-of-Code-2024) (Delphi, and its day 1
  later became one of Delf's demos).

**[`JOURNAL.md`](JOURNAL.md)**: the journal of this year's work and its effect on Delf, and Delf's
on it.

## Layout

- `Day N/`: one folder a day. Each part is its own project, `AoC2026_N_1` and `AoC2026_N_2`:
  - `AoC2026_N_P.delf`, the program, its comments a précis of the puzzle;
  - `AoC2026_N_Data.delf`, the day's puzzle input as a unit of its own;
  - `AoC2026_N_P.dpr`, two lines: `program AoC2026_N_P;` and an include of what delfc writes
    from the `.delf`. It's the only Delphi in the project, and it never changes.
- `Lib/AoC2026.Lib.delf`: this year's sub-library, algorithms composed from Delf's algorithms
  library (which AoC is building: `Sort`, `ChunkBy`, `Reduce`, …, after C++'s), not written by
  hand. Day 1 added `Counts`.

## Building

Delphi 13 (RAD Studio 37.0), Python, and Delf beside this repository. Open a day's `.dproj`
in the IDE and build: its pre-build event runs delfc (`python -m delfc.msbuild`), which writes a
`.pas` from each Delf unit and the program's `.delf.inc`; then dcc builds as usual. Delf is found
at `..\..\..\..\_CLAUDE\Delf` from a day's folder, or wherever the `DELF_HOME` environment
variable says.

## Days

| Day | Part 1 | Part 2 |
|---|---|---|
| 1 | ✅ the three most common IDs, multiplied: `Counts`, `SortBy`, `Map`, `Take`, `Reduce(Mult)` | ✅ the three least common: part 1 sorted the other way |
