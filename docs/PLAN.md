# agent-lang plan

## 1. Rulings

The USER gave these rulings in the request (`design/DESIGN.md`):

- The type formers are products, coproducts, monads (map and bind),
  algebras and coalgebras (fold and unfold), and the quotients, paths,
  loops, QITs, HITs, QIITs and HIITs of cubical type theory (CTT).
- Proof irrelevance is prohibited (section 3).
- The base types are only these five: a text and bytes type that is UTF-8
  compatible, 64-bit integers, natural numbers, a JSON type and an
  append-only log type (section 5).
- The base operations are only these thirteen: call an Ollama endpoint and
  receive the responses, list a directory, make a directory, find an item,
  move, read a file, copy, search for text, move to the trash, disk usage,
  read a line from the terminal, write to the terminal, and get the process
  arguments (section 6).
- Host: TinyCC. Output: a console program (section 7).

These are the builder's calls. The USER did not rule them. Section 9 lists
them as open items:

- Name: agent-lang (O1). The compiler binary is `build/langc`.
- Host kit: `hosts/tcc-json` of lang-template, without change. The cubical
  kernel goes into this repository, not into lang-template (O2).
- Tests: unit and integration tests are in the guest language. A host
  runner in C that loads and runs guest test files is permitted. Do not add
  a node, Python or shell harness. The kit JS regressions stay.

### USER ruling (S1)

The USER gave this ruling on 2026-10-18, before S1:

RULINGS: O1=a O2=a O3=a O4=a O5=a O6=a O7=a O8=a O9=a O10=a O11=a O12=a O13=a O14=a O15=a O16=a O17=a O18=a O19=a O20=a

Each letter is the proposal (a) of section 9. Thus the slice order of
section 8 does not change.

Amendment (USER, 2026-10-18, after the S1 kickoff): also admit the `Fin`
type former. This replaces O5 (a). The coin-lang `Fin n` builtin and its
operations stay (sections 2 and 4). The other coin types go.

### USER ruling (S2)

The USER gave this ruling on 2026-10-19, after the S2 kickoff (the kickoff
record, outside the repo, section 4):

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a

Each letter is the proposal (a) of the kickoff.  Q1: the orbit-lang grammar
verbatim (the index telescope after the parameters, the constructor result
after the fields and the interval fields and before the boundary, `and` for
a block, headers first, then point constructors, then path constructors).
Q2: Nat-indexed examples, `Vec` and the `Charter`/`Ratified` block in the
domain, no Size, no Bag, no squash constructor.  Q3: `elim` beside `fold`,
a new keyword and the Op OP_ELIM, `fold` unchanged.  Q4: no Prop rows;
section 3 is unchanged.  Q5: `Quot` stays the only quotient former.  Q6: the
new codes HIT_INDEX and BLOCK_ORDER;  the rest TYPE_MISMATCH, HIT_BOUNDARY
and PATH_END.  Q7: block sorts stay outside `elim` (TYPE_MISMATCH).  Q8:
transp at an indexed or block sort stays neutral for every line.  Q9:
families stay in domain/domain.lang (rule R1).  The slice order of section 8
does not change.

### USER ruling (S3)

The USER gave this ruling on 2026-10-19, after the S3 kickoff (the kickoff
record, outside the repo, section 2):

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a

Each letter is the proposal (a) of the kickoff.  Q1: `Bool := Fin 2` as a
domain def with `true`, `false` and `boolIf`;  `Flag`, `flagYes`, `flagNo`
and `flagIf` go;  `natEq`, `natLe`, `textEq`, `textUtf8`, `int64Eq` and
`int64Le` give `Bool`.  Q2: the sample domain (`Color`, `Item`, `Stack`,
`Lot` and their defs) goes;  its users are rewritten over `Fin`, `Vec`,
`Json` and `Log`.  Q3: a Nat below 2^64 stays a machine word;  a larger
Nat is a limb value;  every Nat operation promotes and demotes.  Q4: a
Text is a JSON string when it is valid UTF-8, else `{"bytes":"HEX"}`.
Q5: a numeral checks at `Int64` by the Fin literal rule;  `int64Neg` gives
the negatives;  no `decEqInt64`.  Q6: a Nat in the JSON document is a JSON
number of any length.  Q7: `Json` is a domain family with the six
constructors of section 5, `jnum` over `Sum Int64 Text`;  `jsonParse` and
`jsonRender` are builtins bound to that family.  Q8: `Log` is a domain
family with `logEmpty` and `logAppend`;  `logFold` is `fold`;  `logLength`
is a def.  Q9: the Nat overflow trap goes;  the fuel trap stays.  The
slice order of section 8 does not change.

### USER ruling (S4)

The USER gave this ruling on 2026-10-20, after the S4 kickoff (the kickoff
record, outside the repo, section 2):

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a Q10=a

Each letter is the proposal (a) of the kickoff.  Q1: a layer family with
one more parameter `X : Type 0`, then `cofamily C ps := F ps` in the domain
(rule R1).  Q2: a layer field does not use X, is X, or is a Pi chain with
the codomain X;  the layer is uniform, has point constructors only and is
a block of one.  Q3: coiteration only, `unfold g s : C ps` with
`g : S -> F ps S`;  the type is the guard;  R3 stays.  Q4: `unfold g s` is
a value;  `out` applies g once and spends 1 fuel;  no cache.  Q5: two
coinductive values convert when the steps and the seeds convert;  no eta;
no path from a bisimulation (open item O21).  Q6: transp along a constant
line is the identity, else neutral;  hcomp is formal.  Q7: a cofamily is
not an instance type;  a cofamily value inside an instance is JSON_VALUE.
Q8: the kit `List` unfold stays;  the hint selects the rule.  Q9: the new
codes CODATA_FORM, CODATA_POSITIVE and CODATA_FOLD.  Q10: Stream, Colist
and Mealy in the domain.  The slice order of section 8 does not change.

### USER ruling (S5)

The USER gave this ruling on 2026-10-20, after the S5 kickoff (the kickoff
record, outside the repo, section 2):

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a Q10=a Q11=a Q12=a

Each letter is the proposal (a) of the kickoff.  Q1: `IO A` is a domain
cofamily, the final coalgebra of the layer `IOF A` (O3 (a));  no new
former.  Q2: the layer has `ret`, `tau` and one constructor for each
operation (`readLineOp`, `writeOp`, `argsOp`);  S6 and S7 add the other
operations.  Q3: `readLine : IO (Option Text)` gives the line without its
newline and `none` at the end of the input;  `write : Text -> IO Unit`
writes the bytes and flushes, and a write error stops the run (IO_WRITE);
`args : IO Json` gives an array of the arguments after the program name.
Q4: `pure`, `map` and `bind` at `IO` become the domain defs `ioPure`,
`ioMap` and `ioBind`, guarded unfolds.  Q5: the domain def `ioLoop` makes
a loop, with one `tau` for each round;  R3 stays.  Q6: the driver applies
`out`, runs each operation and gives the response to the continuation;
the fuel budget starts again at each operation;  the arena limit stays
(open item O22).  Q7: `langc build` writes an executable with libtcc
(TCC_OUTPUT_EXE).  Q8: make embeds the runtime units as preprocessed text;
the executable holds the program text and checks it again at start.
Q9: the kit `build` verb becomes `langc json` (O20 (a));  `langc build
PROG -o OUT` is the console build, with the codes BUILD_MAIN,
BUILD_MAIN_TYPE and BUILD_TCC.  Q10: a C test runner test/terminal.c
builds and runs each test program in build/term/.  Q11: the JSON rule of
S4 Q7 applies to `IO`.  Q12: the slice order of section 8 does not
change.

