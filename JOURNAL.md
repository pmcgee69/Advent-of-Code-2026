# Journal: Advent of Code 2026 and Delf

*The user, 6 Dec 2026: "Keep a journal for aoc development and it's effect on the language and
vice versa". Dated entries, newest last; each says what AoC asked of Delf, and what Delf changed
in how AoC gets written. Delf: [github.com/pmcgee69/DelfPascal](https://github.com/pmcgee69/DelfPascal);
its algorithms library, which AoC is building: `docs/algorithms.md` in Delf's repository.*

## Running tables

### AoC → Delf: what the puzzles asked of the language

| # | Date | Asked by | What | State |
|---|---|---|---|---|
| L1 | 6 Dec | day 1 | Counting each value: the array library had nothing that groups or counts | `Sort`, `ChunkBy`, `Reduce` added to Delf's algorithms library (Delf `1f81348`) |
| L2 | 6 Dec | day 1 | **`Eq`**: a generic `Counts<T>` built from `ChunkBy(_=_)` needs `=` on any `T`; Delphi refuses it (E2015) and Delf's `Eq` constraint isn't built | open: `Counts` on `Integer` for now (Delf's `todo-constraints.md`) |
| L3 | 6 Dec | day 1 | `Writeln('{} …', X)` without the inner brackets prints the `{}` as text, silently; the form is `Writeln( ('{} …', X) )` | open: a hint from delfc would catch it |
| L4 | 6 Dec | day 1 | `Take(3)` gives a span, and the library's operations take arrays: a span goes through `ToArray` first | open (Delf's `todo-algorithms-span.md`, "Not yet") |
| L5 | 6 Dec | day 1 | Taking a tuple apart in a lambda's parameters, the user's `λ(_, c) -> c` for the count of a `(value, count)` pair. delfc reads two parameters: "the lambda takes 2 parameter(s), '((Integer, Integer)) -> K' expects 1" (predicted). Delf takes tuples apart in `const (A, B) :=` and `for const (I, X) in`, not yet here | open: a language feature |
| L6 | 6 Dec | day 1 | An operation defined inline, its function and identity together (the user: "not a record, a tuple, so it can be defined inline .. but we have Spontaneous records"). On a plain record it works: `(F: _*_; Identity: 1)` gives 24 (predicted, dcc64). On a generic `TOp<T>`: "record literals for generic records (TOp<…>) are not in the Delf Compiler" (predicted) | open: a language feature (**`Op<T>`**) |
| L7 | 6 Dec | day 1 | **`Reduce` and its family**: the user, *"We won't just have reduce. Reduce ready to use .. accumulate or fold, provide all the details"*. `Reduce(Xs, Op)` takes a ready-made operation that knows its identity (*"define mult as (_*_)"*; a table of identities per type and operation, the user's *"dict for default T & op"*: `Mult` 1, `Plus` 0); `Accumulate` / `Fold` take a start value and a function. Before that, `Reduce` without a start value: *"Reduce auto defaults to default(T)"* | `Reduce(Xs, Op)` built on `Integer`, with `TOp`, `Mult` and `Plus` (Delf, 6 Dec); an operation inline as `(F: _*_; Identity: 1)` works. Later (the user: *"Later problem"*): today's `Reduce(Xs, Init, F)` renamed `Accumulate`, `Fold` or both; whether a bare `Reduce(Xs, F)` stays |
| L8 | 6 Dec | day 1 | One `Mult` for every number type: Delphi can't write `*` on a generic `T`, so each operation exists per type until Delf has a `Num` constraint | open (Delf's `todo-constraints.md`) |
| L9 | 6 Dec | day 1 | Picking a field from each item, Claude's sketch `.Map(.Value)`. Claude said it wasn't Delf syntax, untested: **wrong**. Tested on the user's `.map( .length )`: `.Map(.Count)` works, a leading-dot member becoming a lambda (`2 1 3`, dcc64). `_.Count` doesn't: delfc leaves the `_` as it is, with no error, and dcc fails ("Undeclared identifier: '_'"). A span's size is `.Count`; `.Length` would be an alias | `.Member` works; `_.Member` and `_[i]` now delfc's error (the user: *"we should make it an error i guess?"*, *"we don't allow "_" in delf"*; Delf `e72b1b9`) |
| L10 | 6 Dec | day 1 | delfc writes its output even after reporting errors; dcc then reports the untranslated Delf (15 errors from the L5 test) | open: existing behaviour, noted |
| L12 | 6 Dec | day 1 | **Group and reduce by key, with projections** (the user, thinking aloud: *"Iota generic. Sort. Zip(IDs, iota(IDs)). ChunkbyOp( \(_,id)->id, (Sum,Id) ) .sort( _[1] ) . Take 3. Just the idea. Maybe I'm thinking adj_transform, and we need a way to choose projections ..."*; then *"Id the Op"*; *"I said iota, i meant const(1)"*). Day 1 as `Zip(Const(1), IDs).ChunkByOp(λ(_, id) -> id, (Sum, Id)).Sort(_[0]).Take(3)`: one op per column, `Sum` counting the ones, `Id` keeping the id. Elsewhere: Thrust's `reduce_by_key`; SQL's `GROUP BY`; APL's key `⌸`; C++20 ranges' projections; `adj_transform` is C++23's `views::adjacent_transform`, which `Pairwise` already is; `const(1)` is C++23's `views::repeat`. Also: `Iota` of an array (its positions) | `Const(X)` built (L13); `ChunkByOp` and projections an idea |
| L25 | 7 Dec | day 2 | **Every value of a type.** The user: *"I want to write for var col in TColor"*, then, of two spellings, *"in [TColour]"*. Delphi's for-in takes no type (E2430), and delfc passed it through silently | in delfc (Delf `bb4df4e`, SPEC §11): `for var K in [TColour] do` is `for var K := Low(TColour) to High(TColour)`, any ordinal type. Part 2's six loops use it; 5497 |
| L24 | 7 Dec | day 2 | **Three versions, and the start.** The user: *"A version where is snowing. Robot has to look ahead at every step. Start with a bag of instructions. 'Coroutine' gives back the distance >0 away for every colour"*, *"Then tables version. Then the thinked-out version"*; *"It's not that any set of 4 transitions would be optimal, right? So does the right choice using max dist transitions come out the same no matter what colour we start on?"* Thought out: each colour one run (6 is only from the same colour), the runs backwards round roygbv, each change giving up its steps back, so the total gives up only how far back the last colour present is: 6N less that. Not every order is as good (a step back 5 gives up 5); the max-distance choice is also the best here | part 2 has all three, each from any start: `Snowing` (TCycler's new `Ahead`, `Advance` in Lib), `Tables` (`StepsTo`, `DistTo`), `ThoughtOut` (6N less the steps back). All agree: 5497 from every start but yellow, 5498 (from yellow the colour 5 back is g, missing). Not quite the same whatever the start |
| L23 | 7 Dec | day 2 | **`X.DistTo(C)`, and `+=`.** The user: *"X.DistTo( colour ) = Dist(x, colour)"*, *"Result += X.DistTo( colour )"*. UFCS on an enum didn't happen, silently: delfc left `Here.DistTo(K)` a method call (dcc: E2671), and `Orange.DistTo(Red)` lost its qualifier. `+=` isn't Delf (nor Delphi; Free Pascal's `{$COPERATORS ON}` has it), and delfc passed it through without a message | fixed in delfc (Delf `144b92b`): an enum of the file takes UFCS, its value qualified as a receiver. Part 2 uses `Here.DistTo(K)`, 5497. `+=` open: `Inc(Result, …)` meanwhile |
| A7 | 7 Dec | day 2 | **Delf → AoC: DelfTabulate.** Part 2 rewritten on the first compile-time function (*"Let's build it"*): `{$inc const StepsTo = DelfTabulate(Dist)}`, the 6x6 made by delfc when it translates, into `AoC2026_2_2.StepsTo.tab.inc` (tracked); the loop takes a row, `StepsTo[Here]`, which is `Dist(Here, _)` written down. `TColour` an enum, `LeftOf` a table by colour | 5497 still; Delf `1d0022e`, `c739f0c` |
| L22 | 7 Dec | day 2 | **The table is a function; its rows are partial application.** The 6x6 of distances (*"We have said tables are functions in our notes"*; *"Distance from colour = partial application"*), and how to make it (*"We define const 'roygbv'. We define Dist. Then we comptime the table and define the partials as normal"*) | decided, not built: `Dist` the definition, `DelfTabulate(Dist)` its table at translate time, written as a `const` array of rows, used explicitly (*"Explicit. And comp command DelfTabulate"*). Delf `BIG_TODO.md` 20 (its first worked case) and `todo-tables-are-functions.md` §10a |
| L21 | 7 Dec | day 2 | **Part 2 by reasoning, then code.** The user started from the 6x6 table of distances (*"a cross table 6x6 of distance move starting at X moving to Y"*) and the colour counts, and reasoned the runs (*"we'll use up all the uniform runs we can, then make the best transition to the next run"*; *"ALL of the first colour, then n-1 of all the other colours"*): 913 sixes and 19, 5497. A typing slip (6497) looked like a wrong answer until the step-by-step simulation agreed | part 2: 5497, correct (*"Yes. We're correct"*). `Furthest` is plain loops: counting characters (`Counts` takes integers only, L2) and choosing the best of those left (a `MaxBy`) are the library steps it shows the want of |
| L20 | 7 Dec | day 2 | **Examples as pairs.** The draft checked the puzzle's examples with `for var (Prog, Expected) in [('obbvb', 16), …]`: delfc's error, *a pair of names in for … in needs Enumerate or Zip*. A literal list of pairs isn't Delf yet | worked round with two arrays and `Zip(Examples, Expected)`. Open: pairs written inline, the natural way to list test cases |
| L19 | 7 Dec | day 2 | **A cursor.** A Delf `Seq` is push style: it runs from the start each time, and keeps no place between uses (*"How to track a cursor in seq ?"*). The user: *"I want a little mini generator that just hands out characters, moves positions and keeps a cursor until it's reset"*, the shape of a record with its own state from the coroutines talk (*"an enhanced function rather than a class"*) | built in Lib: `TCycler`, `Create('roygbv')`, `Next`, `Peek`, `Reset`, `Pos` counting every step (*"Looks good"*). Then the cursor made the robot (*"That cursor IS the robot position here"*, *"Peek is next pos"*, *"Here is this pos"*): `Here` the waypoint it stands on, `Peek` the next, `Next` steps and hands it out, so day 2 is `repeat until Robot.Next = Colour` and the distance is `Robot.Pos`. Part 1: 3341, the user: *"Correct !"* Checked (dcc64, dcc32, predicted). Pull style in Delf itself, and Spring4D's cursor with Delf beside it, are for later |
| L18 | 7 Dec | day 2 | **An endless pattern.** The waypoints repeat `roygbv` for ever (*"Do we have a seq constructor for infinite 'roygblv'"*; *"i want an infinite seq of that sequence"*). Delf has `From`, `Iterate`, `Const`; none repeats a pattern | noted, not built (*"Make a note about possible library. Not make."*): `Cycle(Xs)`, as Haskell's and Python's `cycle`, Rust's `.cycle()`. Today: `From(0).Map(…)` with `mod`. Then *"Const of a sequence sounds good to me"*, *"Go ahead"*: built `Flatten` for sequences, so `Const('roygbv').Flatten` is the endless pattern, as Haskell's `cycle = concat . repeat` (Delf `311c1c5`; the hang check follows it) |
| L17 | 6 Dec | day 1 | **Output.** `Writeln; Writeln;` for blank lines (*"writeln[2]"*, *"Writelnln(2)"*, *"ok newline(x) then"*), and `('The three: {}, {} and {}', Top[0], Top[1], Top[2])` spelling out each index (*"maybe ('{} {} {} {}', Top) could fill from the lowest index"*; *"{[]} mb for actual list or array"*) | built: `Writelns(N)`, named after a look through the corpus (`NewLine` is Vcl.Menus' and Vcl.Printers'; Delf `f3c01c2`). On the board: `{}` spreads an array from index 0, `{[]}` shows it whole; today `('{}', Top)` prints `[unknown]` |
| L16 | 6 Dec | day 1 | **The IDE around the code.** Right-click on `Top` (its type inferred) had no Go to Type Definition: DelfNav's index can't see inferred types (*"let's get type defn"*). After a library change the IDE's checker went stale until the IDE was closed (*"saving us from quiting the IDE would be a good move"*). And the record's `Count` was coloured as the library's function (*"just checking why different"*) | built: delfc sends each name's type places with its colours, and DelfNav's item asks DelfIDE for a `.delf` file (Delf `8a1e855`, DelfNav `c8a1323`); Tools > Restart delfc server (`6dca81d`); a field's name never coloured as a function (`4b8297c`). The user: type definition went to `TValueCount`; *"restart works fine"*. Then *"not getting goto decl etc on counts"*: Find Declaration the same way, delfc's declaration places (Delf `d5a7bfc`, DelfNav `d6d5917`); *"tick. great"*. Unit names a grey of their own (*"i'd go all units kinda grey"*, `fc57037`) |
| L15 | 6 Dec | day 1 | **Projections** (the user: *"i'd like a better projection syntax"*). Other languages' ways of saying "by the second item, most first" (C++'s `&P::second`, Haskell's `Down . snd`, Python's `itemgetter(1)`, Scala's `_._2`, Swift's `\.count`, Kotlin's `it.second`): the user, *"Wow. they are all terrible."* The trouble is the anonymous pair: a positional tuple makes you say "item 1". With named fields, Delf's leading dot (SPEC §6) is the projection: `Counts(IDs).SortBy(.Count).Map(.Id)`. The user: *"that is beautiful"*, *"and very delphi"* | built: `Counts` gives `TValueCount` records (`Value`, `Count`: the user steered away from `Id`, *"given id is an important fn"*), its body `Xs.Sort.ChunkBy(_=_).Map(λ(Chunk) -> (Value: Chunk[0]; Count: Chunk.Count))` (*"use chunk instead of run"*). A spontaneous record inside `Map`'s lambda took its type from `Result` (Claude predicted it wouldn't: wrong). The input renamed `Data` (*"call our input array 'data'"*). Day 1: `Counts(Data).SortBy(.Count, …).Map(.Value).Take(3)`, both answers unchanged. Then the user's own edit, `Data.Counts.SortBy(.Count, (_-_))`, with `(_-_)` ascending, printed part 2's answer for part 1 (predicted); fixed by *"RSort ?"*: `SortBy(.Count)` and `RSortBy(.Count)`, a key alone, Delf `35bd1a7`. Part 1 `IdCounts ← Data.Counts.RSortBy(.Count)`, part 2 `Data.Counts.SortBy(.Count)`: both answers unchanged. Renamed `RevSortBy`, `RevSort` (*"maybe RSortby should be RevSortby"*, Delf `d83334e`) |
| L14 | 6 Dec | day 1 | **`ChunkBy` grew its result a run at a time and copied each run** (the user: *"this is going to add length to an array one at a time? what is the c++ std library version?"*): C++23's `chunk_by` copies nothing, each run a subrange. Rewritten on the user's *"setlength = length, and pull it back at the end"*: one allocation, one trim, each run a span (`TSpan<T>`, a view); `Map` and `Sum` on a span with it. `Lib`'s `Counts` changed one word, `Length(Run)` to `Run.Count`, and lost its lambda's type | built (Delf `58f08e0`); day 1's two answers unchanged |
| L13 | 6 Dec | day 1 | **`Const(1)`, an endless `Seq`** (the user: *"Use seq. Nice"*; *"Yes repeat. But what is inf seq syntax?"*: none, by the user's 8 Nov *"Plain functions is the go"*; then *"Const"*, *"I'm ok with &const in the delphi code"*). `repeat` and `const` are both reserved: declared `&Const`, written `Const(1)`. Delf's parser took `Const(2)` as a call (predicted a syntax error: wrong); dcc takes `TSeqs.Const` after a dot without `&` (predicted not: wrong). delfc needed two fixes for `&`: its lookup, and its routing to `TSeqs` | built (Delf `f08eed3`): `Const(1).Zip([5, 6, 7])` three pairs; `Const(1).Sum` refused by the hang check |
| L11 | 6 Dec | day 1 | A library routine passed bare to another, `Xs.Reduce(Mult)`: delfc wrote `Mult` unqualified, and dcc couldn't find it (Claude predicted it would work) | fixed in delfc: as an argument to a library routine, it becomes `TArrays.Mult` |

### Delf → AoC: what the language changed in how it's written

| # | Date | What |
|---|---|---|
| A1 | 6 Dec | The input is a Delf unit of its own (`AoC2026_N_Data.delf`), a typed constant array: no file reading |
| A2 | 6 Dec | A day's program is a `.delf`, and the `.dpr` beside it is two lines, the only Delphi in the project |
| A3 | 6 Dec | Algorithms are composed from the library's primitives (C++'s names), not written by hand for the day |
| A5 | 6 Dec | Part 2 (the three *least* common) was part 1 with one comparison turned round, `B - A` to `A - B`: the library's pieces made the second part a one-line change |
| A6 | 6 Dec | A second way through the same library (the user: *"Also do the zip case, create iota or maybe seq"*): `Zip(S, Iota(N))`, `Filter` for where runs start, `Pairwise` for their lengths. No new library code: `Iota`, `Zip` and `Pairwise` were there since November. Its project then deleted (the user: *"Zip solution is just one more line in same file"*, *"1_1_zip = delete"*); the code is in the log below |
| A4 | 6 Dec | Day 1 as a pipeline, in the user's order (*"The final step will be take(3).map(mult)"*, then *"Map value before take 3"*, *"Reduce without "1""*): `Counts(IDs)`, sort by count, `Map` to the IDs, `Take(3)`, `Reduce(Mult)` |

## Log

### 3 Dec: the first Delf project in the IDE

DelfIDE gained File › New › Other › Delf, with Delf Unit. Its first use was `AOC\2026\Day 1`, a
plain console project: the unit was added to the project as `<None>`, and Save As under the
project's name made a unit wearing the program's name. What was missing was a Delf *program*:
Delf Program came the same evening (another session).

### 6 Dec: AoC becomes the demo, and the library's test bed

The user, on what demos Delf best: *"the best demo ... is the upgrading devcpp units"*, then
*"Actually I forgot my prob even better option .. i will be doing Advent of Code in delf"*. This
repository was made the same day, public like 2022 and 2024.

**Day 1, part 1** (the three most common IDs, multiplied): solved first with a hand-written
`Tally` (a dictionary, then a sort), in `AoC2026.Algo.delf`. Two slips of Claude's: the `{}`
format written without its inner brackets (L3), and the answer worked out in Python before the
Delf was written. The user: *"Don't work out the answer first."* From then on the Delf program is
where an answer is found.

**The algorithms library.** The user: *"We're building the algorithm library. No corpus tests.
Just aoc."*, then *"to mirror the c++ library. If we define tally it will be by using sort &
accumulate or etc"*. Names were read from Conor Hoekstra's Hoogle Translate table, which groups
each algorithm's names across languages, and chosen by the user: *"Sort, Chunkby, Reduce,
Counts"*. `Counts` over `Tally`, since APL's *tally* is a count of items. The three primitives
went into Delf (L1); `Counts` belongs in this repository's sub-library (*"Tally can live in aoc,
in a sub library"*), on `Integer` until Delf has `Eq` (L2).

**Next, in the user's words**: *"We'll prob have aliases. StableSort for a start."* and *"we'll
solve it one way, then zip(data,iota) etc"*: each day solved more than one way, each way using a
different part of the library.

**Day 1's pipeline, and what it asked of the language.** Writing the rewrite out step by step
turned up four language questions in an hour:
- *"Lambda (_,c)->c"*, then *"Lambda have to be able to operate on tuples"*: taking a tuple apart in
  a lambda's parameters (L5);
- `Reduce` without a start value (*"auto defaults to default(T)"*), then the identity by type and
  operation (*"has a dict for default T & op"*), then named operations (*"define mult as
  (_*_)"*) and the family's split: *"Reduce ready to use .. accumulate or fold, provide all the
  details"* (L7);
- the operation as a value defined inline: *"not a record, a tuple, so it can be defined inline ..
  but we have Spontaneous records"*. They work for a plain record, not yet a generic one (L6);
- `Eq` (L2) and `Num` (L8), for the generic versions of `Counts` and `Mult`.

**Day 1 on the library.** The user: *"You havent made anything"*; then, of the 500-case test
suite, *"No. No 500 tests. Make the example"*. Built: `TOp`, `Mult`, `Plus` and `Reduce(Xs, Op)` in
Delf (L7), one delfc fix (L11); `Lib/AoC2026.Lib.delf` with `Counts` as `Sort`, `ChunkBy(_=_)`, and
each run's first value and length; `AoC2026.Algo.delf` and its hand-written `Tally` removed. Day 1
is now:

```pascal
const ByCount := Counts(IDs).SortBy(λ(P: (Integer, Integer)) -> P[1],
                                    λ(A, B: Integer) -> B - A);
const Top3 := ByCount.Map(λ(P: (Integer, Integer)) -> P[0]).Take(3).ToArray;
Writeln( ('Product: {}', Top3.Reduce(Mult)) );
```

Built by MSBuild through the project, the same three IDs and product as the first version
(predicted). Where it reads worse than it should, the journal's rows say why: the tuple lambdas
spell out `(Integer, Integer)` and index with `P[1]` (L5), and `.ToArray` sits between `Take` and
`Reduce` (L4).

**Day 1, part 2**: the three least common IDs, multiplied. `AoC2026_1_2`, part 1's program with the
comparison turned round (A5), and the first four counts printed, so a tie for third place would
show: 1, 1, 2, then 3, no tie. Built through its project first time; the answer found by the Delf
program, nothing worked out beforehand.

**Day 1, the zip way** (A6): `AoC2026_1_1_Zip`, part 1 without `ChunkBy` or `Counts`:

```pascal
const S := IDs.Sort;
const Starts := S.Zip(Iota(N))
                 .Filter(λ(P: (Integer, Integer)) -> (P[1] = 0) or (S[P[1] - 1] <> P[0]));
const Lengths := (Starts.Map(λ(P: (Integer, Integer)) -> P[1]) + [N])
                   .Pairwise(λ(A, B: Integer) -> B - A);
```

Each ID zipped with its place in the sorted list; a run starts where an ID differs from the one
before; a run's length is the gap to the next start. Built first time: the same three IDs and
product as the first way. Claude had expected `+ [N]` (appending to an array) to be where it
failed: delfc passes it through, and Delphi joins the arrays. `Iota` was there already; a lazy
`From(0)` (a `Seq`) would do as well, not needed here. The lambda reaching back into `S` by
index (`S[P[1] - 1]`) is the one awkward line: comparing each item with the one before is what
`Pairwise` does, but `Pairwise` loses the position.