### USER ruling (S6)

Ruled 2026-10-20 (S6 kickoff, agent-lang-work/S6-kickoff.md, outside the
repo).  The USER gave no letter, thus each Q is the default (a).

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a Q10=a Q11=a Q12=a Q13=a Q14=a Q15=a Q16=a

Q1: one IOF constructor for each operation.  Q2: the PLAN 6.2 result
types.  Q3: O13 (a), lstat then rename.  Q4: at EXDEV copy, then remove
the source.  Q5: O14 (a).  Q6: O15 (a).  Q7: io_run takes IoEnv; the
trash root from HOME.  Q8: O16 (a).  Q9: O10 (a).  Q10: byte order.
Q11: no link is followed in a walk.  Q12: `NAME: PATH: strerror`.
Q13: build/fs/pr/ and build/fs/term/.  Q14: one arena.  Q15: S6a, then
S6b.  Q16: the kinds file, dir, link, other; paths under the root.

### USER ruling (S7)

Ruled 2026-10-21 (S7 kickoff, agent-lang-work/S7-kickoff.md, outside the
repo).  The USER gave the letter (a) to each Q.

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a Q10=a Q11=a Q12=a Q13=a Q14=a Q15=a Q16=a Q17=a Q18=a

Q1: one IOF constructor ollamaOp (path, body, next).  Q2: O12 (a), a
path from `/` with no control byte.  Q3: Sum Text Json, always an array.
Q4: OLLAMA_HOST forms, default 127.0.0.1:11434.  Q5: POST, 4 headers,
Connection: close.  Q6: read to the close; chunked, Content-Length or
close; CRLF CRLF.  Q7: non-2xx is inl with the error text.  Q8: a bad
or cut line is inl.  Q9: no timeout in the console program; an IoEnv
field.  Q10: 64 MiB.  Q11: O10 (a), the jsonParse rule.  Q12: one mock
source, a forked child, port 0.  Q13: U1 allowLocalBinding.  Q14: the
USER live probe.  Q15: IoEnv ollama_host and ollama_timeout_ms.  Q16:
one slice S7.  Q17: ignore SIGPIPE.  Q18: `ollama: URL: TEXT`.

### USER ruling (S8)

Ruled 2026-10-22 (S8 kickoff, agent-lang-work/S8-kickoff.md, outside the
repo).  The USER gave the letter (a) to each Q.

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a Q10=a Q11=a Q12=a Q13=a Q14=a Q15=a

Q1: 2 examples, each self-contained.  Q2: /api/chat, "stream": false.
Q3: the model is the first argument, default llama3.2.  Q4: one Log
entry for each message.  Q5: a failed call drops the user line.  Q6:
the transcript at the end of the input.  Q7: the mock script at
/api/chat counts the roles.  Q8: the last dot, lowered, else other.
Q9: top level files only.  Q10: plan by default, --apply.  Q11: one
line for each file, then the tree.  Q12: the rows build the example
files.  Q13: O22 (b), measure 1000 rounds.  Q14: the USER live chat
probe.  Q15: S8 closes the plan.

### USER ruling (S9)

The USER asked for S9 in session claude10 (2026-10-18 to 2026-10-23).
Section 10 gives the request.  The USER gave these rulings before the
S9 kickoff:

- The model has about 4B parameters and stays under the 4 GB rule (the
  loaded weights and a capped context).
- The harness is an agent-lang guest program.
- S9 R1 = (a) (2026-10-23):  one operation `appendLog : Text -> IO (Sum
  Text Unit)` can only append to `~/.local/state/fsq/actions.log`.  It
  makes the directory when it is not there.  The section 6.2 file write
  exclusion stays for each other write (the S9 amendment in 6.2).
- S9 R2 = (a) (2026-10-23):  one operation `confirm : Text -> IO Bool`
  writes the prompt to `/dev/tty` and reads the answer from `/dev/tty`.
  Only `y` or `yes` gives true.  The end of the input, no terminal or
  another answer gives false.  Piped standard input cannot answer it.

The USER ruled O-S9-1 to O-S9-7 (section 10.9) on 2026-10-24 (S9
chunk A1, session claude10).  The USER gave the letter (a) to each item.

RULINGS: O-S9-1=a O-S9-2=a O-S9-3=a O-S9-4=a O-S9-5=a O-S9-6=a O-S9-7=a

O-S9-1:  the operation `getEnv` (24), fsq reads `HOME`.  O-S9-2:  the
host walk takes `skipPaths` and `skipNames`, fsq filters again.
O-S9-3:  the walk option defaults and ceilings of 10.9 (a).  O-S9-4:
`AGENT_LANG_OLLAMA_TIMEOUT_MS`, not set gives 300000, `0` gives no
timeout.  O-S9-5:  `stat` gives `{"kind", "size", "mtime"}` from
`lstat`.  O-S9-6:  `llama3.2:latest` is the default, `qwen3.5:4b` after
one USER measure, each request sends `"think": false`.  O-S9-7:  the
host operation `treeSize` (20).

## 2. The request on the kit basis

| Concept | Request text | Encoding (proposal) | Slice |
|---|---|---|---|
| Products | products | `Sigma (x : A) B`, pairs and projections. The kit has them; coin-lang adds paths in Sigma. | S1 |
| Coproducts | coproducts | `Sum A B`, `inl`, `inr` and the case fold. `Unit` and `Empty` are the empty product and the empty coproduct. `Bool := Sum Unit Unit` is a library def. | S1 |
| Monads | monads (map/bind) | The kit `pure`, `map` and `bind` over `Option`, `Sum E` and `List` (kit F5), and over `IO` (section 6). The monad laws are paths, not conversions. | S1, S5 |
| Algebras | algebras (fold) | `fold` over `Nat`, `List` and each domain family (kit F6), with the path cases of coin-lang S4. | S1 |
| Coalgebras | coalgebras (unfold) | The kit `unfold` goes into `List` with a `Nat` step limit (kit F7). That is not a final coalgebra. Proposal: coinductive families with a guarded `unfold` and a lazy `out` (O4). | S4 |
| Paths and loops | path/loops | The interval, `PathP`, `transp`, `hcomp`, Glue and `ua` of coin-lang 61f1c8e (coin-lang S1 to S3). | S1 |
| Quotients, QITs, HITs | quotients, QITs, HITs | Path constructors, square constructors, `S1`, `Trunc1`, `Trunc0` and `Quot A R` of coin-lang S4a to S4c. | S1 |
| QIITs, HIITs | QIITs, HIITs | Indexed families and mutual blocks (`and`) of orbit-lang S6 (6fa6a15, 8dd82a3, 8b11846), and the dependent eliminator of orbit-lang 676c7a8. | S2 |
| Higher kinded types | higher kinded types | A type operator is a term of `U -> U` (a Pi type into the universe). A family takes type parameters. There is no new former. | S1 |
| Finite types | (USER amendment, section 1) | `Fin n` of coin-lang 61f1c8e: the numerals, `finCase`, `finAll`, the Fin ring, `decEqFin`, `isSetFin`, and the Fin transport tables in JSON (O5). | S1 |

## 3. The no-irrelevance rule

A proof is data. A path is data. The kernel, the JSON writer and the
console program must keep them. These are prohibited:

- a universe with definitional proof irrelevance (`Prop` or `SProp`);
- UIP or axiom K, as an axiom or as a conversion rule;
- a conversion rule that makes two paths equal because they have the same
  type or the same end points;
- a groupoid law as a conversion (for example `p . sym p` to `refl`). A
  groupoid law is a 2-path;
- a JSON writer that erases a path or a proof;
- a console program that erases a path or a proof. Section 7 keeps the
  core terms, so a transport along `ua e` computes at run time.

These are permitted, because they do not identify proofs by their type:

- the CTT computation rules: the end point rules of `PathP`, the rules of
  `transp`, `hcomp`, Glue and the HIT eliminators, and uaβ;
- `Trunc1` and `Trunc0` as HITs. Their truncation constructors are path
  constructors: they add paths and they identify no terms by conversion;
- `isProp A` and `isSet A` as ordinary types (Pi types of paths);
- path eta, and the normal form of the interval (`~~r = r` and the De
  Morgan laws), as in coin-lang ruling R11.

## 4. The kernel route

The kernel is a port. It is not a new design.

- S1 ports the coin-lang kernel at 61f1c8e (coin-lang S8, closed):
  `src/front/*`, `src/json.c` and the library defs of
  `domain/domain.lang` (`J`, `transport`, `trans`, `Equiv`, `isoToEquiv`,
  `ua`, `uaArrow`, `S1`, `Trunc1`, `Trunc0`, `Quot`, `DecEq`, Hedberg).
  coin-lang and this repository come from the same kit (tcc-json), so the
  port is a copy of the kernel files and a removal of the coin domain
  (`FinSet`, `Rand`, `couple`, `Bag`, the Schnorr and graph isomorphism
  examples).
- S2 ports the indexed families, the mutual blocks and the dependent
  eliminator of orbit-lang S6 and S7. orbit-lang comes from the
  tcc-evm-contract kit, so S2 ports the diffs of its front files, not the
  files.
- The coin-lang `Fin n` builtin, `finAll`, `finCase`, the Fin ring and
  the `Fin` transport tables (coin-lang JSON rule 1) stay. The USER
  admitted `Fin` (section 1, amendment; O5).

## 5. The base types

The request gives the base types and no pure operations on them. This
plan reads it so: each base type has its introduction and elimination
forms, and the thirteen operations of section 6 are the only effects
(O6). The proposal keeps the pure operations to the minimum that the
section 6 operations need.

| Type | Request text | Values | Pure operations (proposal) | Open |
|---|---|---|---|---|
| `Text` | a text/bytes type that is UTF-8 compatible | A byte string. A literal in the source is UTF-8. `readFile` can give bytes that are not UTF-8. | `textAppend`, `textLength` (bytes), `textEq : Text -> Text -> Bool`, `textSlice`, `textUtf8 : Text -> Bool` | O7 |
| `Int64` | 64-bit integers | Two's complement, 64 bits. | `+`, `-`, `*` modulo 2^64; `div` and `rem` give `Option Int64` (`none` at a zero divisor); compare; `int64ToNat : Int64 -> Option Nat`, `natToInt64 : Nat -> Option Int64` | O8 |
| `Nat` | Natural numbers | The kit `zero`, `succ` and `fold`. The run time value has no bound (a big number in C). | literals, `natAdd`, `natMul`, `natSub` (truncated), compare, `natShow : Nat -> Text` | O9 |
| `Json` | a JSON type | A kernel family: `jnull`, `jbool`, `jnum`, `jstr`, `jarr (List Json)`, `jobj (List (Sigma Text Json))`. `fold` and paths work as for any family. | `jsonParse : Text -> Sum Text Json`, `jsonRender : Json -> Text` | O10 |
| `Log` | an append-only log type | A snoc list of `Json` entries. The only constructors are `logEmpty` and `logAppend : Log -> Json -> Log`. There is no remove, no update and no prepend. | `logFold`, `logLength` | O11 |

The name `Path` is the CTT path type. A filesystem path is a `Text`.

## 6. The base operations

### 6.1 Effects

The checker and `langc eval` never run an operation. A program describes
its effects as a value of `IO A`, and the console program runs that value.

Proposal (O3 (a)): `IO A` is the final coalgebra of the functor
`X |-> Sum A (Sigma (o : Op) (Resp o -> X))`, an interaction tree over the
signature of the thirteen operations. `pure` and `bind` make it a monad,
and `unfold` makes a loop (for example a read, ask, write loop at the
terminal). This uses only the formers of the request. The console runtime
walks the tree: at an `Op` node it runs the operation and gives the
response to the continuation. S4 (coinductive families) comes before S5.

Alternative (O3 (b)): `IO` is a primitive former with `pure`, `bind` and a
loop combinator. This needs no S4, but it adds a former that the request
does not name.

A program has `def main : IO Unit`.

S5 note (Q1 and Q2 (a)): the domain gives `IO A` as the cofamily of the
layer `IOF A` (domain/domain.lang). The layer has `ret`, `tau` and one
constructor for each operation: `readLineOp`, `writeOp` and `argsOp`. It
is not the `Sigma (o : Op) (Resp o -> X)` form above. S6 and S7 add one
constructor for each new operation. `tau` is a step with no operation:
`ioBind` gives a `tau` at the switch to `f a`, and `ioLoop` gives a `tau`
at each round. The domain defs `ioPure`, `ioMap`, `ioBind` and `ioLoop`
are guarded unfolds (Q4 and Q5).

### 6.2 The operations

Each failure is a value: `Sum Text R` gives `inl` with an error text.

| # | Name and type (proposal) | Request text | Run time (C, POSIX) | Open |
|---|---|---|---|---|
| 1 | `ollama : Text -> Json -> IO (Sum Text Json)` | call an Ollama endpoint and receive responses | HTTP/1.1 POST of the body to the endpoint path (for example `/api/chat`) at `OLLAMA_HOST`, default `127.0.0.1:11434`, on a TCP socket. No TLS. The result is a JSON array of each response object: one object when the body has `"stream": false`, one for each NDJSON line when it streams. | O12 |
| 2 | `listDir : Text -> IO (Sum Text Json)` | list the contents of a directory | `opendir` and `readdir`. An array of `{"name", "kind"}`, sorted by name, without `.` and `..`. | |
| 3 | `makeDir : Text -> IO (Sum Text Unit)` | make a directory | `mkdir` with the parents. No error when the directory is there. | O13 |
| 4 | `find : Text -> Text -> IO (Sum Text Json)` | find an item | Walk the root. Match each base name to a glob (`fnmatch`). An array of paths. Do not follow symbolic links. | |
| 5 | `move : Text -> Text -> IO (Sum Text Unit)` | move something from one place to another | `rename`. At `EXDEV`, copy and then remove the source. Refuse when the destination is there. | O13 |
| 6 | `readFile : Text -> IO (Sum Text Text)` | read a file | The bytes of the file. | |
| 7 | `copy : Text -> Text -> IO (Sum Text Unit)` | copy something from one place to another | A file, or a directory with its contents. Keep the mode bits. Refuse when the destination is there. | O13 |
| 8 | `search : Text -> Text -> IO (Sum Text Json)` | search for text | A fixed string (not a regular expression) under a root file or directory. An array of `{"path", "line", "text"}`. Skip a file with a NUL byte in its first 8 KiB. | O14 |
| 9 | `trash : Text -> IO (Sum Text Unit)` | move something to the trash | macOS: `rename` into `~/.Trash`, with a suffix at a name collision. Linux: the XDG trash (`files/` and `info/*.trashinfo`). Never `unlink`. | O15 |
| 10 | `diskUsage : Text -> IO (Sum Text Json)` | display filesystem disk usage | Proposal (a): `statvfs` of the filesystem that holds the path: `{"total", "free", "available"}` in bytes (as `df`). | O16 |
| 11 | `readLine : IO (Option Text)` | read a line from the terminal | One line of standard input without the newline. `none` at the end of the input. | |
| 12 | `write : Text -> IO Unit` | write something to the terminal | The bytes to standard output, then a flush. No newline is added. | O17 |
| 13 | `args : IO Json` | retrieve process arguments | An array of the arguments after the program name. | O18 |

The request has no file write, no delete, no process spawn and no network
other than Ollama. A `Log` goes out only through `write` (O11).

S9 amendment (S9 R1 (a), USER 2026-10-23):  one file write is
permitted.  The operation `appendLog : Text -> IO (Sum Text Unit)` adds
its text to the end of `HOME/.local/state/fsq/actions.log`.  It makes
each missing directory of `HOME/.local/state/fsq`.  It cannot write
another file, and it cannot truncate, replace or remove the log.  Each
other file write stays excluded.  `confirm` (S9 R2 (a)) writes its
prompt to `/dev/tty`.  That is terminal output, not a file write.
Section 10.4 gives the S9 operations.

S6a note (the S6 rulings Q1 to Q16 (a)): the operations 2, 4, 6, 8 and
10 are in. Each has one `IOF` constructor (`listDirOp`, `findOp`,
`readFileOp`, `searchOp`, `diskUsageOp`) and one domain def, with the
types of the table. The driver gives the keys of an object in this
order: `name`, `kind` (listDir); `path`, `line`, `text` (search);
`total`, `free`, `available` (diskUsage). A failure is `inl` of an error
text. OS errors use `OP: PATH: TEXT`, with the operation name, the failing
path and `strerror` for the error. A failed walk can name a descendant
of the root. Input validation uses its own detail text: a NUL byte in
the path gives `OP: the path holds a NUL byte`; a NUL byte in the glob
or an empty search text gives `OP: PATH: TEXT` (`formers/tcc-json.md`,
`## S6 shapes`). A walk does not follow a symbolic link (Q11).
`examples/fs.lang` has closed functions over sample responses (4 evals).
The terminal rows list-dir, find-glob, read-file, search-text and
disk-usage each run a console program on its own tree under
`build/fs/term/`. The JSON shapes are in `formers/tcc-json.md`,
`## S6 shapes`.

S7 note (the S7 rulings Q1 to Q18 (a)): the operation 1 is in. It has
one `IOF` constructor `ollamaOp` (path, body, next) and the domain def
`ollama : Text -> Json -> IO (Sum Text Json)`. The path starts with `/`
and holds no space or control byte (O12 (a)). The driver sends one HTTP/1.1
POST with 4 headers and `Connection: close` to `OLLAMA_HOST` (default
`127.0.0.1:11434`), then reads to the close (at most 64 MiB). The body
is chunked, sized by Content-Length, or the bytes to the close. A 2xx
status gives `inr` of a JSON array of each response object (one object
at `"stream": false`). A failure is `inl` of `ollama: URL: TEXT`: a
non-2xx status gives `STATUS: TEXT` with the `error` field or the raw
body; a bad line gives `line N: byte B: TEXT`; a cut body gives `the
stream ends before its end`. The console program has no timeout (Q9) and
ignores SIGPIPE (Q17). `examples/ollama.lang` has closed functions over
sample responses (4 evals). The terminal rows ollama-stream, ollama-chat,
ollama-refused and ollama-404 run against the forked mock of
`test/mock-ollama.c`. The shapes are in `formers/tcc-json.md`,
`## S7 shapes`.

## 7. The console program

`langc build PROG -o OUT` checks `PROG`, finds `main : IO Unit` and writes
the native executable `OUT`.

Proposal (O19 (a)): `langc` links libtcc (`~/.local/lib/libtcc.a`, TinyCC
0.9.28rc). It compiles one C unit in memory: the runtime (the evaluator,
the `IO` driver and the thirteen operations) and the checked core program
as data. The runtime uses the same evaluator as `langc eval`, so the
`transp`, `hcomp`, Glue and HIT rules compute at run time and no path is
erased (section 3). Alternative (O19 (b)): compile the core to C closures.
That is faster, and it is a later slice when (a) is too slow.

S5 note (Q7 and Q8 (a)): the executable does not hold the checked core
as data. make embeds each runtime unit as preprocessed text (`tcc -E`)
in build/runtime.c, and the program text is one more unit. At start, the
console program checks the program text again (with the checker of
`langc check`), then runs `main`. Thus langc needs no source tree at run
time. libtcc writes `OUT` with TCC_OUTPUT_EXE. The refusal codes of
`langc build` are BUILD_MAIN (no `main`), BUILD_MAIN_TYPE (`main` does
not convert with `IO Unit`) and BUILD_TCC (a libtcc error). At a run
time refusal, `OUT` writes the diagnostic on stderr, for example
EVAL_FUEL, OOM or IO_WRITE.

Exit status of `OUT`: 0 when `main` ends; 1 at a run time refusal (for
example the arena limit). An operation failure is a value, not an exit.

`langc check` and `langc eval` stay. The kit `build` verb writes the JSON
document of the instances; it becomes `langc json` and stays as a test aid
(O20).

## 8. Slices and gates

| Slice | Contents |
|---|---|
| S0 | This seed: the kit, the design, this plan. |
| S1 | The coin-lang kernel port (section 4). Remove the coin domain. DONE 2026-10-19: rulings K1 to K7 = (a), Fin admitted; `docs/STATUS.md`, section S1. |
| S2 | The orbit-lang indexed families, mutual blocks and dependent eliminator: QIITs and HIITs. DONE 2026-10-19: rulings Q1 to Q9 = (a); `docs/STATUS.md`, section S2. |
| S3 | The base span: remove the kit sample types that the request does not give, add `Text`, `Int64`, `Nat` (no bound), `Json` and `Log` with the section 5 operations. DONE 2026-10-20: rulings Q1 to Q9 = (a); `docs/STATUS.md`, section S3. |
| S4 | Coinductive families: guarded `unfold`, lazy `out` (O4). DONE 2026-10-20: rulings Q1 to Q10 = (a); `docs/STATUS.md`, section S4. |
| S5 | `IO`, the operation signature, `langc build` with libtcc, and the terminal operations 11 to 13. DONE 2026-10-20: rulings Q1 to Q12 = (a), Q-C1 = (a); gate examples 32, evals 163, json 32, path regressions 206, terminal 12; 13 of 13 mutants killed; `docs/STATUS.md`, section S5. |
| S6a | The filesystem read operations 2, 4, 6, 8 and 10 (`listDir`, `find`, `readFile`, `search`, `diskUsage`), tested in `build/fs/`.  Chunk A: the layer and the check refusals.  Chunk B: the driver and the path regressions.  Chunk C: the examples, the terminal rows, the mutants and the docs.  DONE 2026-10-21: rulings Q1 to Q16 = (a);  gate examples 33, evals 172, json 33, path regressions 239, terminal 17;  7 of 7 mutants killed (M1 to M7);  `docs/STATUS.md`, section S6a. |
| S6b | The filesystem write operations 3, 5, 7 and 9 (`makeDir`, `move`, `copy`, `trash`), tested in `build/fs/`, with the chunks A, B and C of S6a.  DONE 2026-10-21: gate examples 33, check 86, evals 179, json 33, path regressions 262, terminal environment 4, terminal 21;  5 of 5 driver mutants killed (M9 to M13;  M8 killed in chunk A);  the live macOS trash:  the USER probe outside the sandbox passed on 2026-10-21 (`unit`, rc 0, the file in ~/.Trash);  `docs/STATUS.md`, section S6b.  S6 CLOSED 2026-10-21:  13 of 13 mutants killed (M1 to M13);  `docs/STATUS.md`, section S6 close. |
| S7 | `ollama`, tested against a mock server in C that TinyCC builds, and a live probe when a local Ollama runs.  Chunk A: the layer and the check refusals.  Chunk B: the driver, the mock and the path regressions.  Chunk C: the example, the terminal rows, the mutants and the docs.  DONE 2026-10-22: rulings Q1 to Q18 = (a);  gate examples 34, check 88, evals 184, json 34, path regressions 300, terminal environment 6, terminal 25;  10 of 10 mutants killed (M1 to M10;  M4 against the live Ollama, USER ruling);  the live Ollama:  the USER probe outside the sandbox passed on 2026-10-22 (llama3.2:  generate, stream and chat each give an array, the last object `"done":true`, rc 0);  `docs/STATUS.md`, section S7.  S7 CLOSED 2026-10-22:  10 of 10 mutants killed (M1 to M10);  `docs/STATUS.md`, section S7, the close line. |
| S8 | Examples (a chat loop that keeps a `Log` transcript, a file organizer), mutants, docs.  Chunk A: the organizer and the example rows.  Chunk B: the chat example and the chat rows.  Chunk C: the mutants and the docs.  DONE 2026-10-22: rulings Q1 to Q15 = (a);  gate examples 36, check 88, evals 200, json 36, path regressions 301, terminal environment 9, terminal 31;  10 of 10 mutants killed (M1 to M10);  the live chat:  the USER probe agent-lang-work/S8-chat-probe.sh outside the sandbox passed on 2026-10-22 (llama3.2:  2 replies, a transcript of 4 entries (user, assistant, user, assistant), rc 0);  `docs/STATUS.md`, section S8.  S8 CLOSED 2026-10-22:  `docs/STATUS.md`, section Plan close, the close line.  The plan CLOSED 2026-10-22 (Q15 (a)):  `docs/STATUS.md`, section Plan close. |
| S9 | fsq, a local filesystem assistant as a guest program (section 10):  the operations 14 to 24 and the timeout variable, `examples/fsq.lang` and `make fsq`, a mock round trip and a USER live probe.  Chunk A1: the layer and the check.  Chunk A2: the driver part 1 and the tty and log seams.  Chunk A3: the walk operations, the chunk A mutants and the shapes.  Chunk B: fsq.lang and its evals.  Chunk C: the mock round trips, the live probe and the close.  KICKOFF 2026-10-23 on 06854bf:  rulings O-S9-1 to O-S9-7 = (a) (2026-10-24, section 1 and section 10.9). |

Each slice ends with `make check` GREEN, guest test files for each new
rule and refusal, and a mutant table (each mutant killed or recorded).
Each slice after S0 is a USER commit.

The plan end (S8 Q15 (a)):  S8 is the last row, and the plan is CLOSED
on 2026-10-22.  `docs/STATUS.md`, section `## Plan close`, gives the
counts of S1 to S8 and the mutant totals (96 of 96 killed).  The open
items at the close:

- O22 stays (b):  one arena for the whole run (section 9).  The chat
  request grows as the square of the rounds.
- The test mock reads at most 65535 bytes of a request (STATUS, S8
  chunk B, D2).
- No peak RSS measure in the sandbox (STATUS, S8 chunk B, D3).
- The S6 items with no test (STATUS, `## S6 close`, the open items).
- The USER live chat probe (Q14 (a)):  DONE 2026-10-22.
  agent-lang-work/S8-chat-probe.sh (outside the sandbox) passed with
  llama3.2:  2 replies, a transcript of 4 entries, rc 0 (STATUS,
  `## Plan close`, the close line).

S9 opens the plan again (USER ask, 2026-10-23):  the S9 row and
section 10.

## 9. Open items

Each item gives the proposal first.

- O1 Name: agent-lang. Rename before S1 if the USER prefers another name.
- O2 Kernel home: this repository. lang-template stays without a cubical
  kernel.
- O3 Effects: (a) `IO` as the final coalgebra of the operation signature;
  (b) a primitive `IO` former.
- O4 Coalgebras: (a) coinductive families with a guarded `unfold`; (b) keep
  the kit `unfold` with a step limit only (then O3 must be (b)).
- O5 `Fin n`: (a) remove it with the coin domain; (b) keep it as a library
  family over `Nat`. RULED (USER, 2026-10-18): neither. Keep the coin-lang
  `Fin n` builtin and its operations (section 1, amendment).
- O6 Pure operations: (a) each base type has its introduction and
  elimination forms and the section 5 minimum; (b) no pure operation that
  the request does not name.
- O7 `Text`: (a) one byte type, UTF-8 literals, a validity test; (b) a
  `Text` that is always valid UTF-8 and a separate bytes type (the request
  names one type).
- O8 `Int64`: (a) arithmetic modulo 2^64, `Option` at a zero divisor;
  (b) checked arithmetic that gives `Option` at each overflow.
- O9 `Nat`: (a) no bound at run time; (b) 64-bit, with a refusal at
  overflow.
- O10 JSON numbers: (a) a number is an `Int64` when it is an integer that
  fits, else its decimal text; (b) every number is its decimal text.
- O11 `Log`: (a) entries are `Json`; (b) `Log A` for each type `A` (a type
  former, not a base type).
- O12 `ollama`: (a) any endpoint path, the array of each response object;
  (b) `/api/chat` only.
  S7 note (Q2 (a)): (a) is in with S7 (`docs/STATUS.md`, section S7).
- O13 Overwrite: (a) `move` and `copy` refuse an existing destination, and
  `makeDir` makes the parents; (b) they replace it.
- O14 `search`: (a) a fixed string; (b) a regular expression (POSIX
  `regcomp`).
- O15 `trash` on Linux: (a) the XDG trash; (b) macOS only.
- O16 Disk usage: (a) the filesystem that holds the path (`df`);
  (b) the size of the path and its contents (`du`); (c) both, in one
  object.

S6b note (O13 to O16, all (a)): O14 and O16 are in since S6a. O13 and
O15 are in with S6b. `makeDir` makes the parents and gives no error when
the directory is there. `move` and `copy` do `lstat` of the destination
first and refuse it with `OP: TO: File exists`. At `EXDEV`, `move`
copies with the mode bits, then removes the source. `copy` copies a
link as a link and refuses a destination in the source tree. `trash`
uses `HOME/.Trash` on macOS (a collision gives `NAME 2.EXT`) and the
XDG trash on Linux (`files/` and `info/NAME.trashinfo`). A new trash
directory has mode 0700, also under umask 0777. These are not tested:
an empty `makeDir` path, a failed copy leg of an `EXDEV` move, an
`EXDEV` move into its own tree, the kind text and the no HOME text
(`docs/STATUS.md`, section S6b, chunk B, D1, D3, D4 and D5).
- O17 `write`: (a) standard output only; (b) also standard error.
- O18 `args`: (a) the arguments after the program name; (b) all.
- O19 Output: (a) libtcc in `langc`, the runtime evaluator in the
  executable; (b) the core compiled to C closures.
- O20 The kit `build` verb: (a) rename it to `langc json`; (b) remove it.
- O21 Bisimulation: (a) no path from a bisimulation; two unfolds convert
  only when their steps and their seeds convert (S4 Q5); (b) a rule that
  gives a path from a bisimulation.
- O22 The arena at run time: (a) reclaim the arena between two
  operations; (b) keep one arena for the whole run. Now (b) (S5 Q6 (a)):
  the 1 GiB arena stays, and a long run can stop at the arena limit (OOM,
  exit 1). The terminal test `spin` is a `tau` loop with no operation
  (`unfold (fun (u : Unit) => tau Unit Unit u) unit`). It stops with
  `OOM: main: the arena limit is reached` after about 1 s, before the
  budget of 20000000 steps ends (S5 Q-C1 (a), STATUS D11). A reclaim at
  each `tau` can give EVAL_FUEL for `spin`. A reclaim only at an
  operation does not, because `spin` has no operation.
- O23 The EVAL_FUEL text: (a) the text gives the budget of the run;
  (b) the text gives EVAL_FUEL_STEPS. Now (b): the text says `more than
  20000000 steps` at each budget, and `io_run` at budget 290 gives the
  same text. Only the path regressions use a budget other than
  EVAL_FUEL_STEPS (STATUS, S5 chunk B).

## 10. S9 fsq

### 10.1 The request

The USER asked in session claude10 (2026-10-18 to 2026-10-23).  The
first line, verbatim:  "Can you help me setup a SLM specialized for
working with filesystems so that I can query it locally to ask questions
about and do things with my filesystem?"

sole-comb and mechanism-lang were ruled out first.  They have no guest
IO:  `run` is pending in sole-comb;  a mechanism-lang guest gives one i31
Nat, emits no Wasm import, and has String at M1.  Then the USER said,
verbatim:  "Instead, how about we have agent-lang handle it?"

### 10.2 Rulings and defaults

Section 1, `### USER ruling (S9)`, gives the USER rulings:  the model
size, the guest program, S9 R1 (a) `appendLog` and S9 R2 (a) `confirm`.

The USER heard these defaults and did not object:

- The program is `examples/fsq.lang`.  The make target `fsq` builds
  `build/fsq`.
- The first model is `llama3.2:latest` (2.0 GB, pulled, the model of the
  S8 live probe).  Gemma 4 E4B is out (5 to 6 GB).

The Ollama state on 2026-10-23:  Homebrew had 0.40.9, but the old 0.20.5
server ran, thus `ollama pull qwen3.5:4b` failed with 412.  `brew
services restart ollama` fixed it (the launchd label is now
`sh.brew.ollama`).  `qwen3.5:4b` is pulled:  4.5B parameters, nvfp4,
4.0 GB on disk, the capabilities completion, vision, thinking and tools,
thinking on by default, context length 262144.  Its loaded size is not
measured.  The weights alone are at the 4 GB rule before the KV cache
(O-S9-6).

### 10.3 The program

`fsq QUESTION` asks one question and stops.  The options are `--model
NAME` (O-S9-6) and `--root DIR` (default HOME, O-S9-1).

The loop has at most 8 steps.  Each step sends one POST to `/api/chat`
with the model, the messages, the 9 tool definitions, `"stream": false`,
`"think": false`, `"options": {"num_ctx": 8192}` and `"keep_alive":
"5m"`.  When the reply has `tool_calls`, fsq runs each call, adds the
assistant message and one `tool` message for each result, and sends the
next step.  A reply with no `tool_calls` gives the answer on standard
output.  At the cap, fsq writes `fsq: stopped after 8 steps` and the
last text.

A tool result keeps at most 50 entries or about 4 KB, with a note that
gives the count of the dropped entries or bytes.  A cut moves back to a
UTF-8 boundary (`textUtf8`), because the request body must be valid
UTF-8 JSON.  A file that is not UTF-8 gives the note `binary file, N
bytes`.

The model tools (9):

| Tool | Kind | Operations |
|---|---|---|
| `list_dir(path)` | read | `realPath`, `listDir`, `stat` of each kept entry |
| `find(root, name_glob, min_size, modified_within, max_depth)` | read | `realPath`, `now`, `findMax` |
| `read_file(path, max_bytes)` | read | `realPath`, `stat`, `readFileMax` |
| `search_text(root, needle, max_hits)` | read | `realPath`, `searchMax` |
| `disk_usage(root, max_depth)` | read | `realPath`, `treeSize` (O-S9-7) |
| `make_dir(path)` | change | `realPath`, `confirm`, `makeDir`, `appendLog` |
| `move(src, dst)` | change | `realPath`, `confirm`, `moveExcl`, `appendLog` |
| `copy(src, dst)` | change | `realPath`, `confirm`, `copy`, `appendLog` |
| `trash(path)` | change | `realPath`, `confirm`, `trash`, `appendLog` |

v0 has no write_file tool and no shell tool.  `move` does not replace a
destination and does not cross a volume.  `copy` does not replace a
destination.  `trash` moves into the trash and never deletes.

The policy (fsq does each check):

- The allowed root is `--root` or HOME, after `realPath`.  Each path from
  the model goes through `realPath` first.  fsq refuses a path that is
  not the root or under it.
- The denylist, for reads and changes:  the folders `HOME/.ssh`,
  `HOME/.aws`, `HOME/.gnupg` and `HOME/Library/Keychains`, and the base
  names `.env*`, `*.pem`, `id_rsa`, `id_dsa`, `id_ecdsa`, `id_ed25519`,
  `*.p12` and `*.pfx`.  fsq removes each denied path from the results
  of `listDir`, `findMax`, `searchMax` and `treeSize`.  O-S9-2 also
  gives the denylist to the host walk.
- A change shows its operation with the resolved absolute paths in the
  `confirm` prompt, for example `fsq: trash /Users/u/a.txt? [y/N] `.
  The change runs only when `confirm` gives true.  A refused change
  gives the model the text `the user declined`.
- After each confirmed change, `appendLog` adds one JSON line `{"time",
  "op", "paths", "result"}`, with the result `ok` or the error text.  A
  log failure goes to standard output and to the model.

### 10.4 The new operations

The survey of 2026-10-22 (on 06854bf) found 9 gaps:  `stat`,
`realPath`, a bounded read, caps on `search`, `now`, an exclusive move,
the Ollama timeout, `appendLog` and `confirm`.  The kickoff adds three:
`findMax` (`find` has no depth and no cap, and the `find` tool has a
depth;  O-S9-2), `treeSize` (O-S9-7 (a)) and `getEnv` (O-S9-1 (a)).
Each operation gets one `IOF` constructor after `ollamaOp`, thus each old
fold arm keeps its place (S7 Q1).  Each has one domain def.  A failure
is `inl` of `OP: PATH: TEXT` (S6 Q12).

| # | Name and type | Run time (C, POSIX) | Open |
|---|---|---|---|
| 14 | `stat : Text -> IO (Sum Text Json)` | `lstat`.  `{"kind", "size", "mtime"}`:  the S6 Q16 kind, `st_size` in bytes, `st_mtime` in seconds after the epoch. | O-S9-5 |
| 15 | `realPath : Text -> IO (Sum Text Text)` | `realpath(3)` of the longest leading part that exists, then the other components as given.  A `.`, `..` or empty component in that rest gives `inl`. | |
| 16 | `now : IO Int64` | `clock_gettime(CLOCK_REALTIME)`, seconds after the epoch. | |
| 17 | `readFileMax : Text -> Int64 -> IO (Sum Text Text)` | `open` with `O_NOFOLLOW`, then at most N bytes.  A negative N or an N above 16 MiB gives `inl`. | |
| 18 | `findMax : Text -> Text -> Json -> IO (Sum Text Json)` | The `find` walk with the walk options.  `{"hits": [{"path", "kind", "size", "mtime"}], "files", "cut"}`. | O-S9-2, O-S9-3 |
| 19 | `searchMax : Text -> Text -> Json -> IO (Sum Text Json)` | The `search` rules with the walk options.  A file above `maxFileBytes` is not read.  `{"hits": [{"path", "line", "text"}], "files", "skipped", "cut"}`.  A hit text stops at 240 bytes. | O-S9-2, O-S9-3 |
| 20 | `treeSize : Text -> Json -> IO (Sum Text Json)` | The walk with the walk options.  The bytes of each directory to `maxDepth`:  `st_blocks` times 512 of each entry under it, on one device (as `du -x`).  `{"dirs": [{"path", "bytes", "files"}], "files", "cut"}`, the largest first. | O-S9-7 |
| 21 | `moveExcl : Text -> Text -> IO (Sum Text Unit)` | macOS `renamex_np` with `RENAME_EXCL`;  Linux `renameat2` with `RENAME_NOREPLACE`.  `EXDEV` gives `inl` (no copy leg).  `move` stays as S6 Q3 and Q4. | |
| 22 | `appendLog : Text -> IO (Sum Text Unit)` | S9 R1 (a).  `open` of `HOME/.local/state/fsq/actions.log` with `O_WRONLY`, `O_APPEND`, `O_CREAT`, `O_NOFOLLOW` and mode 0600, then one `write`.  It makes each missing directory with mode 0700.  No HOME gives `inl`. | |
| 23 | `confirm : Text -> IO Bool` | S9 R2 (a).  `open` of `/dev/tty` with `O_RDWR` and `O_NOCTTY`, write the prompt, read one line of at most 256 bytes.  `y` or `yes` (with the newline removed) gives true.  Each other case gives false. | |
| 24 | `getEnv : Text -> IO (Option Text)` | `getenv(3)`.  `none` when the name is not set. | O-S9-1 |

The Ollama timeout is not an operation.  `rt_main.c` reads one
environment variable into `IoEnv.ollama_timeout_ms` (O-S9-4).  This
changes S7 Q9 (no timeout in the console program).

The walk options (18 to 20) are one JSON object.  A missing key takes
its default.  An unknown key, a value that is not an integer, a negative
value or a value above its ceiling gives `inl`.

| Key | Meaning | Default and ceiling |
|---|---|---|
| `maxDepth` | the deepest level under the root that the walk enters | O-S9-3 |
| `maxHits` | the most hits in the result | O-S9-3 |
| `maxFiles` | the most entries that the walk looks at | O-S9-3 |
| `maxFileBytes` | the largest file that `searchMax` reads | O-S9-3 |
| `minSize` | `findMax` only:  the smallest `size` of a hit | 0, none |
| `minMtime` | `findMax` only:  the earliest `mtime` of a hit | 0, none |
| `skipPaths` | absolute folders that the walk does not enter | O-S9-2 |
| `skipNames` | base name globs that the walk does not list or enter | O-S9-2 |

A walk does not follow a symbolic link (S6 Q11).  When a cap stops the
walk, `cut` is true.  The paths are in byte order (S6 Q10).

The test seams.  `IoEnv` gets `tty_fd` (-1:  open `/dev/tty`) and
`log_path` (from HOME at start).  A path regression gives `tty_fd` one
end of a socket pair that holds the answer, then reads the prompt from
the other end.  A path regression gives `log_path` a path under
`build/fs/pr/`.  No path regression runs `confirm` with `tty_fd` -1.
The S6b EXDEV seam also drives `moveExcl`.  `test/terminal.c` calls
`setsid` in each child.  Thus a child has no controlling terminal,
`confirm` gives false, and a `make check` in an interactive terminal
does not wait for an answer.

### 10.5 Chunks

Each chunk is one USER commit.  Chunk A is three sessions, as in S6a
and S6b.  The counts below are for each O-S9 item at (a).

- A1, the layer and the check:  the 11 `IOF` constructors, the domain
  defs, the `ioBind` arms, the check refusal rows, and closed evals in
  `examples/io.lang` and `examples/fs.lang`.  No driver change.
- A2, the driver part 1:  `stat`, `realPath`, `now`, `readFileMax`,
  `moveExcl`, `appendLog`, `confirm`, `getEnv` and the timeout variable,
  the `tty_fd` and `log_path` seams, `setsid` in `test/terminal.c`, the
  path regressions, the terminal rows, and the mutants M1 to M11.
- A3, the driver part 2:  the walk options, `findMax`, `searchMax`,
  `treeSize`, the path regressions, the terminal rows, the mutants M12
  and M13, `formers/tcc-json.md` `## S9 shapes`, and STATUS `## S9`
  chunk A.
- B, the program:  `examples/fsq.lang` (the tool definitions, the loop,
  the policy, the cut, `confirm`, `appendLog`), the make target `fsq`,
  evals of the closed parts (the request, the `tool_calls` parse, the
  root check, the denylist, the cut), and the mutants M14, M15 and M18.
  A tool argument can be a JSON number or a string of digits
  (`jsonParse`).
- C, the round trips and the close:  a mock script in
  `test/mock-ollama.c` (one `tool_calls` reply, then a text reply), the
  terminal rows fsq-read, fsq-trash-declined and fsq-cap, one path
  regression with a `tty_fd` that answers `y` (the file goes to the
  trash root and the log has one line), the mutants M16 and M17, the
  docs (README, the S9 row, STATUS), and the USER live probe
  `agent-lang-work/S9-fsq-probe.sh` with llama3.2.  The probe runs
  outside the sandbox, because a connection to the local Ollama needs a
  sandbox bypass.  Then the close.  Each fsq request to the mock stays
  under its limit of 65535 bytes (STATUS, S8 chunk B, D2), or chunk C
  makes the limit larger (test code only).

### 10.6 Gate targets

The S8 close counts:  examples 36, check 88, evals 200, json 36, json
refusals 4, regressions 6, printer regressions 2, path regressions 301,
terminal environment 9, terminal 31.  These are the least S9 counts at
each O-S9 item (a).  The build records the exact counts.

| Gate | Target | From |
|---|---|---|
| examples | 37 | `fsq.lang` |
| check | 99 | one refusal row for each new operation (11) |
| evals | 221 | 11 for the new operations, 10 for `fsq.lang` |
| json | 37 | `fsq.lang` |
| path regressions | 340 | 3 for each new operation (33), 5 for the walk options, 1 fsq row |
| terminal environment | 11 | the log HOME, the timeout variable |
| terminal | 47 | 1 for each new operation (11), confirm-pipe, timeout-bad, 3 fsq rows |
| mutants | 18 of 18 killed | section 10.7 |

Each chunk also ends with `make -B check` GREEN, `check-clang` rc 0,
`git diff --check` clean, no em-dash, and each run under 4 GB.

### 10.7 Mutants

| M | Chunk | Change | Killed by |
|---|---|---|---|
| M1 | A2 | `confirm` takes each answer that starts with `y` | path regression `confirm yep` (false) |
| M2 | A2 | `confirm` gives true when `/dev/tty` does not open | terminal row confirm-no-tty |
| M3 | A2 | `confirm` reads standard input | terminal row confirm-pipe (`y` piped, false) |
| M4 | A2 | `appendLog` opens with `O_TRUNC`, not `O_APPEND` | path regression with two appends (two lines) |
| M5 | A2 | `appendLog` has no `O_NOFOLLOW` | path regression with a link as the log (`inl`) |
| M6 | A2 | `moveExcl` is a plain `rename` | path regression onto a file that is there (`inl`, both files kept) |
| M7 | A2 | `moveExcl` copies at `EXDEV` | path regression with the EXDEV seam (`inl`, the source kept) |
| M8 | A2 | `readFileMax` ignores N | path regression, N 4 of a 10 byte file |
| M9 | A2 | `realPath` is lexical only | path regression with a link out of the root |
| M10 | A2 | `stat` uses `stat`, not `lstat` | path regression on a link (kind `link`) |
| M11 | A2 | the timeout variable is not read | terminal row with a mock that stalls and the variable at 200 |
| M12 | A3 | the hit cap lets one more hit in | path regression, `maxHits` 2 of 3 (2 hits, `cut` true) |
| M13 | A3 | the walk ignores `skipPaths` | path regression with a hit in a skipped folder |
| M14 | B | the root check before `realPath` (lexical) | fsq eval with a link out of the root (refused) |
| M15 | B | no denylist on the `findMax` result | fsq eval with `HOME/.ssh/id_rsa` in the hits (dropped) |
| M16 | C | a change runs with no `confirm` | terminal row fsq-trash-declined (the file stays) |
| M17 | C | the step cap is 9 | terminal row fsq-cap (the mock counts 8 requests) |
| M18 | B | no cut | fsq eval with 60 entries (50 kept, the note) |

M11 needs a stall mode in `test/mock-ollama.c` when it has none (test
code only).

### 10.8 Builder calls

These are the builder's calls.  The USER did not rule them.

- New operations, not changes to old ones.  `readFile`, `find`, `search`
  and `move` stay as S6 rules them, thus the S6 rows and the old
  examples stay.
- `realPath` resolves the longest leading part that exists, because a
  destination is not there yet.
- `realPath` and then the operation is not atomic:  a link that changes
  between the two can take a path out of the root.  v0 accepts this (a
  local tool for one user).  `readFileMax` opens with `O_NOFOLLOW`.
- `confirm` compares exact bytes:  `Y` and `YES` give false (S9 R2 names
  only `y` and `yes`).
- The denylist adds `id_dsa`, `id_ecdsa`, `*.p12` and `*.pfx` to the
  requirement list.  It does not hold `*.key`, because macOS Keynote
  files use that name.
- `appendLog` writes the text as given;  fsq adds the newline.  fsq logs
  each confirmed change with its result, also a failure.
- `treeSize` counts a hard link at each name (`du` counts it once).
- `listDir` has no cap;  fsq cuts its result to 50 entries.
- No install target:  the USER copies `build/fsq`.

### 10.9 Open items

Each item gives the proposal first.

- O-S9-1 The HOME source:  (a) a new operation `getEnv : Text -> IO
  (Option Text)` (24);  fsq reads `HOME` only, and `--root` is optional;
  (b) the arguments only:  `fsq --home DIR --root DIR QUESTION`, both
  required, no new operation;  (c) a narrow operation `home : IO (Option
  Text)`.
- O-S9-2 Denied folders in a walk:  (a) the host walk takes `skipPaths`
  and `skipNames` (the walk options), and fsq gives them the denylist;
  fsq also filters the results again;  (b) fsq filters the results
  only;  the host walks into the denied folders and reads their files
  (the model does not see them, but the walk time and the arena grow).
- O-S9-3 The cap values (the walk options):  (a) `maxDepth` default 8,
  ceiling 64;  `maxHits` default 50, ceiling 1000;  `maxFiles` default
  20000, ceiling 200000;  `maxFileBytes` default 1 MiB, ceiling 16 MiB;
  a hit text stops at 240 bytes;  fsq clamps `max_hits` and `max_depth`
  from the model to the defaults;  (b) fixed values in C and no options.
- O-S9-4 The timeout:  (a) the variable `AGENT_LANG_OLLAMA_TIMEOUT_MS`;
  not set gives 300000 (5 minutes) for each console program;  `0` gives
  no timeout;  a value that is not a decimal from 0 to 86400000 stops
  the program before `main` (exit 1, `IO_ENV: NAME: TEXT`);  (b) the same
  name, but not set gives no timeout (S7 Q9 stays).
- O-S9-5 `stat`:  (a) `{"kind", "size", "mtime"}` from `lstat`;  (b) (a)
  with `mode` and `nlink`;  (c) all `lstat` fields.
- O-S9-6 The model:  (a) `llama3.2:latest` stays the default.
  `qwen3.5:4b` runs only after one measure:  the USER loads it with
  `num_ctx` 8192, reads its size from `ollama ps`, then rules on the 4 GB
  rule.  Each request sends `"think": false`, because qwen3.5 thinks by
  default.  The live probe checks that llama3.2 accepts `"think": false`
  (hypothesis:  Ollama refuses only `true` for a model with no thinking);
  (b) `qwen3.5:4b` is the default now, with no measure.
- O-S9-7 Disk usage of each folder (the `disk_usage` tool):  (a) the
  host operation `treeSize` (20);  (b) fsq walks with `listDir` and
  `stat`:  one operation for each entry, the arena is never reclaimed
  (O22 (b)), and HOME can hold 10^5 to 10^6 entries;  (c) v0 gives the
  `diskUsage` totals only.

The USER rules with one line:  `RULINGS: O-S9-1=a O-S9-2=a O-S9-3=a
O-S9-4=a O-S9-5=a O-S9-6=a O-S9-7=a` (or other letters).

RULED 2026-10-24 (S9 chunk A1):  each item is (a) (section 1, `### USER
ruling (S9)`).  Sections 10.3 to 10.7 stay as written.

- O-S9-8 A folder that the walk cannot open (STATUS A3 D10;  macOS TCC
  gives EPERM for some folders in HOME):  (a) the walk (`findMax`,
  `searchMax`, `treeSize`) lists a folder under the root that opendir
  refuses with EACCES or EPERM, but does not enter it, as a skipPaths
  folder;  no response field changes;  a root that opendir refuses still
  gives `inl`;  (b) the walk error stays `inl` (S6), and fsq gives
  skipPaths for each such folder.

RULED 2026-11-20 (S9 chunk B):  (a) (STATUS `### Chunk B`, D2).
