# agent-lang status

> Write here: one paragraph. Say which milestone the build implements, and
> which milestone it does not complete yet.

## Implemented

> Write here: one item for each feature that works. Name the former (F1 to
> F15), the core type or the core operation.

- <feature>.

## Remaining M0 work

> Write here: one numbered item for each missing feature. Say what each item
> needs first.

1. <work item>.

## Known limits

> Write here: one item for each limit of the current build, with its cause
> (a fuel budget, a host limit, a stack size).

- <limit>.

## Internal boundaries

> Write here: one paragraph for each module group. Say which module holds
> which job, which tests check which tables, and which types a program
> cannot use.

## S1: the coin-lang kernel port (2026-10-19)

S1 ports the coin-lang kernel at 61f1c8e: the interval, `PathP`, `transp`,
`hcomp`, Glue, `ua`, path constructors, `S1`, `Trunc1`, `Trunc0`, `Quot`,
`Fin`, `decEqFin` and `decEqNat`. The USER rulings for the build are K1 to
K7, each (a): K1 keep the kit `Flag` until S3; K2 the builtins `Empty` and
`absurd` replace `Fin 0` in the refutation type; K3 Fin-free rewrites (moot
after the Fin amendment); K4 the kit files take the non-Fin coin edits; K5
port `test/path-regressions.c` with a count line; K6 `dec-json-function`
uses `decEqNat`; K7 keep the coin `Fin` surface as it is. The USER admitted
`Fin` after the kickoff (`docs/PLAN.md`, section 1). The cut rules are
FinSet, Rand, couple, Bag, carrierSum and fiberMatch.

### Gate

| Suite | Count |
|---|---|
| examples | 20 checked, 0 failed |
| parse refusals | 11 |
| check refusals | 60 |
| evals | 48 |
| json builds | 20 |
| build refusals | 3 |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 67 checked, 0 failed (82 coin cases, 17 cut, 2 review cases) |

### Mutants

Each mutant is one edit, `make -B check`, then a restore that `shasum`
confirms. A kill at domain load means that every file fails at the same
domain definition before a guest test runs.

| Id | Site and edit | Result |
|---|---|---|
| M1 | `src/front/eval.c` `ival_neg`, the literal flip `^ 1u` to `^ 0u` | KILLED at domain load: SYSTEM_OVERLAP at the `Trunc1` boundary in every file |
| M2 | `src/front/eval.c` `path_apply`, the i0 end `return a;` to `return b;` | KILLED at domain load: SYSTEM_OVERLAP at the `Trunc0` boundary in every file |
| M3 | `src/front/eval.c` transp, `ival_is_end(face, 1)` to `ival_is_end(face, 0)` | KILLED at domain load: PATH_END at `JRefl` in every file |
| M4 | `src/front/eval.c` hcomp, `ival_is_end(face, 1)` to `ival_is_end(face, 0)` | KILLED at domain load: PATH_END at `trans` in every file |
| M5 | `src/front/eval.c` `if (!glue_true` to `if (glue_true` | KILLED at domain load: PATH_END at `ua` in every file |
| M6 | `domain/domain.lang` `ua`, `~i -> pack A e` to `~i -> pack B (idEquiv B)` | KILLED at domain load: PATH_END at `ua` in every file |
| M7 | `src/front/eval.c` fold at a path constructor, the stored end `val_iend(m, side)` to `val_iend(m, 0)` | SURVIVED: `make check` exit 0 |
| M8 | `domain/domain.lang` `squash1`, `i -> squashTo` to `i -> squashFrom` | KILLED: `examples/trunc.lang` `sq1` PATH_END, the eval `trunc truncAt`, the golden `trunc.json` |
| M9 | `src/front/eval.c` `fin_add`, the wrap `x >= k - y ? x - (k - y) : x + y` to `x + y` | KILLED: `examples/circle.lang`, `equiv.lang`, `glue.lang`, `quot.lang`, `trunc.lang`, `univ.lang` PATH_END; `test/check/ua-not-refl`; three evals |

M1 to M6 die before a guest test runs, so they do not meet the kickoff
standard (a kill from a guest test or a path regression). A weaker edit per
rule, one that the domain definitions do not use, is an S2 item. M7 is a
survivor: no test observes the ends that the fold stores for a path
constructor at a neutral interval (hypothesis: the tests fold `spin`,
`squash1` and `quotEq` only at closed ends, where the constructor reduces
first). A guest test for S2: a `Quot` fold with distinct ends under a
neutral interval, with a check of the i1 end.

### Builder deaths

The chunk A builder (wf-builder) died at launch twice on the API safeguard
classifier: Fable `req_011CgBAHrpn3NXSWJ8ZQ7QGE` and opus
`req_011CgBALrYk3Eurw3xY5qq4G`. The USER ruled a hand build in the main
loop (sessions 2 to 4).

### Carry-over items

- The ported comments keep the donor slice and ruling citations ("S4a,
  rulings R1, R2", "S5b item 7", "O11"). The name sweep does not flag them.
  A comment sweep is a USER call.
- `examples/equality.lang` line 1 names transport, and that def is gone.
- Chunk C changed `refute_core` from `Fin 0` to `Empty` (K2 on the eval
  side): the path regression `decEqFin inr round-trips` caught the
  mismatch with the check side.
- S4 chunk C: the printer drops a typed identity in the body of an
  `unfold` step. The printed form of `colist.lang` `three` does not check
  again (`TYPE_INFER: nil needs a declared type List A`), thus `three` has
  no eval row.

### Review fixes

`decEqNat` refutations now select `Unit` or `Empty` with `flagIf`, matching
the `Flag` result of `natEq`. The new source round-trip regression failed
before the fix and passes after it.

Formal `hcomp` JSON retains its tube as source syntax alongside the face
and base. Previously, two circle paths with different tubes serialized
identically even though their transports returned 1 and 2. A new regression
requires distinct JSON for these distinct paths.

## S2: the orbit-lang QIIT and HIIT port (2026-10-19)

S2 ports the orbit-lang indexed families, mutual blocks and the family
eliminator from the donor commits 6fa6a15, 8dd82a3, 8b11846 and 676c7a8
(the diffs of the front files, not the files). The USER rulings Q1 to Q9
are each (a) (`docs/PLAN.md`, section 1). Chunk C writes this section in
full.

### Chunk A: grammar, core and check

Chunk A adds the grammar (`and`, the index telescope, the constructor
result, `elim`), the core fields and the Op `OP_ELIM`, the check of
indexed families, blocks, block folds and the eliminator, the domain
families `Vec` and the `Charter`/`Ratified` block, 6 check rows and 15
path regression cases. The eval of the folds and of `elim` is chunk B:
eval.c has `varied_arity`, `transp_data`, `block_ctors` and a `stuck_elim`
stub only.

| Suite | Count |
|---|---|
| examples | 20 checked, 0 failed |
| parse refusals | 11 |
| check refusals | 66 |
| evals | 48 |
| json builds | 20 |
| build refusals | 3 |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 82 checked, 0 failed |

Check rows (test/check, each TYPE_MISMATCH): indexed-fold-missing-case (a
Vec fold with the vnil and vcons cases and no vswap case),
block-fold-target (a Charter block fold with one target),
block-fold-missing-case (a Charter block fold without the ratify case),
elim-family-count (a Vec elim with two cases), elim-motive-index (a Vec
elim whose motive has no index binder), elim-block (an elim on a Charter
value, Q7 (a)).

Path regression cases (test/path-regressions.c, cases 68 to 82): an end
at another index (HIT_INDEX), a constructor without a result (HIT_INDEX),
a result head that is not the family (HIT_INDEX), a header that names a
later sort (BLOCK_ORDER), a field that names a later sort (accepted), a
block fold with an extra argument before the value (TYPE_MISMATCH), a
header fold of the sort under check (HIT_BOUNDARY), the block universe at
Type 0 (TYPE_MISMATCH) and at Type 1 (accepted), two higher-order index
telescopes (accepted), a block fold with the same parameter telescope
(accepted) and with a different one (TYPE_MISMATCH), a partial family
eliminator (accepted), mixed motive annotations (accepted).

Deviations:
- Method: the check.c diffs of 6fa6a15, 8dd82a3 and 676c7a8 went in by
  `patch -p1 -F3`, the rejects by hand. The 6fa6a15 `check_family`
  rewrite and the 676c7a8 `rule_elim` are hand-built: the orbit rule also
  covered `Sum` and `Unit`, which agent-lang does not have, so
  `elim_domain` has the family case only.
- The builtin table row of `elim` has `OP_FAMILY` in its `result` field.
  `RULE_ELIM` never reads that field: the result type of an `elim` comes
  from the motive. The field is a placeholder, not a rule input.
- A block sort under `elim` is refused by the generic `rule_elim` text
  ("elim needs a motive on a domain family outside a block"), as in
  orbit: only a family outside a block reaches `elim_on_family`.
- The 20 JSON goldens did not change when `Vec` and the block entered
  domain.lang, so no golden was regenerated.
- The orbit L/R row ("the same parameter telescope") checks its two folds
  and does not reduce them here: the block fold eval is chunk B.
- In the regression texts the orbit `Unit` and `unit` are `Nat` and `0`,
  and the orbit `Size`, `sz0` and `szS` are `Nat`, `0` and `succ`. The
  orbit `state` rows and `Prop` rows are dropped (no state, Q4 (a)).

### Chunk B: eval folds and elim

Chunk B ports the eval of the indexed and block folds (donor commits
8dd82a3 and 6fa6a15) and of the family eliminator (donor commit 676c7a8)
into `src/front/eval.c`. It adds 1 check row and 11 path regression cases.
`stuck_elim` is no longer a stub.

| Suite | Count | Change |
|---|---|---|
| examples | 20 checked, 0 failed | none |
| parse refusals | 11 | none |
| check refusals | 67 | 66 -> 67 |
| evals | 48 | none |
| json builds | 20 | none |
| build refusals | 3 | none |
| regressions | 6 | none |
| printer regressions | 2 | none |
| path regressions | 93 checked, 0 failed | 82 -> 93 |

Kickoff row (S2-kickoff.md, section 7, chunk B): eval.c has the 8dd82a3
hunks (`block_ctors`, `fold_res`, `field_sort`, `stuck_fold`, the base of
`fold_family`, `fold_path_field`, `fold_hcomp`, the targets first in
`print_value`) and the 676c7a8 hunks (`reduce_elim`, `stuck_elim`,
`elim_at`, `elim_path`, `elim_square`, `elim_family`, the `kan_apply`
branches, `reduce_op`). The new check row is elim-path-case (PATH_END):
a Vec elim whose vswap case does not meet the vcons image at i0.

Functions in eval.c:
- `fold_res`: the result type of a fold at FAMILY. It is CASES[NCASES],
  or, for a block of n sorts, the target of FAMILY among the n targets
  before the cases.
- `field_sort`: the sort of a recursive field. It is the head of the
  field type, or the head of the type under a path field.
- `stuck_fold` stores `fold_res` at args[ncases]. `fold_family` starts
  at the first constructor of the block, refuses a constructor of
  another family as INTERNAL, and folds a recursive field at
  `field_sort`. `fold_path_field` builds its CLOS_FOLD_PATH closure at
  `field_sort`. `fold_hcomp` composes at `fold_res`.
- `print_value` prints the targets of a block fold before the cases and
  omits RES. The finCase branch stays.
- `reduce_elim`, `stuck_elim`, `elim_at`, `elim_path`, `elim_square`,
  `elim_family`: the family eliminator. The `kan_apply` arms for
  CLOS_FOLD_PATH and CLOS_FOLD_FACE send a stuck elim to `elim_at`. The
  `reduce_op` OP_ELIM arm calls `reduce_elim`.

Path regression cases (test/path-regressions.c, cases 83 to 93):
1. indexed fold: index arguments are not parameters (accepted, refl
   check of the value).
2. block fold: Even/Odd one (accepted, refl check of the Odd fold).
3. block fold: Even/Odd two (accepted, a case uses the folded sibling
   field).
4. block fold: Box, a sibling recursive field at its target (accepted).
5. block fold: L/R, the folds reduce (accepted, refl checks of firstL
   and secondR).
6. transport: the fibre of a transport result (accepted).
7. block fold: the print order of the targets, Even -> Nat (round trip).
8. block fold: the print order of the targets, Odd -> Nat (round trip).
9. transport round trip: a constant line at Vec.
10. transport round trip: an index line.
11. transport round trip: Even/Odd.

Deviations:
- (a) No new round trip helper. `domain_roundtrip(label, domain, source)`
  already exists in test/path-regressions.c, and the 5 round trips use it.
- (b) `reduce_elim` refuses field 0 as INTERNAL. The orbit Sum and Unit
  branches are not ported, because agent-lang has neither. Any other
  field goes to `elim_family(field - 1)`.
- (c) The transport round trips (cases 9 to 11) print stuck `transp`
  terms. `transp_data` stays neutral for an indexed family and for a
  block (chunk A ruling Q8 (a)).
- (d) `print_value` keeps the agent-lang finCase branch (S5a). The donor
  has no such branch.
- The orbit test texts use `Nat` for `Size` and for `Unit`, `0` for
  `sz0` and for `unit`, and `succ` for `szS`. Fresh names (Vx, Nx,
  Even/Odd, Boxx/Itm, Lx/Rx) stand beside the domain names.

### Chunk C: examples, evals, goldens, the M7 test and the mutant run

Chunk C adds the S2 guest tests: three examples, the M7 defs in
`examples/quot.lang`, 13 eval rows, 3 JSON goldens, 2 path regression
cases, the `## S2 shapes` section of `formers/tcc-json.md` and the PLAN
section 8 row. It changes no source file beyond HEAD b11f1cb.

| Suite | Count | Change |
|---|---|---|
| examples | 23 checked, 0 failed | 20 -> 23 |
| parse refusals | 11 | none |
| check refusals | 67 | none |
| evals | 61 | 48 -> 61 |
| json builds | 23 | 20 -> 23 |
| build refusals | 3 | none |
| regressions | 6 | none |
| printer regressions | 2 | none |
| path regressions | 111 checked, 0 failed | 109 -> 111 (deviation 6: 93 -> 109 in HEAD) |

Examples:
- `examples/indexed.lang`: `Vec (Fin 2)` with `vswap`. `vecCount` folds
  into Nat, `vecSwapPath` is the vswap line from `vecTwo` to `vecSwapped`.
- `examples/mutual.lang`: the `Charter R` and `Ratified R` block.
  `adopted` is the block fold at Charter, `ratifiedRule` the same fold at
  Ratified, `ratifiedOne` a refl check.
- `examples/elim.lang`: `toTruncE` (a Quot elim into Trunc0), `vecMapE`
  (a dependent motive), `vecSwapE`, `swapAt0`, `swapAt1`, `vecCountE`,
  `vecIdE`, `vecIdPathE` (a path motive, the vswap square) and `hcompE`
  (the elim of a formal hcomp stays stuck).
- `examples/quot.lang` (the M7 guest test): `Eq4`, `toTruncEq`,
  `foldEqAt` and `foldEqAt1`.

Eval rows (`test/eval/expect.txt`, 13): `indexed vecTwoCount` 2,
`vecSwappedCount` 2; `mutual adoptedZero` 0, `adoptedOne` 7, `adoptedLaw`
7; `elim vecTwoCountE` 2, `vecTwo`, `swapAt0`, `swapAt1`, `vecSwapE` (the
vswap line), `quotThreeE` (`trunc0 (Fin 4) 2`), `quotEqAtE` (a constant
line) and `hcompE` (a stuck elim of a formal hcomp).

Path regression cases (test/path-regressions.c, cases 110 and 111):
1. `cong at i1 of a fold with a neutral path case reads the i1 end`: the
   M7 kill. `foldG` folds a Quot at a lambda-bound path case `g`; a cong
   line of `foldG g (quotEq ... a 2 r i)` at i1 is `trunc0 (Fin 4) 2`.
   Reader: `rule_cong` quotes the PAPP ends, the CORE_PAPP eval applies
   the path at i1, and the `path_apply` end rule returns the i1 end.
2. `block fold of a formal hcomp at the second sort composes at its own
   target`: the N4 kill. Even/Odd with the path constructor `oloop` on
   Odd, the targets Nat and `Fin 2`; a round trip of the fold of a formal
   hcomp at a lambda-bound `o : Odd` prints the hcomp type and checks it
   again.

Mutants (`S2-C-mutants.sh`, 13 edits, each `sd -F`, `make -B check`, a
`git checkout` restore that `shasum` confirms; the runner printed
`mutants: 13 run, 12 killed, 1 survived`, then case 111 killed N4 on a
hand run):

| Id | Site and edit | Result |
|---|---|---|
| N1 | `src/front/check.c` `branch_index`, `t->inst == fam` to `t->inst != fam` (1 of 1) | KILLED: `indexed family: an end at another index: expected HIT_INDEX` (TYPE_MISMATCH instead) |
| N2 | `src/front/check.c` `header_order`, `if (named)` to `if (named < 0)` (1 of 1) | KILLED: `block: a header names a later sort: expected BLOCK_ORDER` (REFUSE_REC instead) |
| N3 | `src/front/eval.c` `fold_family`, a recursive field folds at `family`, not at `field_sort` (1 of 1) | KILLED: `examples/mutual.lang` `ratifiedOne` INTERNAL, a fold of a constructor of another family |
| N4 | `src/front/eval.c` `fold_res`, the target of a block sort is always the first target (1 of 1) | SURVIVED the 110 cases; KILLED by case 111 (+1): the replay `TYPE_MISMATCH: expected a term of type Nat, found a term of type Fin 2` |
| N5 | `src/front/check.c` `elim_res`, the case result is the motive at the scrutinee type `st` (1 of 1) | KILLED: `examples/elim.lang` `vecMapE` TYPE_MISMATCH, expected `Vec B n`, found `Vec B 0` |
| N6 | `src/front/eval.c` `elim_family`, `elim_path` only on a NULL acc, else `stuck_elim` (1 of 1) | KILLED: `examples/elim.lang` `vecIdPathE` FIN_CASE at the case 0 of Fin 2, wrapping PATH_END |
| M7 | `src/front/eval.c` `fold_path`, the stored end `val_iend(m, side)` to `val_iend(m, 0)` (1 of 1) | KILLED by case 110: `atEnd` FIN_CASE, TYPE_MISMATCH `trunc0 (Fin 4) 2` against `trunc0 (Fin 4) 0` |
| M1w | `src/front/eval.c` CLOS_SIGMA_DOM, `ival_join(m, phi, ival_neg(m, r))` to `ival_join(m, phi, r)` (1 of 4) | KILLED: `examples/kan.lang` `transportSigma` PATH_END at i1 |
| M2w | `src/front/eval.c` `fold_path`, `ends[side]` to `ends[1 - side]` (1 of 2; `fold_square` is site 2) | KILLED by case 110, the same observation as M7 |
| M3w | `src/front/eval.c` transp rule 1, the end test 1 to 0 for a constructor base only (2 of 3; the plain flip dies at domain load, `JRefl`) | KILLED: `examples/trunc.lang` `truncUa` PATH_END at i1 |
| M4w | `src/front/eval.c` hcomp rule 1, the end test 1 to 0 at a family type only (2 of 2; the plain flip dies at domain load, `trans`) | KILLED: `examples/circle.lang` `loop2` PATH_END at i0; also `elim.lang` `hcompE`, `trunc.lang` `truncHcomp` |
| M5w | `src/front/eval.c` `reduce_glue_elem`, `glue_true` to `!glue_true` (1 of 2) | KILLED: `examples/circle.lang` `loopT` PATH_END at i1; also `uaBetaPlus3`, `truncUa` |
| M6w | `domain/domain.lang` `finSub`, `finAdd n a (finNeg n b)` to `finAdd n a b` (1 of 1) | KILLED: `examples/fin.lang` `subAt` PATH_END, 7 for 8 |

Every kill comes from a guest test or a path regression, so the S1 open
item (M1 to M6 died at domain load) is closed by the weaker sites M1w to
M6w. M7, the S1 survivor, is killed by case 110.

Deviations:
1. Rule R9 refuses `(i : I) -> T` as a Pi type (INTERVAL_TYPE), so the
   kickoff rows that bind an interval are Path types in the orbit shape:
   `vecSwapE`, `swapAt0`, `swapAt1`, `quotEqAtE`, `foldEqAt` and
   `foldEqAt1` (`foldEqAt a r @ i1`). The eval prints are unchanged.
2. `vecIdPathE` (the path motive with the vswap square) passed on the
   first attempt; no `s1IdPath` fallback.
3. The JSON emitter `family_json` did not admit the indices of an indexed
   family type; a one-line edit, now in HEAD through the USER commit.
4. `examples/elim.lang` defines `vecXY`, `vecYX` and `r13 : Par 1 3`
   beside the kickoff defs, for `hcompE` and the `vecSwapE` ends.
5. `examples/mutual.lang` failed to build JSON (INTERNAL at `charterOne`):
   the json.c `fi->recursive ? type : ...` field type gave the sibling
   sort `Ratified` the `Charter` type. HEAD has the fix (`ft =
   eval_core(...)` on every field); chunk C only regenerated
   `test/json/mutual.json` (470 bytes).
6. The chunk C precondition differed: HEAD b11f1cb is the USER commit of
   chunk B with review fixes beyond the staged tree 0451fd14 (check.c
   +113, eval.c 2, json.c 7, and 16 path regression cases, 93 -> 109).
7. Only a cong line kills M7: `conv_loop` ignores the stored ends, the
   printer prints `dom @ arg`, JSON refuses stuck terms, and `val_isubst`
   rebuilds the PAPP without `path_apply`. `json_contains` and a round
   trip cannot kill it.
8. The N4 killer needs a path constructor on the second sort and a round
   trip. `hcomp_data` sends a family without path constructors to
   `hcomp_stuck`, a fold of that neutral is a `stuck_fold` whose RES the
   printer omits, and only `fold_hcomp` reads `fold_res` in an observable
   way (the hcomp type). A first attempt without `oloop` survived. The
   domain has no `Unit`, so the two targets are Nat and `Fin 2`.

## S3: the base span (2026-10-19)

### Chunk A: types and check

Chunk A adds the base types of PLAN section 5 with their checks: `Text`
(the `"..."` literal with the escapes `\" \\ \n \t \xHH`, `CORE_TEXT`,
`VAL_TEXT`), `Int64` (a `CORE_NAT` leaf marked `op = OP_INT64`, `VAL_INT64`),
a Nat literal at or above 2^64 (`CORE_BIG`, `VAL_BIG`, little-endian base
2^32 limbs), the 18 operation names of rows 74 to 75 and 162 (`textAppend`
to `jsonRender`), `Bool = Fin 2` with `true`, `false` and `boolIf` in the
domain (Q1 (a)), and the domain families `Json`, `JsonList`, `JsonFields`
(one block) and `Log` with `logLength` (Q7 (a), Q8 (a)). `Flag`, `flagYes`,
`flagNo` and `flagIf` are gone: `natEq` and `natLe` return `Fin 2`, and
the filter test is a `Fin 2`. The eval of every new operation is chunk B:
`reduce_op` returns a `VAL_STUCK` for each. json.c emits an `Int64` literal
as a number so `jnum (inl n)` keeps its declared payload; `Text` JSON
emission and big Nat decimal printing are left for chunk B.

| Suite | Count | Change |
|---|---|---|
| examples | 23 | 0 (seven rewritten: entries, formers, monad, laws, fin, algebra, inventory) |
| parse refusals | 13 | +2 (`text-unterminated.lang LEX_STR_OPEN`, `text-escape.lang LEX_STR_ESCAPE`) |
| check refusals | 71 | +4 (`text-literal-type.lang`, `text-slice-arity.lang`, `int64-literal-range.lang`, `json-entry-type.lang`) |
| evals | 61 | 0 (rows 13 to 17 and 25 change their outputs) |
| json goldens | 23 | 0 (formers, inventory, laws, monad regenerated) |
| build refusals | 3 | 0 |
| regressions | 6 | 0 |
| printer regressions | 2 | 0 |
| path regressions | 119 | +8 (limb allocation failure, Json number payloads, Int64 JSON, and literal composition) |

Removed: the sample domain (`Color`, `Item`, `Stack`, `Lot`, `lineTotal`,
`isRed`, `total`, `redTotal`, `depth`), `Flag` and its three operations,
the `LEX_NAT_RANGE` refusal (a span at or above 2^64 lexes with
`nat = UINT64_MAX` and its digits kept), the `Entry` flag fields.

Deviations:

- `string.lang` now reads `'bolt'` (code `LEX_CHAR` stays) and
  `nat-range.lang` reads `def x : Fin 18446744073709551616 := 0` (code
  `FIN_RANGE`): the old inputs lex in S3.
- The two dependent-map sites (`dependent-result.lang`,
  `path-regressions.c` "dependent congruence") use the `Charter`/`Ratified`
  block, because `Vec Nat n` has no closed map `(n : Nat) -> Vec Nat n`.
  `regressions.js` keeps `Vec Nat n` at closed values.
- `Json` is a block of three families. PLAN row 162 writes `jarr (List
  Json)` and `jobj (List (Sigma Text Json))`, but the family rule takes
  direct recursion only (`DOMAIN_FAMILY`), so `JsonList` and `JsonFields`
  carry the lists. `jnum` carries `Sum Int64 Text` (Q7 (a)).
- An `Int64` literal is a `CORE_NAT` with `op = OP_INT64`, not a new
  `CoreKind`; `quote` and `eval` read the mark.
- `Bool` is reserved for program declarations only (`is_reserved` in
  `check_decl`), since the domain now defines it. `Text` left `RESERVED`:
  it is a core name.
- The examples hold no `Text` value at the top level: json.c cannot emit
  one before chunk B. `inventory.lang` uses `jnum` records and a priced
  `Sigma`.

Review fixes: a failed limb allocation reports `OOM` instead of checking
the literal as `UINT64_MAX`. Literal composition uses the same head rule
for `Text`, `Int64`, big Nat and word Nat values. The Json number tests
accept both sum branches and refuse a bare Nat payload.

### Chunk B: eval and JSON

Chunk B evaluates the 18 operations of chunk A and emits the S3 values.
A Nat is a word (`VAL_NAT`) below 2^64 and little-endian base 2^32 limbs
(`VAL_BIG`, `src/front/big.c`) at or above it: `natAdd`, `natSub`,
`natMul`, `succ`, `natEq` and `natLe` promote and demote, so each number
has one normal form, and the `EVAL_OVERFLOW` trap at the Nat operations
is gone. `textAppend`, `textEq`, `textSlice` (byte offsets, clamped),
`textLength`, `textUtf8` and `natShow` work on bytes. The Int64
arithmetic wraps; `int64Div` and `int64Rem` give `none` at a zero divisor
and at the minimum divided by -1; `int64ToNat` and `natToInt64` give
`none` out of range. `jsonParse` and `jsonRender` (`src/front/jsontext.c`)
read and write the domain `Json` tree. `langc eval` prints a Text, Int64,
big Nat, Sum, Option or constructor result in the surface syntax. json.c
writes a valid UTF-8 `Text` as a JSON string, any other `Text` as
`{"bytes":"HEX"}`, and a big Nat as a bare number (formers/tcc-json.md
`## S3 shapes`).

| Suite | Count | Change |
|---|---|---|
| examples | 26 | +3 (`text.lang`, `int64.lang`, `json.lang`) |
| parse refusals | 13 | 0 |
| check refusals | 71 | 0 |
| evals | 94 | +33 (11 text, 14 int64, 5 json, 3 entry rows; rows 2 and 3 give `18446744073709551616`) |
| json goldens | 26 | +3 (`text.json`, `int64.json`, `json.json`) |
| build refusals | 3 | 0 (`trap.lang` is a fuel trap, `EVAL_FUEL`) |
| regressions | 6 | 0 (the source list gets `big` and `jsontext`) |
| printer regressions | 2 | 0 |
| path regressions | 144 | +25 (four base-type paths and 21 review regressions) |

Deviations:

- (a) The path regressions start at 119 (the chunk A commit has its
  review fixes), so the initial target is 123, not 115. The review adds
  21 cases for a final count of 144.
- (b) `jnum` carries `Sum Int64 Text` (Q7 (a)): `jsonParse` gives `jnum
  (inl n)` for an integer that fits Int64 and `jnum (inr text)` for each
  other number (a fraction, an exponent, out of range). `jsonRender` writes
  `inl n` in decimal and `inr t` as it is.
- (c) A big Nat in a JSON document is a bare number of any length (Q6
  (a)), not a decimal string.
- (d) `test/emit/trap.lang` is a fuel trap with the row `trap.lang
  EVAL_FUEL` (Q9), since a Nat sum does not trap now.
- (e) The trap code of `ready` in json.c is `EVAL_TRAP` "the instance
  value is a trap", not `EVAL_OVERFLOW` (docs/host/README.md and
  CAPABILITY.md have the new name).
- (f) The fuel trap is the identity fold `fold (fun (acc : Nat) => acc) 0
  18446744073709551615` (0.35 s): a `natAdd` fold uses all of the 1 GiB
  arena (`OOM`) before 20000000 steps, since each step allocates a value.
- (g) `test/regressions.js` compiles its own source list, so it gets
  `big` and `jsontext` beside the Makefile `FRONT`.
- (h) `langc eval` prints a result that is not a Nat in the surface
  syntax (`"abcd"`, `-5`, `some 3`, `inl "byte 3: expected a value"`).
  The arguments stay Nat (`src/main.c` does not change).
- (i) `text_utf8_valid` is in jsontext.c: `textUtf8` in eval.c and the
  `Text` emission in json.c use it.
- (j) `jsonParse` keeps the bytes at or above 0x80 as they are (no UTF-8
  test), keeps duplicate keys in order, gives `jnum (inl 0)` for `-0`,
  refuses a lone surrogate escape and stops at 512 levels of nesting
  (`inl "byte N: the nesting is deeper than 512 levels"`; `jsonRender`
  gives `EVAL_DEPTH` there). `jsonRender` writes `"`, `\` and the bytes
  below 0x20 as escapes (`\u00xx` in lowercase).
- (k) Each S3 operation is stuck at a glue element argument.
- (l) An entry has a first-order result (`check.h`), so a function to
  `Text` is not an entry. The entries of `text.lang` (`sumDigits`,
  `tagLength`) and `json.lang` (`renderedLength`) build a `Text` and give
  its length; `int64.lang` has closed instances only.
- (m) No `text-slice-bounds.lang` check row: `textSlice` clamps its
  offsets, so no slice is an error.
- The `trap` branch of `test/gate.sh` (the `EVAL_OVERFLOW` eval rows) is
  dead: no eval row gives `trap` now. It stays.


Review fixes: `textAppend` copies each input's own length. JSON numbers
with leading zeros are rejected, and JSON primitives validate the complete
domain schema before constructing values. `decEqNat` compares and quotes
full large numbers. Fold and unfold accept large Nat bounds and preserve
the remaining bound when unfolding becomes neutral. Negative Int64 normal
forms print as source expressions, including the minimum integer; a closed
Int64 eval still prints a signed decimal. The C regression suite adds 21
review cases, including carry and borrow boundaries, and passes all 144
cases under TinyCC and under Clang AddressSanitizer and UndefinedBehaviorSanitizer.

### Chunk C: examples, mutants and docs

Chunk C adds the S3 guest tests, the mutant run and the docs. It changes
no source file beyond HEAD 0cd6954. `examples/nat.lang` (15 eval rows) and
`examples/log.lang` (10 eval rows) are new, with the goldens
`test/json/nat.json` and `test/json/log.json`. `text.lang` gets the rows
`acuteLength`, `halfAcute`, `tailAcute` and `sameIsTrue`, and `json.lang`
gets `maxNumber`, `overNumber`, `minNumber` and `underNumber`; `text.json`
and `json.json` are regenerated. The check row `log-entry-type.lang
TYPE_MISMATCH` refuses `logAppend logEmpty 3`. The three new path
regressions are the Json block fold (a tree of 4 nodes), the Log elim (it
agrees with `logLength` and gives 2) and `json_nesting` (514 open
brackets give `inl "byte 513: the nesting is deeper than 512 levels"`).
README.md gives the base types, and the PLAN section 8 row S3 is DONE.

| Suite | Count | Change |
|---|---|---|
| examples | 28 | +2 (`nat.lang`, `log.lang`) |
| parse refusals | 13 | 0 |
| check refusals | 72 | +1 (`log-entry-type.lang`) |
| evals | 127 | +33 (15 nat, 10 log, 4 text and 4 json rows) |
| json goldens | 28 | +2 (`nat.json`, `log.json`; `text.json` and `json.json` regenerated) |
| build refusals | 3 | 0 |
| regressions | 6 | 0 |
| printer regressions | 2 | 0 |
| path regressions | 147 | +3 (the Json block fold, the Log elim, `json_nesting`) |

Mutants (`S3-C-mutants.sh`, outside the repo, 15 edits; each edit is a
Python string replace that must apply one time, then `make -B check`,
then a `git checkout` restore that `shasum` confirms). Run 1, before the
survivor tests, printed `mutants: 15 run, 12 killed, 3 survived`: M4, M14
and M15 survived. Then the rows `tailAcute`, `bigLessSame` and
`bigLeSame` and the `json_nesting` path regression were added. Run 2, all
15 edits again, printed `mutants: 15 run, 15 killed, 0 survived`. A guest
test or a path regression kills each mutant; no mutant stops at domain
load.

| Id | File | Edit | Killer | Result |
|---|---|---|---|---|
| M1 | `src/front/eval.c` | `textAppend`: the operands swap places | eval `text greeting`: `"worldhello, "` | KILLED |
| M2 | `src/front/eval.c` | `textLength` counts code points, not bytes | eval `text acuteLength`: 1 for 2 | KILLED |
| M3 | `src/front/eval.c` | `textSlice`: the end offset is not clamped | eval `text clamped` (deviation (g)) | KILLED |
| M4 | `src/front/jsontext.c` | `text_utf8_valid`: `c < 0x80u` to `c < 0xc0u` (a lone continuation byte is valid) | eval `text tailAcute`: 1 for 0 | SURVIVED run 1, KILLED run 2 |
| M5 | `src/front/eval.c` | `int64Add` stops at the maximum and does not wrap | eval `int64 wrapped`: 9223372036854775807 for -9223372036854775808 | KILLED |
| M6 | `src/front/eval.c` | `int64Rem`: the sign of the result flips | eval `int64 remainder`: `some 1` for `some (int64Neg 1)` | KILLED |
| M7 | `src/front/big.c` | big add: the carry out of the top limb is lost | eval `entries addPrice`: 0 for 18446744073709551616 | KILLED |
| M8 | `src/front/eval.c` | Nat demote: a result of two limbs below 2^64 stays `VAL_BIG` | `examples/nat.lang` `demotePath`: PATH_END | KILLED |
| M9 | `src/front/jsontext.c` | `jsonParse`: a positive 2^63 fits Int64 | eval `json overNumber`: `jnum (inl ...)` for `jnum (inr "9223372036854775808")` | KILLED |
| M10 | `src/front/jsontext.c` | `jsonRender`: no escape for `"` | eval `json escaped` | KILLED |
| M11 | `src/front/check.c` | the Int64 literal bound is 2^63, not 2^63 - 1 | check `int64-literal-range.lang`: exit 0 for TYPE_MISMATCH | KILLED |
| M12 | `src/json.c` | a Text that is not valid UTF-8 goes out as a JSON string | the golden `test/json/text.json` | KILLED |
| M13 | `src/front/check.c` | `textEq` gives Nat, not `Fin 2` | `examples/text.lang` `sameText`: TYPE_MISMATCH | KILLED |
| M14 | `src/front/jsontext.c` | `JSON_DEPTH_MAX` 512 to 511 | path regression `json_nesting`: the error at byte 512 | SURVIVED run 1, KILLED run 2 |
| M15 | `src/front/big.c` | `big_cmp`: the sign of a limb comparison flips | eval `nat bigLessSame`: 1 for 0 | SURVIVED run 1, KILLED run 2 |

Deviations:

- (a) The chunk B commit has 21 review regressions, so the path
  regressions start at 144 and the target is 147, not 126.
- (b) The review case "big arithmetic carries and borrows through every
  limb" already has the M8 regression `def d : Path Nat (natSub
  18446744073709551616 1) 18446744073709551615 := refl`, so chunk C does
  not copy it. `demotePath` in `nat.lang` is the guest copy, and it kills
  M8 first.
- (c) `elim` refuses a block sort (`elim-block.lang`), so the Json path
  regression is the block fold.
- (d) The kickoff killer for M4, `textUtf8 (textSlice "\xc3\xa9" 0 1)`,
  is a lead byte without its continuation byte, not a lone continuation
  byte. Thus M4 survived run 1. The row `tailAcute` (`textSlice
  "\xc3\xa9" 1 2`) kills it. The row `halfAcute` stays.
- (e) The M9 and M10 sites are in `src/front/jsontext.c`, not in
  `eval.c`.
- (f) The first M12 edit (`v->nat == v->nat`) stopped at the clang
  warning `-Wtautological-compare`, not at a guest test. The edit is now
  `text_utf8_valid(...) || v->kind == VAL_TEXT`.
- (g) M3 reads past the end of the text, so its log has a NUL byte. The
  shell drops the NUL, and the log shows `"o"` on the two sides; the
  runner reads the logs with `rg -a`.
- (h) M14 (512 to 511) survived run 1. The new `json_nesting` regression
  kills it: under the mutant the error is at byte 512.
- (i) M15 (the `big_cmp` limb sign) survived run 1, because `bigLess`
  compares two different limb counts. The new rows `bigLessSame` and
  `bigLeSame` compare two Nats with the same limb count and kill it.
- (j) `json.lang` `minNumber` prints `inr (jnum (inl (int64Add
  9223372036854775807 1)))`: the chunk B review prints a negative Int64
  as source.

## S4: coinductive families (2026-10-20)

### Chunk A: grammar, core and check

Chunk A adds the keyword `cofamily` (`TOK_KW_COFAMILY`, `DECL_COFAMILY`),
the check of a cofamily declaration, and the check rules of `unfold` at a
cofamily and of `out` (USER rulings Q1 to Q10, all (a)). `cofamily C ps :=
F ps` declares the greatest fixed point of the layer family F at its last
parameter X. `check_cofamily` refuses a body that is not a domain family
at the parameters of C in order, and a layer that has an index, is in a
block, is above `Type 0`, has no carrier `X : Type 0`, has a different
parameter type or has a path constructor (`CODATA_FORM`). The body resolves
the layer and parameter names in their local scope, so shadowing cannot
change the layer or repeat an earlier parameter. It refuses a field that uses X in a
position that is not positive (`CODATA_POSITIVE`): a field does not use X,
is X, or is a Pi chain with the codomain X and no X in a domain. A program
cannot declare a cofamily (`REFUSE_DATA`). `FamilyInfo` records the
cofamily flag and the layer. `unfold g s` at a cofamily hint takes 2
arguments (`OP_COUNFOLD`, `g : S -> F ps S`, S the type of the seed);
without a hint it needs a type (Q8). The kit `unfold` at a `List` hint
keeps 3 arguments. `out x : F ps (C ps)` for `x : C ps` (`OP_OUT`). `fold`
and `elim` refuse a cofamily first (`CODATA_FOLD`). The domain adds
`StreamF` and `Stream`, `ColistF` and `Colist`, `MealyF` and `Mealy` (Q10).
The eval is chunk B: `reduce_op` keeps `unfold g s` as a canonical value
and returns a `VAL_STUCK` for each `out`. json.c puts both operations with
the other canonical values; the `JSON_VALUE` refusal is chunk B.
Coiteration retains its result and seed types through evaluation and
quotation. The printer uses typed identities for seeds and for coiterations
in inference positions, including the argument of `out`, so these values
print as source that checks again.

| Suite | Count | Change |
|---|---|---|
| examples | 28 | 0 |
| parse refusals | 14 | +1 (`cofamily-no-body.lang PARSE_EXPECT`) |
| check refusals | 78 | +6 (`codata-program.lang REFUSE_DATA`, `codata-step.lang` and `codata-out.lang TYPE_MISMATCH`, `codata-fold.lang` and `codata-elim.lang CODATA_FOLD`, `codata-bisim.lang PATH_END`) |
| evals | 127 | 0 |
| json goldens | 28 | 0 |
| build refusals | 3 | 0 |
| regressions | 6 | 0 |
| printer regressions | 2 | 0 |
| path regressions | 165 | +18 (6 `CODATA_FORM` and 2 `CODATA_POSITIVE` by `domain_refuses`, Pi chain and dependent layers, `Mealy`, the type of `out`, and round trips for coiterations, `out`, seeds, binders and path endpoints) |

Deviations:

- `unfold` at a cofamily is a new operation (`OP_COUNFOLD`: inst is the
  cofamily, the arguments are g and s), not a new Value kind. `OP_COUNFOLD`
  and `OP_OUT` are at the end of the `Op` enum, and `out` is the last
  BUILTINS row.
- `rule_fold` sends a cofamily to `fold_family` before the arity test of a
  family fold, thus `fold` refuses a cofamily (`CODATA_FOLD`) at each
  number of arguments. `elim` keeps the builtin arity 3 before `rule_elim`:
  `codata-elim.lang` gives a motive, one case and the stream. An `elim`
  with 2 arguments at a cofamily stops at `TYPE_ARITY`.

### Chunk B: eval and JSON

Chunk B adds the `out` step, the transp rule at a cofamily and the JSON
refusal of a cofamily value. `out (unfold g s)` spends 1 fuel and computes
r := g s (Q4). When r is a constructor of the layer F ps S, the result is
the same constructor of F ps (C ps). `out_field` changes an X field v to
`unfold g v` (`counfold_at`), changes a Pi chain field f to
`fun r1 ... rn => unfold g (f r1 ... rn)` and keeps a field without X. X is
the core variable at index i + d in the type of field i under d Pi binders,
as in `codata_positive`. `out` of a neutral argument or of a formal hcomp,
and `out` with a neutral r, are stuck (`VAL_STUCK`). `reduce_out` is its own
arm of `reduce_op`. The conversion of two unfolds and of two stuck `out`
values uses the structural arm of chunk A: no step runs and there is no
eta (`codata-bisim.lang` gives `PATH_END`). transp at a cofamily along a
constant line gives the base (regularity). Along a line that changes, it is
neutral. In json.c, a cofamily type is not an instance type, a def at a
cofamily type is not in the document, and an instance that holds a
cofamily value stops the build with `JSON_VALUE` (`a coinductive value`,
Q7). `formers/tcc-json.md` `## S4 shapes` records these rules. An evaluated
`out nats` and `fun x => out x` print as source that checks again, thus the
printer does not change.

| Suite | Count | Change |
|---|---|---|
| examples | 28 | 0 |
| parse refusals | 14 | 0 |
| check refusals | 78 | 0 |
| evals | 127 | 0 |
| json goldens | 28 | 0 |
| build refusals | 4 | +1 (`codata.lang JSON_VALUE`) |
| regressions | 6 | 0 |
| printer regressions | 2 | 0 |
| path regressions | 171 | +6 (one layer, two layers, the Pi chain map at depth 1 (`Mealy`) and depth 2, the stuck `out` of a variable with a round trip, transp along a constant and a changing `Stream` line, and the fuel of the second `out`) |

Deviations:

- The base is the USER commit e711b97 (tree 95265d81), not the chunk A tree
  fd7ac4f0 of the hand-off. The USER added 10 path regressions to chunk A,
  thus the chunk B count is 171 (165 + 6), not 161.
- A Pi chain field maps through a new closure tag `CLOS_OUT_PI` at the end
  of `ClosTag`. Its arguments are the unfold u and the field f, and its
  field count is the number of binders that remain. The last binder gives
  `unfold g (f r1 ... rn)`. There is no new Value kind.
- transp at a cofamily tests the line with `line_constant`: the conversion
  of the head at a fresh interval variable with the head at i0, at the
  level `KAN_FRESH_BASE + KAN_FRESH_MASK + 1`. A constant line gives the
  base. A line that changes stays neutral.
- The fuel regression cannot use a fuel of 1, because `eval_core` spends 1
  fuel at each core node. `out_fuel` measures K, the cost of `step` at a
  variable (there `out` is stuck before the spend), and A, the cost of g s
  at the seed of the tail. The second `out` gives a layer with K + A + 1
  fuel and stops with `EVAL_FUEL` at K + A. A scratch copy of eval.c without
  the spend (kickoff mutant M2) fails this case and only this case.

### Chunk C: examples, goldens, path regressions and mutants

Chunk C adds the S4 guest tests, the mutant run and the docs. It changes
no source file beyond HEAD 95ceac6. `examples/stream.lang` (10 eval rows),
`examples/colist.lang` (8 eval rows) and `examples/mealy.lang` (6 eval
rows) are new, with the goldens `test/json/stream.json`,
`test/json/colist.json` and `test/json/mealy.json`. `stream.lang` makes
`nats` by `unfold` and reads it with `headS`, `tailS`, `take` and `nth`.
`mapS` and `zipS` make a new stream by `unfold`, with the old stream as the
seed. `colist.lang` makes a finite colist from a `List` (`fromList`, a fold
that keeps the tail as the seed) and an infinite colist (`upFrom`).
`takeC` stops at the end of a finite colist. `mealy.lang` gives the machine
`counter` and runs it on a `List` of inputs (`run`, `final`). The last def
of each example is a `refl` that needs the `out` step. `langc eval` gave
each eval row before the row went into `test/eval/expect.txt`. The two new
path regressions are a `refl` of two unfolds after a `take` (`zerosA` and
`zerosB` of `codata-bisim.lang`, 3 entries: accepted) and a `refl` of
`unfold g` at the seeds `natSub 1 1` and `natAdd 0 1` (`PATH_END`). Each
new path regression failed one time in a scratch copy with a bad
expectation. README.md gives the coalgebras, and the PLAN section 8 row S4
is DONE.

| Suite | Count | Change |
|---|---|---|
| examples | 31 | +3 (`stream.lang`, `colist.lang`, `mealy.lang`) |
| parse refusals | 14 | 0 |
| check refusals | 78 | 0 |
| evals | 151 | +24 (10 stream, 8 colist and 6 mealy rows) |
| json goldens | 31 | +3 (`stream.json`, `colist.json`, `mealy.json`) |
| build refusals | 4 | 0 |
| regressions | 6 | 0 |
| printer regressions | 2 | 0 |
| path regressions | 173 | +2 (a `refl` of two unfolds after a `take`, a `refl` of g at 0 and g at 1 after eval) |

Mutants (`S4-C-mutants.sh`, outside the repo, 13 edits; each edit is a
Python string replace that must apply one time, then `make -B check`, then
a `git checkout` restore that `shasum` confirms). The results file gives
`mutants: 13 run, 13 killed, 0 survived`, with M10 from a rerun
(deviations below). The gate stops make at `test/gate.sh` when an example,
an eval row or a golden fails, thus a mutant that fails a guest test does
not reach the path regressions. The killer column gives the first FAIL
line. For M9, M11 and M13 the kickoff killer did not kill the mutant or
was not reached (deviations below).

| Id | File | Edit | Killer | Result |
|---|---|---|---|---|
| M1 | `src/front/eval.c` | `out_field`, X field: the layer keeps the old seed (`unfold g s`, not `unfold g v`) | `examples/colist.lang` `toEnd`: PATH_END | KILLED |
| M2 | `src/front/eval.c` | `reduce_out`: no fuel spend before `g s` | path regression `out_fuel` ("the second out traps when the fuel is 1 step short") | KILLED |
| M3 | `src/front/eval.c` | `out_field`, Pi chain field: `unfold g f`, not `fun r => unfold g (f r)` | `examples/mealy.lang` `runAgrees`: INTERNAL (an application of a value that is not a function) | KILLED |
| M4 | `src/front/eval.c` | `out_field`, field without X: the field changes as an X field | `examples/colist.lang` `toEnd`: PATH_END | KILLED |
| M5 | `src/front/eval.c` | conversion of two unfolds: compare the seeds only | check `codata-bisim.lang`: exit 0 for PATH_END | KILLED |
| M6 | `src/front/eval.c` | conversion of two unfolds: compare the steps only | path regression "unfold: refl of g at 0 and g at 1 after eval": no PATH_END | KILLED |
| M7 | `src/front/check.c` | `check_cofamily`: accept X in the domain of a Pi field | path regression "cofamily: X in the domain of a Pi field": no CODATA_POSITIVE | KILLED |
| M8 | `src/front/check.c` | `check_cofamily`: accept an indexed layer | path regression "cofamily: an indexed layer": no CODATA_FORM | KILLED |
| M9 | `src/front/check.c` | `rule_out`: `out x` has the type `C ps`, not `F ps (C ps)` | `examples/colist.lang` `takeC`: CODATA_FOLD | KILLED |
| M10 | `src/front/check.c` | `fold_family`: the cofamily test is `f->cofamily && f->ctor_count > 4096u` (false for each domain cofamily) | check `codata-fold.lang`: TYPE_NOT_FUNCTION for CODATA_FOLD | KILLED |
| M11 | `src/front/check.c` | `rule_unfold`, cofamily form: check g at `S -> C ps`, not `S -> F ps S` | `examples/colist.lang` `fromList`: TYPE_MISMATCH | KILLED |
| M12 | `src/json.c` | an instance that holds a cofamily value goes out as `null` | build refusal `codata.lang`: exit 0 for JSON_VALUE | KILLED |
| M13 | `src/front/eval.c` | printer: `unfold` prints the seed before the step | eval `stream nats` | KILLED |

Deviations:

- The 5 entries with arguments (`nth`, `nthDoubled`, `countThree`,
  `startAt`, `afterOne`) give a `Nat`. `entry_of` needs a first-order
  result, and a `List` result is not one (`EVAL_ARGS`, "not an entry").
- `stream.lang` has no row `outNats`. A def at `StreamF Nat (Stream Nat)`
  holds a stream, thus `langc build` refuses it (`JSON_VALUE`, Q7). The row
  `nthDoubled 7 => 14` is in its place. `colist.lang` `outEmpty` (`cnil`)
  holds no colist, thus it builds.
- `colist.lang` has no eval row for `three`. Its printed form does not
  check again (`TYPE_INFER: nil needs a declared type List A`): the readback
  of the step body drops the typed identity `(fun (z : List Nat) => z) nil`
  of the source. The printer puts typed identities only at seeds and at
  coiterations. This limit is older than chunk C, and chunk C does not fix
  it (section S1, `### Carry-over items`).
- Kickoff M5 input: `zerosA` and `zerosB` of `codata-bisim.lang` give the
  same 5 entries by `take` (each is `cons 0 (... nil)`), and a `refl` of the
  two lists accepts. The first new path regression keeps this fact at 3
  entries.
- The gate stops make at `test/gate.sh`. M9 and M13 fail an example or an
  eval row, thus the run does not reach their kickoff killers (the path
  regressions of the `out` type and of the unfold round trip).
- M11: the kickoff killer `codata-step.lang` does not kill it. Under the
  mutant, the def `nats` of that file fails first with the same
  `TYPE_MISMATCH`, thus the check row passes.
- M10: the run 1 edit `!f->cofamily` stopped at the compiler warning
  `-Wtautological-compare`, not at a guest test. The edit is now
  `f->cofamily && f->ctor_count > 4096u`, and the rerun killed it.
- Edit sites: M1 edits `out_field` (`counfold_at(m, u, u->args[1])`), not
  `counfold_at`, because the Pi chain path also calls `counfold_at`. M3
  puts `counfold_at(m, u, v)` in place of the `CLOS_OUT_PI` closure. M5
  and M6 add an `OP_COUNFOLD` test before the argument loop of the `VAL_OP`
  arm of the conversion: the conversion has no `unfold` arm of its own. M7
  adds `&& t->kind != CORE_PI`, which is false in the loop. M12 gives
  `put_text(o, "null")`.

## S5:  IO and the console build (2026-10-20)

### Chunk A:  domain and check

Chunk A adds the IO block to the domain and the IO case of the kit monad
rules. domain/domain.lang declares the layer family IOF (`ret`, `tau`,
`readLineOp`, `writeOp`, `argsOp`) and the cofamily IO after the Mealy
block (Q1 and Q2 (a)), and the defs `ioPure`, `readLine`, `write`, `args`,
`ioBind`, `ioMap` and `ioLoop` (Q3 to Q5 (a)). Each def is a guarded
unfold. `readLine`, `write` and `args` give one operation layer, then
`ret`; the seed `none` is the step before the operation. `ioBind` has the
state `Sum (IO A) (IO B)` and gives one `tau` at the switch to `f a`.
`ioLoop` has the state `IO (Sum R S)` and gives one `tau` for each round.
In check.c, `pure` at an `IO A` hint, and `map` and `bind` at an `IO A`
carried type, elaborate to the application of `ioPure`, `ioMap` or
`ioBind` (Q4 (a)). `bind` at IO with a function into another carrier is
TYPE_MISMATCH. Chunk A adds no Op, no Carrier and no switch arm.

| Suite | Count |
|---|---|
| examples | 31 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 81 |
| evals | 151 |
| json builds | 31 |
| build refusals | 4 |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 179 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. The dash sweep is empty.

Edit sites:

- domain/domain.lang: the IO block (31 lines) after `cofamily Mealy`.
- src/front/check.c: a forward declaration of `is_cofamily`; `io_of`,
  `io_type` and `io_def` before `carried`; `carried` and `carried_arg`
  accept an IO shape; the IO case at the start of `rule_pure`, and after
  `carried_arg` in `rule_map` and `rule_bind`; the seed of
  `rule_counfold` (D1).
- test/check: io-bind-carrier, io-pure-type and io-write-arg (each
  TYPE_MISMATCH), 3 lines in expect.txt.
- test/path-regressions.c: cases 174 to 179 (an IOF layer and an IO type,
  `pure` with refl of its layer, `map`, `bind`, the type of
  `out (write "a")`, the type of `out readLine`); D2.

Deviations:

- D1: `rule_counfold` (S4) infers the seed with `try_infer`. When the seed
  does not infer (`inl m`, `none`), its type comes from the binder of the
  step, as in `carried_arg`. The language has no annotation term, thus the
  `ioBind` seed `inl m` and the seed `none` of `readLine`, `write` and
  `args` need this fallback. Each S4 seed infers, thus no S4 result
  changes.
- D2: rule R4 makes the constructor name `ret` a core name. The S6b path
  regression `ua table at a Sigma carrier` declared a def `ret`;  it is now
  `retAll`. The name test (`is_reserved`, `name_free`, the builtin table)
  found no clash;  a search of all guest text found this one def.
- D3: the parameter order of `ioLoop` is S, then R
  (`ioLoop S R body s`), the order of its arrow type in the kickoff.
- D4: each rule finds its def by name at each use (`find_def`), as
  `equiv_sigma` finds `Equiv`. The rule finds the cofamily IO by the name
  of the family of the type. A domain with IO and without the def gives
  NAME_UNKNOWN.

Probe (before the domain edit, a langc in $TMPDIR with the IO block, a
trace of the layers):  `write "a"` gives a, ret;  `bind` of two writes
gives a, tau, b, ret;  `map` gives a, tau, ret;  `bind readLine` gives
read, tau, the line, ret;  `bind args` gives args, tau, the write, ret;
`ioLoop` of 2 rounds gives x, tau, tau, x, tau, tau, ret.

Mutants: chunk A has no mutant. M8 (`rule_bind` elaborates to `ioMap`)
waits for its killer examples/io.lang in chunk C.

#### Chunk A staged review (2026-10-20)

Reviewed all nine staged files. No CI or test weakening was found. Two
correctness findings were fixed:

- HIGH: `io_def` constructed unchecked helper applications. A replacement
  domain could declare `ioPure`, `ioMap` or `ioBind` with a `Nat` result,
  yet the corresponding surface expression checked as `IO Nat`. Helpers
  now require type parameters in `Type 0` and the expected specialized
  signature before their core applications are built.
- MEDIUM: an inferred IO mapper could return a type, accepting an invalid
  `IO (Type 0)` inside `out` and `fold`. Inferred helper type arguments
  are now rechecked at `Type 0` through the ordinary checker. Fresh scope
  names preserve neutral types and shadowed binders. Source printing uses
  the checker depth budget and distinguishes depth cuts from full buffers.

The review adds 18 C path regressions: incompatible and missing helpers,
compatible replacement helpers, closed and neutral universe violations,
neutral small types, shadowed type binders, nested `pure` inference and a
240-arrow inferred type. Eight new negative cases fail with the original
staged checker. `make check` passes, with 197 path regressions and no
failures. The same 197 cases pass with AddressSanitizer and
UndefinedBehaviorSanitizer. Validation ran serially in one isolated index
snapshot. Both findings are fixed; no blockers remain.

### Chunk B:  driver, console runtime and build

Chunk B adds the IO driver, the runtime of a console program and the
console build. src/runtime/driver.c `io_run` runs an IO value. Each `out`
spends 1 fuel. The budget EVAL_FUEL_STEPS starts again after each
operation (Q6 (a)). At `ret`, the status is 0. At `tau t`, the driver
continues with `t`. readLine gives the line without its newline, or
`none` at the end of the input. write writes the bytes, then flushes
them; a write error is IO_WRITE. args gives a JSON array of the
arguments after the program name. src/runtime/rt_main.c is the main of a
console program. It loads the embedded domain and program text, checks
the program, finds `main` and runs it. It exits 0 at `ret`, or 1 with
the diagnostic on stderr. src/build.c gives `langc build PROG -o OUT`
(Q7 and Q8 (a)). It refuses a program with no `main` (BUILD_MAIN) and a
`main` that does not convert with `IO Unit` (BUILD_MAIN_TYPE). Then
libtcc compiles the runtime units and one unit with the program text
into an executable. A libtcc error is BUILD_TCC. The kit `build` verb is
now `langc json PROG [-o OUT]` (Q9 (a), O20 (a)). test/terminal.c
(Q10 (a)) builds each test/term fixture with `langc build`, runs it and
compares the output and the exit code. A refusal fixture compares the
langc code. make check runs test/terminal.c last.

| Suite | Count |
|---|---|
| examples | 31 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 81 |
| evals | 151 |
| json | 31 |
| json refusals | 4 |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 204 checked, 0 failed |
| terminal | 4 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. It now also reads rt_main.c and
test/terminal.c. The dash sweep of the 30 chunk B paths is empty. The
terminal runner passes in the sandbox. It writes only under build/term/.

The USER commit 4350c48 (`Add console builds and terminal runtime (S5
chunk B)`) adds quotes to the two `$(TCC_HOME)` paths in the Makefile
(the `-I` flag and libtcc.a). The mutant runs used the staged tree
013f19eb, which has no quotes. `make -B check` on 4350c48 gives the
counts above.

Edit sites (30 paths):

- src/front/eval.c and core.h: `eval_out` and `eval_apply`, the exported
  wrappers of `reduce_out` and `apply_value`.
- src/runtime/driver.c and driver.h (new): `io_run`.
- src/runtime/rt_main.c (new): the main of a console program.
- src/build.c and build.h (new): the main type test and `console_build`.
- src/main.c: the `json` verb (was `build`) and the `build` verb, with
  `-o` required. src/json.h: the verb name in the comment.
- gen/embed.c: the `-r` mode. It writes build/runtime.c from the
  `tcc -E` output of each runtime unit (build/rt/, 12 units).
- Makefile: DRIVER, TCC_HOME, TCC_FLAGS and RUNTIME; the rules
  build/runtime.c, build/runtime.o and build/terminal; the link of langc
  with `$(CC)` and libtcc.a (D5); `$(TCC_FLAGS)`, rt_main.c and
  test/terminal.c in check-clang. make check gives CC, TCC and TCC_HOME
  to test/regressions.js and runs build/terminal last.
- test/terminal.c (new) and test/term/ (10 files): the run fixture hello
  (.lang, .args, .out and .code), and the refusal fixtures no-main
  (BUILD_MAIN), main-type (BUILD_MAIN_TYPE) and tcc-out (BUILD_TCC)
  (.lang and .code).
- test/path-regressions.c: the helpers `io_driver_run`,
  `io_driver_case`, `io_write_bytes` and `io_segment_budget`, the
  sources `io_echo` and `io_echo_loop`, and cases 198 to 204 (echo, end
  of input, a last line with no newline, args, the write bytes, a small
  budget for each segment, the tau loop trap).
- test/gate.sh, test/regressions.js and test/printer-regressions.js: the
  `json` verb, and the gate lines `json: N checked` and
  `json refusals: N checked` (D9). test/regressions.js: the
  `domainCompiler` link (D5).
- docs/host/README.md (5 sites), docs/host/CAPABILITY.md (2),
  domain/README.md (1) and formers/tcc-json.md (2): the `json` verb.

Deviations:

- D5: ~/.local/lib/libtcc.a holds Mach-O arm64 objects (clang built
  it), and the tcc linker reads only ELF objects. Thus `$(CC)` links
  build/langc. The `domainCompiler` of test/regressions.js linked
  src/main.c with tcc, without build.c and driver.c, but main.c now calls
  `console_build`. A new rule build/runtime.o (`$(CC) $(CFLAGS) -c`)
  gives one runtime object. langc and each domain compiler link it with
  `$CC`, src/build.c, src/runtime/driver.c and libtcc.a. The `build` verb
  of a domain compiler has the default domain in its runtime. The domain
  compiler tests use only `check` and `json`.
- D6: the precondition drift. The USER commit of chunk A is 0d002ec
  (tree 7f164f67), with the staged review block. Thus the base is 197
  path regressions, not 179. The chunk B targets are path regressions
  204 (197 + 7; the kickoff row B has 186) and terminal 4.
- D7: the refusal fixtures build into build/term/none/NAME. terminal.c
  does not make build/term/none/. Thus libtcc cannot write the output of
  tcc-out, and the code is BUILD_TCC (the libtcc text starts with
  `could not write`).
- D8: on macOS, a `fmemopen` stream in mode "r" accepts writes (fwrite
  gives 4, fflush gives 0). The write error regression uses /dev/null,
  opened for reading (fwrite gives 0).
- D9: the `json` rename also changes test/printer-regressions.js (not in
  the s2 list). The gate line `json: N builds checked` is now
  `json: N checked`. These stay as they are: the plan text of Q9 and O20
  in docs/PLAN.md, the history in docs/STATUS.md, formers/FORMERS.md:283
  (`langc build --js` of the tcc-js host) and design/DESIGN.md.

Observation (no fix): the EVAL_FUEL text says `more than 20000000
steps` at each budget. `io_run` at budget 290 gives the same text. Only
the path regressions use a budget other than EVAL_FUEL_STEPS. Chunk C
records this as a note or an O item.

Probes: `langc build` of `def main : IO Unit := write "hi\n"` gives an
executable that writes `hi\n` and exits 0. One echo round of `ioLoop`
costs at most 290 fuel: 290 is the smallest budget that passes, for 1
line and for 100 lines. The segment budget regression uses 1000.

Mutants (kickoff section 4). Each run did `git add` first and `make -B`
for each rebuild, then restored the file and examined `git diff`. After
the 11 runs, `make -B check` passes at the gate counts and the tree is
013f19eb.

| Id | File | Edit | First killer | Result |
|---|---|---|---|---|
| M1 | src/runtime/driver.c | readLine gives `some ""` at the end of the input | path regression end of input | KILLED |
| M2 | src/runtime/driver.c | readLine keeps the `\n` | path regression echo | KILLED |
| M3 | src/runtime/driver.c | write writes `len - 1` bytes | path regression echo | KILLED |
| M4 | src/runtime/driver.c | args starts at argv[0] | path regression args | KILLED |
| M5 | src/runtime/driver.c | no budget reset at an operation | path regression a small budget for each segment | KILLED |
| M6 | src/runtime/driver.c | `ret` gives status 1 | path regression echo (status 1) | KILLED |
| M7 | src/runtime/driver.c | stop at `tau` as at `ret` | path regression the `ioBind` effect order | chunk C |
| M8 | src/front/check.c | `rule_bind` elaborates to `ioMap` | gate.sh examples/io.lang | chunk C |
| M9 | src/build.c | TCC_OUTPUT_MEMORY in place of TCC_OUTPUT_EXE | terminal hello (exit -1) | KILLED |
| M10 | src/build.c | an empty program unit | terminal hello (exit 1) | KILLED |
| M11 | src/main.c | `json` runs CMD_CHECK | gate.sh json examples/algebra.lang | KILLED |
| M12 | src/build.c | the main type test accepts each type | terminal main-type | KILLED |
| M13 | src/runtime/rt_main.c | `io_run` gets argv + 2 | terminal hello (the output) | KILLED |

- M3: the first killer is the path regression echo. It runs before the
  write bytes case in main. The kickoff names write bytes.
- M12: main-type gives BUILD_TCC in place of BUILD_MAIN_TYPE. Its build
  goes on to libtcc, and build/term/none/ does not exist (D7).
- M13: the kickoff names the terminal row args (chunk C). The chunk B
  fixture hello reads args, and it kills M13.

### Chunk C:  examples, terminal tests, mutants and docs

Chunk C adds examples/io.lang, the IO evals, the io golden, 8 terminal
rows and 2 path regressions. examples/io.lang has echo (`ioLoop` of
`echoRound`), greet (`args`), count (`countLines` by `map` in
`countRound`, then `bind` to write the number) and twoWrites. The guest
helper `trace A n ins m` gives the JSON text of the layers of `m` (ret,
tau, read, args, the write text, and `...` when it reads n layers).
`result A n ins m` gives the value at `ret`. The 12 eval rows are
readLineTrace, readLineValue, endOfInput, writeTrace, argsTrace,
bindOrder, mapValue, echoTrace, echoCut, countValue, countTrace and
greetTrace. Each layer agrees with the domain defs: `ioBind` gives a
`tau` at the switch to `f a`, and `ioLoop` gives a `tau` at each round.
Thus echo of 2 lines is read, tau, p, tau, tau, read, tau, q, tau, tau,
read, tau, ret. The golden test/json/io.json holds the closed values
(noText, lines, the 8 trace texts and the 4 Option values). The IO defs
and the functions are not in it. The terminal rows are echo (`ab`, an
empty line, `cd`), end-of-input (no NAME.in, writes `none`), no-newline
(`ab\nxy` gives `ab\nxy\n`), args (3 arguments, one with a space and one
with quotes), empty-input (an empty NAME.in), two-writes (`a\nb\n`),
lines-1000 (`line 1` to `line 1000`, made one time with awk) and spin
(exit 1, spin.err). The path regressions 205 and 206 are `the ioBind
effect order` (a bind of two writes gives `ab`) and `ioLoop of 1000
rounds` (io_echo_loop, 1000 lines of `ab`, budget 300).

| Suite | Count |
|---|---|
| examples | 32 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 81 |
| evals | 163 |
| json | 32 |
| json refusals | 4 |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 206 checked, 0 failed |
| terminal | 12 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. The dash sweep of the chunk C
paths is empty. The terminal runner passes in the sandbox. It writes
only under build/term/.

Edit sites (40 paths):

- examples/io.lang (new): echo, greet, count, twoWrites and the guest
  helpers `trace` and `result`.
- test/eval/expect.txt: the 12 rows `io ...`.
- test/json/io.json (new): the golden of examples/io.lang.
- test/term/ (30 new files): the run fixtures echo, end-of-input,
  no-newline, args, empty-input, two-writes, lines-1000 and spin (.lang,
  .out and .code, and .in, .args or .err when the row needs it).
- test/terminal.c: an optional NAME.err (D10).
- test/path-regressions.c: the helper `io_loop_rounds` and the cases 205
  and 206.
- docs/PLAN.md: the section 6.1 note of Q2, the section 7 note of Q8, the
  row S5 in section 8, and O21, O22 and O23 in section 9.
- formers/FORMERS.md: the IO case of F5 and of F7. formers/tcc-json.md:
  the S5 shapes. README.md: the console programs. docs/STATUS.md: this
  block.

Deviations:

- D10: terminal.c reads an optional NAME.err. The standard error of the
  run must start with its text. The s3 prompt asked for EVAL_FUEL on
  stderr, and run_fixture did not read stderr.
- D11: spin gives OOM, not EVAL_FUEL. spin is
  `unfold (fun (u : Unit) => tau Unit Unit u) unit`. Its standard error
  is `langc: OOM: main: the arena limit is reached`: the arena fills in
  about 1 s, before 20000000 steps. spin.err holds the full diagnostic line.
  The USER ruling Q-C1 (a) keeps this with no code change, and O22 has
  the note (a reclaim at each `tau` can give EVAL_FUEL).
- D12: the S4 ruling names the open item O21, but section 9 did not have
  it. Chunk C adds O21 before O22. The EVAL_FUEL text of the chunk B
  observation is the new item O23, not a part of O22.
- D13: test/term has 30 new files, not 32. end-of-input and two-writes
  have no NAME.in. Thus chunk C part 1 has 35 paths, not 37.

Mutants (kickoff section 4). The run did `git add` of the 35 chunk C
paths first (staged tree 0515e274) and `make -B` for each rebuild. After
each run, it restored the file and examined `git diff`. After the 2
runs, `make -B check` passes at the gate counts and the tree is 0515e274.

| Id | File | Edit | First killer | Result |
|---|---|---|---|---|
| M7 | src/runtime/driver.c | stop at `tau` as at `ret` | path regression echo (status 0, 0 bytes) | KILLED |
| M8 | src/front/check.c | `rule_bind` elaborates to `ioMap` | gate.sh eval io bindOrder | KILLED |

- M7: io_echo is `bind readLine ...`, thus a `tau` comes before its
  write. The chunk B case echo runs before the new cases. 8 of the 206
  path regressions fail, `the ioBind effect order` and `ioLoop of 1000
  rounds` among them.
- M8: the mutant elaborates `bind t f` at IO to `ioMap A (IO B) f t` and
  keeps the type `IO B`. examples/io.lang checks. bindOrder gives
  `["a","tau","ret"]` in place of `["a","tau","b","ret"]`. gate.sh has 6
  failures: bindOrder, echoTrace, echoCut, countTrace, greetTrace and
  json examples/io.lang.

S5 close: chunks A, B and C are in, with the rulings Q1 to Q12 = (a) and
Q-C1 = (a). 13 of 13 mutants are KILLED (M1 to M6 and M9 to M13 in chunk
B, M7 and M8 in chunk C). The final gate is examples 32, parse refusals
14, check refusals 81, evals 163, json 32, json refusals 4, `gate: 0
failures`, regressions 6, printer regressions 2, path regressions 206
and terminal 12. The next slice is S6 (the filesystem operations 2 to
10, docs/PLAN.md section 8).

## S6a:  the filesystem read operations (2026-10-20)

### Chunk A:  layer and check

Chunk A adds the layer of the read operations 2, 4, 6, 8 and 10 (S6 Q1,
Q2 and Q15 (a)). domain/domain.lang adds 5 constructors to IOF after
`argsOp`, in the operation order:  `listDirOp`, `findOp`, `readFileOp`,
`searchOp` and `diskUsageOp` (12 fields). It adds the defs `listDir`,
`find`, `readFile`, `search` and `diskUsage` in the form of `args`, and
the 5 arms in each leg of `ioBind` and in `ioLoop`. Each fold over IOF
now takes 10 functions, then the target. examples/io.lang adds the 5 arms
in `layers` and `result`. Each arm gives a fixed `inr` response:  `[]`
for listDir, find and search, `{}` for diskUsage and `"text"` for
readFile. The 5 trace defs bind the operation into a `write` of the
response. driver.c does not change (chunk B).

| Suite | Count |
|---|---|
| examples | 32 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 84 |
| evals | 168 |
| json | 32 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 206 checked, 0 failed |
| terminal | 12 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. The dash sweep is empty.

Edit sites:

- domain/domain.lang:  the IOF line, its comment, the IO monad comment,
  the 5 defs after `args`, `ioBind` (2 legs) and `ioLoop`.
- examples/io.lang:  the comment, `layers`, `result`, `showJson`,
  `showText` and the 5 trace defs. test/eval/expect.txt:  5 rows.
  test/json/io.json:  the 5 trace texts.
- test/check:  io-listdir-nat.lang, io-find-arity.lang and
  io-readfile-bind.lang, each TYPE_MISMATCH.
- test/path-regressions.c:  the 6 guest folds over IOF and the budget of
  `ioLoop of 1000 rounds` (D2, D3).
- docs/PLAN.md:  `### USER ruling (S6)` and the section 8 rows S6a and
  S6b.

| Id | Deviation |
|---|---|
| D1 | The prompt names 10 field names. The 5 rows have 12 (2, 3, 2, 3, 2). The name probe tested all 22 names (5 defs, 5 constructors, 12 fields):  `langc check` accepts a def of each name, and the control `def args` gives REFUSE_NAME (rule R4). No name is `Bool` (RESERVED). |
| D2 | Kickoff 1.1 counts 5 fold sites over IOF. test/path-regressions.c has 6 more guest folds over `out` (lines 123 and 1212 to 1220) with the 5 S5 arms. After the layer edit, the 3 accept cases failed at the fold arity, and the 3 refusal cases (1212, 1214, 1216) gave TYPE_MISMATCH for the fold arity, not for the universe. Each fold now has the 5 new arms. Each refusal again gives `expected a term of type Type 0, found a term of type Type 1` (`langc check` by hand). |
| D3 | The path regression `ioLoop of 1000 rounds` (budget 300) stopped at EVAL_FUEL in the first round. A budget probe gives the minimum 330 (290 at S5:  8 fuel for each new constructor in the folds of one round). The budget is now 340 (the S5 margin of 10). The 4 constructors of S6b add about 32:  S6b chunk A sets the budget again. |
| D4 | The USER gave no letter for S6. The PLAN block records each Q as the default (a) (prompt section 0). |

| Id | Mutant | Killer |
|---|---|---|
| M1 | ioBind leg `inl`:  the searchOp arm gives `q p` | gate.sh `FAIL eval io searchTrace` (KILLED) |
| M2 | `find`:  `findOp ... g r` | gate.sh `FAIL eval io findTrace` (KILLED) |

Each mutant ran after `git add`, with `make -B check`, and was restored
from the index. M3 to M7 run in chunk C.

### Chunk B:  driver and path regressions

Chunk B adds the C side of the read operations 2, 4, 6, 8 and 10 (S6
Q7). driver.h adds `TrashForm` and `IoEnv` (budget, in, out, argc, argv,
trash_root, trash_form, force_exdev). `io_run` takes the env. driver.c
adds the Json makers (`jnum`, `jobj`, `jfNil`, `jfCons`), the key and
kind tables (made once in `io_run_init`), 5 Layer values with their
`io_step` cases and the 5 operations:  `list_dir`, `find_paths`,
`read_file`, `search_text` and `disk_usage`. The walk uses `lstat` and
follows no link. listDir and find sort the names with `strcmp`. find
matches the base name with `fnmatch` (flags 0). search skips a file with
a NUL byte in its first 8 KiB, splits each file at `\n` and compares
bytes. diskUsage gives `total`, `free` and `available` from `statvfs`
(each block count times `f_frsize`). A value above INT64_MAX is decimal
text. rt_main.c sets the trash root from HOME (macOS:  `HOME/.Trash`;
else `XDG_DATA_HOME/Trash` or `HOME/.local/share/Trash`).
test/path-regressions.c adds the tree helpers and 33 read rows over one
tree, build/fs/pr/read.

| Suite | Count |
|---|---|
| examples | 32 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 84 |
| evals | 168 |
| json | 32 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 239 checked, 0 failed |
| terminal | 12 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. The dash sweep is empty.

Edit sites:

- src/runtime/driver.h:  `TrashForm`, `IoEnv` and the `io_run`
  prototype.
- src/runtime/driver.c:  `IoNames`, the key and kind tables, `IoRun`,
  the 5 Layer values and their `io_step` cases, `fs_text`, `fs_fail`,
  `fs_root_stat`, `fs_walk`, `fs_entry`, `fs_scan`, `fs_read`, the 5 operations and
  `json_num`.
- src/runtime/rt_main.c:  `trash_root` and the env.
- test/path-regressions.c:  `io_driver_exec`, `io_driver_run`,
  `fs_reset`, `FsForm`, `FsItem`, `fs_item`, `fs_tree`, `fs_read_items`,
  `fs_late`, `fs_source`, `fs_case`, `fs_near`, `fs_disk_usage`,
  `fs_three_ops` and `fs_read_rows` (called last in main).

| Id | Deviation |
|---|---|
| D5 | The kickoff gives no text for 3 refusals. Chunk B uses fixed texts:  `NAME: the path holds a NUL byte` (no path:  the path holds the NUL byte), `find: ROOT: the glob holds a NUL byte` and `search: ROOT: the search text is empty`. |
| D6 | A walk error below the root names the path that failed, not the root. |
| D7 | When `opendir` of a search root gives ENOTDIR, search reads the root as one file (row `search file root`). A missing root keeps ENOENT (row `search missing root`). |
| D8 | diskUsage of a file path gives the object, not `inl`:  `statvfs` takes a file (row `diskUsage file path`). |
| D9 | A full read of driver.c found 1 defect. In `search_text` (line 588), the ENOTDIR branch of a file root reset `failed` after an OOM in `fs_fail`, and the run continued with a diagnostic set. The branch now also needs `response != NULL`. Each other NULL response has an OOM diagnostic (`new_value` in eval.c calls `oom`;  `arena_text` and `hit_push` call `diag_fail`). |
| D10 | jsonRender (src/front/jsontext.c `escape_byte`) writes `\u00XX` for each byte below 0x20. Thus the goldens hold `\u000a` for `\n`, `\u000d` for `\r` and `\u0000` for NUL. |
| D11 | The budget probe (a runner script under $TMPDIR;  probe.c includes path-regressions.c with `main` renamed):  `fs_three_ops` (diskUsage, readFile, listDir, then `write "ok"`) fits in one segment at budget 271. At 270 it gives status 1 and EVAL_FUEL. The row uses 281 (`FS_SEGMENT_BUDGET`, the minimum + 10). |
| D12 | `io_driver_run` is now 2 parts:  `io_driver_exec` (the status, the output bytes and the Diag) and the compare. `io_driver_exec` makes and releases its own arena. The Diag holds `def` and `msg` inline, thus it stays valid after the release. The rows `diskUsage values` and `diskUsage file path` use `io_driver_exec` and parse the output. |
| D13 | A failure of `fs_reset` or `fs_tree` adds 1 failure to the count. The 33 rows run after it and fail at their own compare. |

Chunk B runs no mutants. M3 to M7 (driver.c) run in chunk C. Their
killers are the rows `listDir sorted`, `find link not walked`, `readFile
NUL`, `search binary` and `diskUsage values`.

The staged review found that a link supplied as the root was followed by
listDir, find and search, against S6 Q11. The walk now inspects the root
with lstat before opendir, including a root with trailing slashes. Search
skips a link root and reads a regular file root directly. This replaces
the ENOTDIR fallback described in D7 and D9. Four new rows failed before
the fix. Eight added rows cover root links, trailing slashes, a dangling
link and readFile following a link. After the fix, `make check` passes,
including 239 path regressions and 12 terminal rows.

### Chunk C:  examples, terminal rows, mutants and docs

Chunk C adds examples/fs.lang, 5 fs terminal rows and the mutants M3 to
M7. driver.c does not change. examples/fs.lang has closed functions over
sample responses in the form that the driver gives:  `itemsOf`,
`fieldOf`, `textOf` and `numberOf` (block folds over Json), then `names`
(listDir), `paths` (find), `hitTexts` (search) and `total` (diskUsage).
No IO runs:  the gate evaluates 4 defs. test/terminal.c adds the tables
`fs_rows` and `fs_items` and the helper `fs_tree`. Each fs row gets its
own tree under build/fs/term/NAME before the spawn. The runner removes
build/fs/term at the start. The rows list-dir, find-glob, read-file,
search-text and disk-usage each write the response (disk-usage writes
the key names only).

| Suite | Count |
|---|---|
| examples | 33 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 84 |
| evals | 172 |
| json | 33 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 239 checked, 0 failed |
| terminal | 17 checked, 0 failed |

Edit sites:

- examples/fs.lang (new), test/json/fs.json (new), test/eval/expect.txt
  (4 rows:  `listNames`, `foundPaths`, `hitLines`, `usageTotal`).
- test/terminal.c:  the header comment, `FsKind`, `FsItem`, `fs_rows`,
  `fs_items`, `fs_tree`, and in `main` the build/fs/term cleanup and the
  `fs_tree` call before `run_fixture`.
- test/term:  list-dir, find-glob, read-file, search-text and disk-usage
  (each `.lang`, `.code` and `.out`).
- Docs:  docs/PLAN.md (the section 6.2 S6a note, the section 8 row S6a),
  formers/FORMERS.md (F7 `IO A` and the matrix row F7), formers/tcc-json.md
  (`## S6 shapes`) and README.md (the S6a paragraph).

| Id | Deviation |
|---|---|
| D14 | HEAD is 638f37c, the USER commit of chunk B with the review fix (tree 54b7173d, not the staged tree 266705ee). The path regressions are 239, not 231. The chunk C gate target uses 239. The mutant sites moved:  M3 line 388, M4 line 364, M5 line 517, M6 line 572, M7 line 648. |
| D15 | M5 uses `strnlen (bytes, len)` in place of `strlen (bytes)`. The `fs_read` buffer has no NUL after the bytes, thus `strlen` reads past the buffer for a file with no NUL byte. At the row the effect is the same:  the length stops at the first NUL byte. |
| D16 | The first killer of M4 is `listDir sorted` (with `stat` the link `beta` gets the kind `file`), not `find link not walked`. listDir and find use the same `fs_entry`. `find link not walked` also fails under M4 (5 rows fail). |
| D17 | The find-glob tree holds a link `link` to `sub`:  the output has no path under `link`. The search-text tree holds `bin.dat` with a NUL byte:  the output has no hit in it. |
| D18 | The docs session started on a3b31e0, the USER commit of the chunk C code (tree 2590793a, the staged tree of session 1), not on 638f37c. The docs are a separate change on a3b31e0 (USER ruling 2026-10-21). |

| Id | Mutant (driver.c) | First killer | Result |
|---|---|---|---|
| M3 | `fs_walk`:  the skip of `.` and `..` only when `deep` is not 0 | path regression `listDir sorted` (3 rows fail) | KILLED |
| M4 | `fs_entry`:  `stat` in place of `lstat` | path regression `listDir sorted` (D16;  5 rows fail) | KILLED |
| M5 | `read_file`:  the Text length from `strnlen` (D15) | path regression `readFile NUL` (1 row fails) | KILLED |
| M6 | `search_text`:  no 8 KiB NUL test (`1 \|\| memchr`) | path regression `search binary` (1 row fails) | KILLED |
| M7 | `disk_usage`:  `total` from `f_bsize` in place of `f_frsize` | path regression `diskUsage values` (2 rows fail) | KILLED |

Each mutant ran after `git add`, with `make -B check`, and was restored
with `git checkout -- src/runtime/driver.c`. `git diff --quiet` passed
after each restore. Under M7 the total was 126562507685888 (256 times
the real total:  `f_bsize` 1048576, `f_frsize` 4096).

7 of 7 S6a mutants KILLED.

## S6b:  the filesystem write operations (2026-10-21)

### Chunk A:  layer and check

Chunk A adds the layer of the write operations 3, 5, 7 and 9 (S6 Q1,
Q2 and Q15 (a)). domain/domain.lang adds 4 constructors to IOF after
`diskUsageOp`, in the operation order:  `makeDirOp`, `moveOp`, `copyOp`
and `trashOp` (10 fields). Thus each S6a fold arm keeps its place. It
adds the defs `makeDir`, `move`, `copy` and `trash` (each at
`Sum Text Unit`) in the form of `args` after `diskUsage`, and the 4 arms
in each leg of `ioBind` and in `ioLoop`. Each fold over IOF now takes 14
functions, then the target. examples/io.lang adds the 4 arms in `layers`
and `result`. Each arm gives the fixed response `inr unit`. The 4 trace
defs bind the operation into a `write` of the response (`showUnit` gives
`unit`). driver.c does not change (chunk B).

| Suite | Count |
|---|---|
| examples | 33 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 86 |
| evals | 176 |
| json | 33 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 239 checked, 0 failed |
| terminal | 17 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. The dash sweep is empty.

The name probe tested the 18 names (4 defs, 4 constructors, 10 fields)
against `RESERVED` (`{"Bool"}`), the domain, the quoted core names in
src/front and the guest defs in examples/ and test/:  no hit.

Edit sites:

- domain/domain.lang:  the IOF line, its comment, the IO monad comment,
  the 4 defs after `diskUsage`, `ioBind` (2 legs) and `ioLoop`.
- examples/io.lang:  the comment, `layers`, `result`, `showUnit` and the
  4 trace defs. test/eval/expect.txt:  4 rows. test/json/io.json:  the 4
  trace texts (the S6a text is an exact prefix of the new text).
- test/check:  io-move-nat.lang (`expected a term of type Text, found a
  term of type Nat`) and io-makedir-bind.lang (`the binder type Json
  differs from the expected type Sum Text Unit`), each TYPE_MISMATCH.
- test/path-regressions.c:  the 4 new arms in each of the 6 guest folds
  over `out`, the budget of `ioLoop of 1000 rounds` and
  `FS_SEGMENT_BUDGET` (D2, D3). The 3 refusal cases of the guest folds
  again give `expected a term of type Type 0, found a term of type
  Type 1`.

Budgets (one runner script under $TMPDIR each;  the probe binary reads
the budget from the environment and bisects):

| Row | S6a minimum | S6b A minimum | Budget |
|---|---|---|---|
| `ioLoop of 1000 rounds` | 330 | 362 (361 gives EVAL_FUEL) | 372 |
| `layer 3 operations at one segment` | 271 | 295 (294 gives EVAL_FUEL) | 305 |

| Id | Deviation |
|---|---|
| D1 | Precondition:  HEAD 71b0895 (USER, on a3b31e0) has the tree f838339c, not the staged tree fc0246e4. The USER changed README.md, docs/PLAN.md and formers/tcc-json.md (the error text forms of the input validation) before the commit. The difference is in docs only, thus the build went on. |
| D2 | The prompt names only the budget of `ioLoop of 1000 rounds`. The 4 new constructors also make `layer 3 operations at one segment` (`FS_SEGMENT_BUDGET` 281, S6a B D11) stop at EVAL_FUEL. A probe of the same form gives the minimum 295 (S6a 271 + 24:  3 operations through `ioBind`). The budget is now 305 (the minimum + 10). |
| D3 | The `ioLoop` minimum is 362 (S6a 330 + 32:  8 fuel for each new constructor in the folds of one round, as kickoff 1.6 gives). The budget is now 372 (the minimum + 10). |
| D4 | The response text of a write operation in the traces is `unit` (`showUnit`). The kickoff and the prompt name no text. |

| Id | Mutant | Killer |
|---|---|---|
| M8 | `copy`:  `copyOp ... t f` (from and to swapped) | gate.sh `FAIL eval io copyTrace` (KILLED) |

M8 ran after `git add`, with `make -B check`, and was restored with
`git checkout -- domain/domain.lang` (`git diff --quiet` gives 0). M9 to
M13 run in S6b chunk C (driver mutants).

### Chunk B:  driver and path regressions

Chunk B adds the driver of the write operations 3, 5, 7 and 9 (kickoff
1.2, S6 Q6 and Q7 (a)) and 23 path regressions. Each response is
`inr unit`, or `inl` of the text `OP: PATH: TEXT`. The guest layer does
not change (chunk A), thus the budgets do not change.

| Suite | Count |
|---|---|
| examples | 33 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 86 |
| evals | 176 |
| json | 33 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 262 checked, 0 failed |
| terminal | 17 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. `git diff --check` and the dash
sweep are empty. The budgets of `ioLoop of 1000 rounds` (372) and
`FS_SEGMENT_BUDGET` (305) pass with no change.

Edit sites:

- src/runtime/driver.c:  `#include <time.h>`;  `IoNames` (`make_dir`,
  `move`, `copy`, `trash`);  `Layer` (`LAYER_MAKE_DIR`, `LAYER_MOVE`,
  `LAYER_COPY`, `LAYER_TRASH`);  `io_names` (the field counts 2, 3, 3
  and 2 of `makeDirOp`, `moveOp`, `copyOp` and `trashOp`;  the
  diagnostic text says `S6b shape`);  `layer_of`;  4 `io_step` cases
  (`-Wswitch-enum`). The new functions between `disk_usage` and
  `io_run_init`:  `fs_unit`, `FsFault`, `fs_fault` (it keeps the first
  failure), `fs_fault_value`, `fs_join`, `fs_write_all`, `make_dir`,
  `fs_copy_file` (O_EXCL, then `fchmod (mode & 07777)`), `fs_copy_dir`
  (mkdir 0700, the entries, then `chmod`), `fs_copy_link`, `fs_copy`,
  `fs_inside` (the realpath of the parent of TO, the last slashes cut),
  `fs_copy_top`, `fs_remove`, `fs_two_paths`, `fs_there`, `move_path`,
  `copy_path`, `trash_name`, `trash_dir`, `trash_info`, `trash_macos`,
  `trash_xdg` and `trash_path`. driver.h, rt_main.c and the `io_run`
  callers do not change (IoEnv already has `trash_root`, `trash_form`
  and `force_exdev`).
- test/path-regressions.c:  the file statics `pr_trash_root`
  (`PR_TRASH_ROOT`, build/fs/pr/trash), `pr_trash_form` and
  `pr_force_exdev` that `io_driver_exec` gives to IoEnv (a row sets
  them, then sets the defaults back);  `fs_unit_source` and
  `fs_write_case`;  the tree checks `fs_is`, `fs_gone`, `fs_bytes`,
  `fs_mode`, `fs_target` and `fs_trash_info` (each prints a FAIL line
  and adds no case);  `FS_W`, `FS_COUNT` and 13 item tables;
  `fs_write_rows` after `fs_read_rows` in `main`.

The 23 rows (R is the row root under build/fs/pr/;  each row makes its
own tree after the read rows reset build/fs/pr/):

| Row | Tree | Response | Tree checks |
|---|---|---|---|
| `makeDir parents` | empty | `unit` | R/a/b/c is a directory |
| `makeDir there` | d | `unit` | R/d is a directory |
| `makeDir file there` | f | `inl makeDir: R/f: File exists` | the bytes of R/f |
| `makeDir parent file` | f | `inl makeDir: R/f/sub: Not a directory` | the bytes of R/f |
| `move file` | a.txt | `unit` | a.txt gone, the bytes at b.txt |
| `move directory` | d, d/f.txt | `unit` | d gone, e/f.txt |
| `move destination there` | a.txt, b.txt | `inl move: R/b.txt: File exists` | the bytes of both |
| `move missing source` | empty | `inl move: R/none: No such file or directory` | b.txt not made |
| `move EXDEV` (`pr_force_exdev` 1) | d, d/f.txt (0640), d/l to f.txt | `unit` | d gone, e mode 0755, e/f.txt bytes and mode 0640, e/l to f.txt |
| `copy mode` | a.sh (0777) | `unit` | b.sh mode 0777 under umask 022, the bytes of a.sh and b.sh |
| `copy tree link` | d, d/f.txt, d/sub, d/sub/g.txt, d/l to f.txt | `unit` | e/f.txt, e/sub, e/sub/g.txt, e/l a link to f.txt, d/l and d/f.txt stay |
| `copy destination there` | a.txt, b.txt | `inl copy: R/b.txt: File exists` | the bytes of both |
| `copy into own tree` | d, d/f.txt | `inl copy: R/d/sub: the destination is in the source tree` | d/sub not made |
| `copy missing source` | empty | `inl copy: R/none: No such file or directory` | b.txt not made |
| `trash macOS form` (root R/home/.Trash) | a.txt, home | `unit` | a.txt gone, .Trash/a.txt, .Trash mode 0700 |
| `trash collision` (root R/home/.Trash) | a.txt, home/.Trash/a.txt | `unit` | a.txt gone, `.Trash/a 2.txt` new bytes, `.Trash/a.txt` old bytes |
| `trash XDG form` (TRASH_XDG, root R/data/Trash) | a.txt, data | `unit` | a.txt gone, files/a.txt, info/a.txt.trashinfo (D8) |
| `trash missing path` (root R/home/.Trash) | home | `inl trash: R/none: No such file or directory` | R/home/.Trash not made |
| `layer makeDir copy listDir` | src.txt | `[{"name":"dst.txt","kind":"file"}]` | the bytes of new/sub/dst.txt |
| `trash XDG missing parents` (root R/home/.local/share/Trash) | a.txt, home | `unit` | missing parents made, a.txt gone, files/a.txt bytes and info/a.txt.trashinfo |
| `copy restrictive umask` (umask 0777) | d, d/f.txt (0640), d/l to f.txt | `unit` | e mode 0755, e/f.txt bytes and mode 0640, e/l readable and pointing to f.txt |
| `trash restrictive umask` (umask 0777, root R/home/.Trash) | a.txt, home | `unit` | a.txt gone, .Trash mode 0700, .Trash/a.txt bytes |
| `trash XDG restrictive umask` (umask 0777, root R/home/.local/share/Trash) | a.txt, home | `unit` | missing parents made, Trash, files and info mode 0700, note mode 0600, file bytes and note contents, source gone |

The labels `makeDir parents`, `move file`, `move destination there`,
`copy mode` and `trash macOS form` are the killer rows of kickoff
section 4 (M9 to M13 run in chunk C).

| Id | Deviation |
|---|---|
| D1 | makeDir names the path as given:  a file at the path gives `File exists`, a file at a parent gives `Not a directory`, and an empty path gives ENOENT. The rows `makeDir file there` and `makeDir parent file` test the first two. No row tests the empty path. |
| D2 | move and copy do `lstat (TO)` first:  a TO that is there gives `OP: TO: File exists` (`rename` replaces a file and an empty directory with no error, kickoff section 5). A rename error names FROM. The rows `move destination there`, `copy destination there` and `move missing source` test this. |
| D3 | The EXDEV leg of move (or `force_exdev`) runs `fs_copy_top`, then `fs_remove (FROM)`. A failed copy keeps the source and the partial destination:  the driver does not delete a path that it did not surely make. The row `move EXDEV` tests the leg that succeeds only. |
| D4 | `fs_copy_top` also guards the EXDEV leg of move:  without the in-tree test, a move of `d` to `d/sub` copies with no end. The row `copy into own tree` tests the copy. No row tests the move. |
| D5 | Fixed texts (not `strerror`):  `copy: TO: the destination is in the source tree`;  `OP: PATH: copy cannot copy this kind (not a file, a directory or a link)`;  `trash: PATH: there is no trash directory (no HOME)`. Only the first has a row. |
| D6 | trash does `lstat (PATH)` first:  a missing path gives `trash: PATH: No such file or directory` before the driver makes the root (the row `trash missing path` checks that the root is not there). The name is the base name with the last slashes cut. At a collision, ` N` goes before the last extension (a leading dot is not an extension):  the row `trash collision`. |
| D7 | The XDG form uses the same names. It checks `files/NAME` with lstat, makes `info/NAME.trashinfo` with O_EXCL (at EEXIST, the next name), then renames. When the rename fails, it removes only the info file. The info text:  `[Trash Info]\nPath=`, the percent encoded absolute path (the cwd, `/` and a relative path;  `A-Z a-z 0-9 - . _ ~ /` are kept), then `\nDeletionDate=YYYY-MM-DDThh:mm:ss\n` (the local time). |
| D8 | The row `trash XDG form` encodes the cwd as the driver does. The prompt gives the raw getcwd text. The two texts are the same when the cwd holds only kept bytes. The encode keeps the row correct in a checkout path with a space. The row checks the 19 date bytes by their shape. |
| D9 | The rows have more tree checks than the prompt names:  `move EXDEV` checks the mode 0755 of the directory (the `chmod` at the end of `fs_copy_dir`), `copy mode` checks that the source stays, and `layer makeDir copy listDir` checks the bytes of dst.txt. |

Review fixes add four rows to the 19 kickoff rows. The staged driver
passed the original 258 path regressions, then failed all four new rows.
XDG trash now makes missing parent directories, so a fresh home without
`.local/share` works. Newly created trash directories have mode 0700
and XDG info files have mode 0600 even under umask 0777. Existing
directory modes stay unchanged. Copy makes its temporary directory
usable before copying children, then restores the source mode. On macOS
it also preserves symlink modes without following the links: umask can
otherwise make a copied link unreadable. The copy row checks a file,
directory and symlink under that mask. All four rows pass after the fixes.

### Chunk C:  examples, terminal rows, mutants and docs

Chunk C adds 3 evals to examples/fs.lang, 4 fs terminal rows and the
mutants M9 to M13. driver.c does not change. examples/fs.lang adds
`faultOf` (the text of an `inl` response, `""` at `inr unit`) and
`faults` (the texts of the `inl` responses of a list, in the list order)
at the sample responses `made`, `refused` and `steps`. test/terminal.c
adds the rows make-dir, move-refuse, copy-tree and trash-home. Each
guest program writes the response, then the listDir response that shows
the tree after the operation (move-refuse also writes the bytes of
b.txt). trash-home runs with a copy of the environment that has
HOME=CWD/build/fs/term/trash-home/home (`fixture_env`):  the trash goes
into that HOME/.Trash, never the real HOME. terminal.c does not call
`setenv`.

| Suite | Count |
|---|---|
| examples | 33 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 86 |
| evals | 179 |
| json | 33 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 262 checked, 0 failed (D1) |
| terminal | 21 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. `git diff --check` and the dash
sweep are empty.

Edit sites:

- examples/fs.lang:  the S6b comment, `noStep`, `faultOf`, `faults`,
  `made`, `refused`, `steps`, `madeFault`, `refusedFault` and
  `stepFaults`. test/eval/expect.txt:  3 rows. test/json/fs.json:  7 new
  instances after the 11 instances of S6a, which do not change.
- test/terminal.c:  the header comment, `MAX_ENV`, `run` (the parameter
  ENVP;  the other callers give `environ`), `fs_rows` (9 rows), 8
  `fs_items` lines, `fixture_env`, and in `run_fixture` the environment
  of the run.
- test/term:  make-dir, move-refuse, copy-tree and trash-home (each
  `.lang`, `.code` and `.out`).
- Docs:  docs/PLAN.md (the row S6b, the S6b note after O16) and
  README.md (the S6b paragraph).

| Eval | Value |
|---|---|
| `madeFault` (`faultOf` at `inr unit`) | `""` |
| `refusedFault` | `"move: d/b.txt: File exists"` |
| `stepFaults` (3 responses, one `inl`) | `cons "trash: d/none: No such file or directory" nil` |

| Row | Tree | Output |
|---|---|---|
| make-dir | empty | `unit`, then `[{"name":"b","kind":"dir"}]` (makeDir of a/b made a) |
| move-refuse | a.txt, b.txt | `move: build/fs/term/move-refuse/b.txt: File exists`, the bytes `b` of b.txt, then a.txt and b.txt |
| copy-tree | d, d/f.txt, d/sub, d/l to f.txt | `unit`, e holds f.txt (file), l (link) and sub (dir), then the tree holds d and e |
| trash-home | a.txt, home | `unit`, the tree holds home only, then HOME/.Trash holds a.txt |

| Id | Mutant (driver.c) | First killer | Result |
|---|---|---|---|
| M9 | `move_path`:  `0 &&` before the `fs_there (TO)` test (line 902;  no lstat, the rename replaces TO) | path regression `move destination there` (1 row fails) | KILLED |
| M10 | `fs_copy_file`:  `((void)mode, 1)` in place of the `fchmod` (line 766;  D2) | path regression `move EXDEV` (D2;  3 rows fail, `copy mode` among them) | KILLED |
| M11 | `trash_macos`:  `unlink (path)` in place of `rename (path, dest)` (line 1003) | path regression `trash macOS form` (3 rows fail) | KILLED |
| M12 | `make_dir`:  `if (i < len) continue;` (one `mkdir` of the full path, line 738;  D3) | path regression `makeDir parents` (2 rows fail) | KILLED |
| M13 | `layer_of`:  moveOp gives `LAYER_COPY` (line 155) | path regression `move file`:  a.txt stays (5 rows fail) | KILLED |

Each mutant ran after `git add`, with `make -B check`, and was restored
with `git checkout -- src/runtime/driver.c`. `git diff --quiet` passed
after each restore. 5 of 5 S6b driver mutants KILLED (M8 is KILLED in S6b chunk A).

The USER live trash probe (agent-lang-work/S6b-trash-probe.sh, outside
the sandbox, at the real HOME):  PASS. The USER ran it on 2026-10-21 at
13:18, in the S6 close session. The response is `unit` and the probe rc
is 0. `ls -l` of the source gives `No such file or directory`.
`ls -l ~/.Trash` shows one probe entry,
`agent-lang-trash-probe-20261021131849.txt` (32 bytes, the probe text).

| Id | Deviation |
|---|---|
| D1 | HEAD is 23aadaa, the USER commit of chunk B with review fixes (tree ccd269b2, not the staged tree 43e5172b). driver.c:  `trash_dir` makes the missing parents with mode 0700, `fs_copy_dir` and `fs_copy_link` keep usable modes under umask 0777, and the XDG info file gets mode 0600. path-regressions.c:  4 rows. The path regressions are 262, not 258. The USER ruled (2026-10-21) to use HEAD as the base. The mutant lines are on HEAD. |
| D2 | M10 as `1` in place of the `fchmod` failed at check-clang (`-Wunused-parameter`:  `mode` unused) before a test ran. M10 uses `((void)mode, 1)`:  `mode` stays used, and the copy keeps the mode of the `open` (0600). The first killer is `move EXDEV` (its EXDEV leg runs `fs_copy_file`;  e/f.txt has the mode 0600, not 0640), not `copy mode`:  make reaches the row `move EXDEV` first. `copy mode` also fails (3 rows fail). |
| D3 | The text of the M12 site occurs 2 times (`make_dir` line 738 and `trash_dir`). M12 edits the first only. |
| D4 | The terminal goldens hold the macOS form:  on Linux, trash-home uses the XDG trash under HOME/.local/share and its listDir of HOME/.Trash differs (kickoff section 5:  the goldens hold the macOS texts). The review fix removes the inherited XDG_DATA_HOME from the guest environment so that this trash also stays under the fixture HOME. |
| D5 | The chunk B D-rows D1, D3, D4 and D5 still have no row (the path regression count stays). The PLAN S6b note names them as not tested. |

#### Chunk C staged review (2026-10-21)

`fixture_env` now removes the inherited XDG_DATA_HOME: on Linux that
variable takes precedence over HOME and could send a fixture file to the
parent's trash directory. It also checks the length returned by
`snprintf`. A working directory that fits the 512-byte cwd buffer can
still leave too little room for the HOME suffix; the guest must not run
with that truncated path.

test/terminal-env.c checks the copied environment, preservation of the
parent environment, other fixtures and an overlong HOME. Before the
fix, the external-root and long-path checks fail. Makefile runs these
four checks as part of `make check` and includes the source in check-clang.

## S6 close:  the filesystem operations 2 to 10 (2026-10-21)

S6 is DONE. S6a added the filesystem read operations 2, 4, 6, 8 and 10
(`listDir`, `find`, `readFile`, `search`, `diskUsage`). S6b added the
write operations 3, 5, 7 and 9 (`makeDir`, `move`, `copy`, `trash`).
The rulings Q1 to Q16 are (a) (docs/PLAN.md, `### USER ruling (S6)`).
The base is 8534b3b, the USER commit of S6b chunk C with the USER review
fix (D1). The close changes the docs only:  docs/PLAN.md (the row S6b)
and docs/STATUS.md (the trash probe in S6b chunk C, and this section).

| Suite | S5 end | S6 end |
|---|---|---|
| examples | 32 | 33 checked, 0 failed |
| parse refusals | 14 | 14 |
| check refusals | 81 | 86 |
| evals | 163 | 179 |
| json | 32 | 33 |
| json refusals | 4 | 4 |
| gate | 0 failures | 0 failures |
| regressions | 6 | 6 checked, 0 failed |
| printer regressions | 2 | 2 |
| path regressions | 206 | 262 checked, 0 failed |
| terminal environment | (no suite) | 4 checked, 0 failed |
| terminal | 12 | 21 checked, 0 failed |

`make -B check-clang` (`cc -fsyntax-only`) gives rc 0. `git diff
--check` and the dash sweep are empty.

| Id | Chunk | Mutant | First killer | Result |
|---|---|---|---|---|
| M1 | S6a A | ioBind leg `inl`:  the searchOp arm gives `q p` | gate.sh `FAIL eval io searchTrace` | KILLED |
| M2 | S6a A | `find`:  `findOp ... g r` | gate.sh `FAIL eval io findTrace` | KILLED |
| M3 | S6a C | `fs_walk`:  the skip of `.` and `..` only when `deep` is not 0 | path regression `listDir sorted` | KILLED |
| M4 | S6a C | `fs_entry`:  `stat` in place of `lstat` | path regression `listDir sorted` | KILLED |
| M5 | S6a C | `read_file`:  the Text length from `strnlen` | path regression `readFile NUL` | KILLED |
| M6 | S6a C | `search_text`:  no 8 KiB NUL test | path regression `search binary` | KILLED |
| M7 | S6a C | `disk_usage`:  `total` from `f_bsize` in place of `f_frsize` | path regression `diskUsage values` | KILLED |
| M8 | S6b A | `copy`:  `copyOp ... t f` (from and to swapped) | gate.sh `FAIL eval io copyTrace` | KILLED |
| M9 | S6b C | `move_path`:  no `fs_there (TO)` test | path regression `move destination there` | KILLED |
| M10 | S6b C | `fs_copy_file`:  `((void)mode, 1)` in place of the `fchmod` | path regression `move EXDEV` | KILLED |
| M11 | S6b C | `trash_macos`:  `unlink (path)` in place of `rename (path, dest)` | path regression `trash macOS form` | KILLED |
| M12 | S6b C | `make_dir`:  one `mkdir` of the full path | path regression `makeDir parents` | KILLED |
| M13 | S6b C | `layer_of`:  moveOp gives `LAYER_COPY` | path regression `move file` | KILLED |

13 of 13 S6 mutants KILLED. The mutant rows of each chunk give the
lines and the number of rows that fail.

Open items:

- S6b chunk B D1:  no path regression tests an empty `makeDir` path.
- S6b chunk B D3:  no path regression tests a failed copy leg of an
  `EXDEV` move (the source and the partial destination stay).
- S6b chunk B D4:  no path regression tests an `EXDEV` move into its own
  tree. The copy has the row `copy into own tree`.
- S6b chunk B D5:  no row tests the fixed text of the kind (`copy
  cannot copy this kind`) or of no HOME (`there is no trash directory`).
- S6b chunk C D4:  the terminal goldens hold the macOS form. On Linux,
  trash-home uses the XDG trash under HOME/.local/share, and its listDir
  of HOME/.Trash differs from the golden. There are no Linux goldens.

| Id | Deviation |
|---|---|
| D1 | HEAD is 8534b3b, the USER commit of S6b chunk C with a review fix (tree 394220c4, not the staged tree 54cb58b7). Makefile:  the target build/terminal-env, which `make check` runs before build/terminal, and test/terminal-env.c in check-clang. test/terminal.c:  `fixture_env` removes XDG_DATA_HOME and refuses an overlong HOME (S6b chunk C, `#### Chunk C staged review`). test/terminal-env.c:  4 checks, the new suite `terminal environment`. The USER ruled (2026-10-21) to use HEAD as the base. |
| D2 | The prompt puts M1 to M7 in S6a chunk C. M1 and M2 ran in S6a chunk A (gate.sh killers at the trace defs). M3 to M7 ran in S6a chunk C. |
| D3 | docs/PLAN.md has no S6 milestone line. The rows S6a and S6b give the S6 status. The row S6b now records the trash probe, the suite `terminal environment` and the S6 close. |

## S7:  the ollama operation (2026-10-21)

### Chunk A:  layer and check

Chunk A adds the layer of the operation 1 `ollama` (S7 Q1, Q2 and Q3
(a)). domain/domain.lang adds the constructor 15 `ollamaOp` to IOF after
`trashOp` (3 fields:  `ollamaPath : Text`, `ollamaBody : Json` and
`ollamaNext : Sum Text Json -> X`). Thus each S6 fold arm keeps its
place. It adds the def `ollama : Text -> Json -> IO (Sum Text Json)` in
the form of `trash` after `trash`, and the arm in each leg of `ioBind`
and in `ioLoop`. Each fold over IOF now takes 15 functions, then the
target. examples/io.lang adds the arm in `layers` and `result`. The
`layers` arm gives `ollama`, the path and the `jsonRender` text of the
body. Each arm gives the fixed response `inr []`. The trace def
`ollamaTrace` binds `ollama "/api/generate"` of a body with 2 fields
into a `write` of `showJson` of the response. driver.c does not change
(chunk B):  `io_names` gets each constructor by its name, and an ollama
layer gives LAYER_OTHER until chunk B.

Precondition:  HEAD ba407a4 (the USER S6 close commit), tree ea4bdb43,
`git status --short` empty. `make -B check` GREEN at the S6 close
counts, `make -B check-clang` rc 0. The USER ruling:  Q1 to Q18 (a).

| Suite | Count |
|---|---|
| examples | 33 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 88 |
| evals | 180 |
| json | 33 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 262 checked, 0 failed |
| terminal environment | 4 checked, 0 failed |
| terminal | 21 checked, 0 failed |

`cc -fsyntax-only` (check-clang) passes. The dash sweep is empty.
`git diff --check` is clean.

The name probe tested the 6 names (`ollama`, `ollamaOp`, `ollamaPath`,
`ollamaBody`, `ollamaNext`, `ollamaTrace`) against src/,
test/regressions.js, test/terminal.c and the other examples:  no hit.

Edit sites:

- domain/domain.lang:  the IOF line, its comment, the IO monad comment,
  `def ollama` after `trash`, `ioBind` (2 legs) and `ioLoop`.
- examples/io.lang:  the comment, `layers`, `result` and `ollamaTrace`
  (with its comment). test/eval/expect.txt:  1 row. test/json/io.json:
  the trace text (the 23 instances of the S6 text do not change;  the
  24th is `ollamaTrace`).
- test/check:  io-ollama-nat-path.lang (`expected a term of type Text,
  found a term of type Nat`) and io-ollama-bind.lang (`the binder type
  Sum Text Text differs from the expected type Sum Text Json`), each
  TYPE_MISMATCH.
- test/path-regressions.c:  the arm `(fun p j k => 0)` in each of the 6
  guest folds over `out`, the budget of `ioLoop of 1000 rounds` and its
  2 comments (`370 at S7`).
- docs/PLAN.md:  the `### USER ruling (S7)` block after the S6 block
  (Q16 (a):  section 8 does not change).

Budget (one runner script under $TMPDIR;  the copy of the repo reads
the budget from PR_LOOP_BUDGET):

| Row | S6b minimum | S7 A minimum | Budget |
|---|---|---|---|
| `ioLoop of 1000 rounds` | 362 | 370 (369 gives status 1) | 380 |

| Id | Deviation |
|---|---|
| D1 | U1 is not set. The USER message gives U1 as the form `<set / not set>`. The sandbox `bind` of 127.0.0.1 at port 0 gives EPERM again (the kickoff probe binary, 2026-10-21). Chunk A does not need U1. Chunk B needs it. |
| D2 | The kickoff names no path and no body for the trace. `ollamaTrace` uses `/api/generate` and `{"model":"m","prompt":"hi"}`. The trace text holds the body as a JSON text in a JSON string. |
| D3 | The kickoff M2 names the refusal `ollama-nat-path`. The files are io-ollama-nat-path.lang and io-ollama-bind.lang (the S6 `io-` prefix). |
| D4 | `layer 3 operations at one segment` (`FS_SEGMENT_BUDGET` 305) passes with the new arm. This chunk did not probe its new minimum. |

| Id | Mutant | Killer |
|---|---|---|
| M1 | `ioBind` leg `inl`:  the ollamaOp arm gives `k (inl "")` in place of `k r` | gate.sh `FAIL eval io ollamaTrace` (KILLED;  then `FAIL json examples/io.lang`) |
| M2 | `ollamaPath : Nat` and `def ollama : Nat -> ...` (the binders follow, thus the domain loads) | gate.sh `FAIL examples/io.lang: langc: TYPE_MISMATCH: layers: the binder type Text differs from the expected type Nat` (KILLED;  then `FAIL io-ollama-nat-path.lang: want exit 1 and TYPE_MISMATCH, got exit 0` and the io evals) |

M1 and M2 ran after `git add`, each with `make -B check`, and were
restored with `git checkout -- domain/domain.lang` (`git diff --quiet`
gives 0). `make -B check` after the restore is GREEN. M3 to M10 run in
S7 chunk C (driver mutants).

### Chunk B:  driver and path regressions

Part 1 adds the driver of `ollama` (S7 Q2 to Q11, Q15 and Q18 (a)).
The mock server, the path regressions, the Makefile edit and the
SIGPIPE edits of the 2 runners are part 2. U1 is set:  the sandbox
`bind` probe gives rc 0 (2026-10-21).

Precondition:  HEAD e84f97a (the USER S7 A commit), tree 0d2ad698,
`git status --short` empty. `make -B check` GREEN at the chunk A counts,
`make -B check-clang` rc 0.

Edit sites:

- src/runtime/driver.h:  the IoEnv fields `ollama_host` and
  `ollama_timeout_ms`, OllamaEndpoint and `ollama_endpoint`.
- src/runtime/driver.c:  the includes (netdb.h, netinet/in.h,
  sys/socket.h, sys/time.h, front/jsontext.h), IoNames `ollama`,
  io_names (`ollamaOp`, 3 fields), LAYER_OLLAMA, layer_of, the io_step
  case and the functions `ollama_endpoint`, `ollama_path`, `ollama_url`,
  `ollama_connect`, `ollama_request`, `ollama_read` (the 64 MiB limit),
  `ollama_chunks`, `ollama_decode`, `ollama_status_fail`, `ollama_lines`
  and `ollama_call`.
- src/runtime/rt_main.c:  OLLAMA_HOST into IoEnv (an empty value is
  NULL) and the 2 initializers. rt_main.c already ignores SIGPIPE.
- test/path-regressions.c:  `pr_ollama_host`, `pr_ollama_timeout_ms` and
  the IoEnv initializer.

Gate:  `make -B check` GREEN at the chunk A counts (path regressions
262, terminal 21);  `make -B check-clang` rc 0. The dash sweep is
empty. `git diff --check` is clean. No new row in part 1.

| Id | Deviation |
|---|---|
| D1 | Chunk B is in 2 parts:  the session got to its hand-off limit after the driver. Part 1 has no new row. |
| D2 | The error texts that the kickoff does not name:  `ollama: PATH: the path does not start with /`, `ollama: PATH: the path holds a space or a control byte`, `ollama: the path holds a NUL byte`, `ollama: URL: the headers do not end with CRLF CRLF`, `ollama: URL: the status line is not valid`, `ollama: URL: a header line is not valid`, `ollama: URL: the Content-Length is not valid`, `ollama: URL: a chunk size is not valid`, `ollama: URL: a chunk does not end with CRLF`, `ollama: URL: the body does not render to a JSON text`, `ollama: URL: the write timed out`. The OLLAMA_HOST texts:  `https is not supported`, `a path is not supported`, `the host has no ]`, `the host is empty`, `the host is longer than 255 bytes`, `the text after the host is not a port`, `the port is not 1 to 65535`. |
| D3 | An OLLAMA_HOST value `HOST/` (a slash with no path) is a path:  `a path is not supported`. |

#### Staged review corrections

The review added ten C path regressions and a loopback mock in
`test/mock-ollama.c` (one forked child per response, port 0). Six rows
failed against the original staged driver. The corrections require the
blank line after the zero chunk and any trailers, accept trailing space
and tab in Content-Length, and preserve the full JSON error string,
including NUL bytes. A raw error body still stops at 512 bytes.

The path runner now ignores SIGPIPE and its Makefile dependency includes
the mock source. These review additions cover the three findings; the
remaining chunk B part 2 work above is still pending.

Validation in one isolated copy: `make check` and `make check-clang` rc 0;
path regressions 272, terminal environment 4, terminal 21, all with zero
failures. No existing assertion or check was removed or relaxed.

#### Part 2:  the mock server and the rows

Part 2 adds the scripted mock to test/mock-ollama.c (`mock_listen`,
`mock_serve`, `mock_answer` and the helpers `mock_put`, `mock_sized`,
`mock_chunk`), next to the review mock of the USER commit 2fcb862
(`MockOllama`). One forked child serves the 16 scripts. It stops at
SIGTERM or at an accept timeout of 30 s. path-regressions.c adds
`ollama_rows` (28 rows) after `ollama_response_rows`. terminal.c ignores
SIGPIPE at the start of main (Q17). The check-clang rule of the Makefile
has test/mock-ollama.c as a prerequisite.

| Runner | Part 1 | Part 2 |
|---|---|---|
| path regressions | 272 | 300 |
| terminal environment | 4 | 4 |
| terminal | 21 | 21 |

The rows:

- Endpoint 9 (`ollama_endpoint`, no connect, `FAIL ollama endpoint: LABEL`):  the default, HOST, HOST:PORT, `http://`, `[::1]:PORT`, `[::1]`, empty, `https://` refused, a path refused.
- Bad path 2:  `ollama path no slash` (`api/generate`) and `ollama path space` (`/a b`).
- Connect refused 1:  `ollama connect refused` gives `inl ollama: http://127.0.0.1:1/api/chat: Connection refused`.
- Mock 16:  `ollama one`, `ollama stream`, `ollama length`, `ollama close`, `ollama echo`, `ollama 404`, `ollama 500`, `ollama midstream`, `ollama bad`, `ollama cut`, `ollama short`, `ollama lf`, `ollama slow` (timeout 300 ms), `ollama numbers`, `ollama empty`, `ollama many` (1000 objects).

Gate:  `make -B check` GREEN (path regressions 300, terminal environment
4, terminal 21, 0 failed). `make -B check-clang` rc 0. The dash sweep and
`git diff --check` are clean. Smoke:  2 probe edits (each ollama row
expects `probe`;  each endpoint row inverts its result) give 28 FAIL lines
with the row labels. The restore gives 300 checked, 0 failed. Part 2 runs
no mutants (M3 to M10 run in chunk C).

| Id | Deviation or record |
|---|---|
| D4 | The USER commit 2fcb862 holds the B1 tree and a review:  the mock `MockOllama` (one child for each response), 10 rows (262 to 272), `signal (SIGPIPE, SIG_IGN)` in path-regressions.c and 3 driver.c corrections. USER ruling (2026-10-21):  keep the two mocks in test/mock-ollama.c. Thus path regressions is 300, not 290. |
| D5 | Q17 (a) names `sigaction`. rt_main.c (part 1) and path-regressions.c (the review) use `signal`. terminal.c also uses `signal` (one form). |
| D6 | The jsonParse text of the `/mock/bad` line `{"n":}`:  `line 2: byte 5: expected a value` (byte 5 is the `}`). |
| D7 | The bad path rows and the connect refused row use the host 127.0.0.1:1, thus no row can connect to the default port 11434. |

Part 2 review: `/mock/echo` now checks the HTTP/1.1 request line and
Content-Length against the received body, as well as Host, Content-Type
and Connection. Before the fix, a driver mutation to HTTP/1.0 passed all
300 path regressions. The fixed mock rejects that mutation in
`ollama echo` (300 checked, 1 failed). A C socket-pair probe rejects zero, missing,
short, long and malformed Content-Length values, and accepts the correct
length. The production driver was restored before the final gate.

### Chunk C:  examples, terminal rows, mutants and docs

Chunk C is in 2 parts on the USER commit 4728d16. Part 1 adds the
example, the terminal rows and the mock script for chat. Part 2 runs the
mutants M1 to M10 and writes the docs and the USER live probe
(agent-lang-work/S7-ollama-probe.sh, outside the repo).

- examples/ollama.lang:  the folds itemsOf, fieldOf and textOf (the fs.lang form), boolOf, joined, content and lastDone over sample responses:  samples (a stream of 3 generate objects), chat (one object) and refused (`inl`). 4 evals:  streamText `"Hello"`, chatText `"hi there"`, streamDone `some 1`, refusedDone `none`. The golden test/json/ollama.json has 9 instances.
- test/mock-ollama.c:  the script MOCK_CHAT at `/mock/chat` (one chat object with Content-Length). The switch stays exhaustive.
- test/terminal.c:  `#define MOCK_SCRIPT_ONLY`, then `#include "mock-ollama.c"`, `mock_port` and `fixture_env`. The trash-home rows and the `ollama-*` rows get a copy of environ without XDG_DATA_HOME and OLLAMA_HOST, then HOME=... or OLLAMA_HOST=127.0.0.1:PORT (ollama-refused gets the port 1). main forks the mock after the fixture list (the listen comes before the fork) and does `kill` and `waitpid` before the last return. The early returns come before the fork.
- test/term:  ollama-stream, ollama-chat, ollama-refused and ollama-404 (each `.lang`, `.code` 0 and `.out`).
- test/terminal-env.c:  2 checks (`an ollama row gets OLLAMA_HOST=127.0.0.1:PORT`, `the parent OLLAMA_HOST is dropped`).
- Makefile:  build/terminal and build/terminal-env have test/mock-ollama.c as a prerequisite.

| Runner | B | C |
|---|---|---|
| examples | 33 | 34 |
| evals | 180 | 184 |
| json | 33 | 34 |
| path regressions | 300 | 300 |
| terminal environment | 4 | 6 |
| terminal | 21 | 25 |

Gate:  `make -B check` GREEN (examples 34, parse refusals 14, check
refusals 88, evals 184, json 34, json refusals 4, regressions 6, printer
regressions 2, path regressions 300, terminal environment 6, terminal
25, 0 failed). `make -B check-clang` rc 0. The dash sweep and
`git diff --check` are clean.

The mutants ran with one runner script. Each mutant is an `sd -F` edit,
then `make -B check`, then `git checkout -- domain/domain.lang
src/runtime/driver.c` (`git diff --quiet` gives 0). The named killer is
the first FAIL that make reaches. The review rows of
`ollama_response_rows` run before `ollama_rows` (D5).

| Id | Mutant | First killer |
|---|---|---|
| M1 | `ioBind` leg `inl`:  the ollamaOp arm gives `k (inl "")` in place of `k r` | gate.sh `FAIL eval io ollamaTrace` (KILLED, as named;  then `FAIL json examples/io.lang`) |
| M2 | `ollamaPath : Nat`, `def ollama : Nat -> ...` and the 4 binders (the domain loads) | gate.sh `FAIL examples/io.lang: langc: TYPE_MISMATCH: layers: the binder type Text differs from the expected type Nat` (KILLED, as named;  25 FAIL lines, `io-ollama-nat-path.lang` among them) |
| M3 | `layer_of` gives LAYER_LIST_DIR for ollamaOp | path regression `FAIL ollama response: ollama Content-Length: status 1, 0 bytes, expected 4` (KILLED, D5;  29 FAIL lines, the named `ollama one` among them) |
| M4 | `ollama_call` gives `ollama_endpoint(NULL, &ep)` (the default 127.0.0.1:11434) | path regression `FAIL ollama response: ollama Content-Length: status 0, 64 bytes, expected 4` (KILLED, D5 and D6;  27 FAIL lines;  the named `ollama connect refused` gives `inl ollama: http://127.0.0.1:11434/api/chat: 404: model 'm' not found`) |
| M5 | the chunked decode drops the last data chunk (`put = prev` at the 0 chunk) | path regression `FAIL ollama response: ollama complete final chunk: status 0, 2 bytes, expected 4` (KILLED, D5;  then `ollama complete trailer` and the named `ollama stream`:  `line 2: byte 16: expected a string key`) |
| M6 | the NDJSON split keeps the last line only (`items[(count = 1u) - 1u]`) | path regression `FAIL IO driver: ollama stream` (KILLED, as named;  then `ollama length`, `ollama close`, `ollama midstream`, `ollama many`) |
| M7 | the status test is `status > 999u` in place of `status > 299u` (a 4xx or 5xx status gives `inr`) | path regression `FAIL ollama response: ollama JSON error NUL: status 0, 22 bytes, expected 49` (KILLED, D5;  6 FAIL lines, the named `ollama 404` gives `[{"error":"model 'x' not found"}]`) |
| M8 | the request `Content-Length` is one byte short (`body->nat - 1u`, 2 sites) | path regression `FAIL IO driver: ollama one: ... Connection reset by peer` (KILLED, D7;  9 FAIL lines, the named `ollama echo` among them) |
| M9 | the header end is `\n\n` only (no CRLF CRLF) | path regression `FAIL ollama response: ollama Content-Length: status 0, 78 bytes, expected 4` (KILLED, D5;  21 FAIL lines, the named `ollama one` among them) |
| M10 | a data chunk cut at the close gives `done = 1` in place of `return OLLAMA_CUT` | path regression `FAIL IO driver: ollama cut: status 0, 9 bytes "[{"n":1}]"` (KILLED, as named;  the only FAIL line) |

10 of 10 mutants are killed. `make -B check` after the last restore is
GREEN.

| Id | Deviation or record |
|---|---|
| D1 | HEAD 4728d16 holds a USER mock_echo fix (the request line and Content-Length) in test/mock-ollama.c, in addition to the staged B tree 11ddc9d9. USER ruling (2026-10-21):  proceed on it. |
| D2 | check-clang gave `-Wunused-function` for mock_ollama_start and mock_ollama_finish in terminal.c. The review mock is now in `#ifndef MOCK_SCRIPT_ONLY`, and terminal.c defines MOCK_SCRIPT_ONLY. |
| D3 | The 404 `inl` text holds the mock port. The ollama-404 guest writes `textSlice e 0 25`, then `PORT`, then `textSlice e 30 4096` (a port of 5 digits:  the macOS and Linux ephemeral ranges start at 49152 and 32768). |
| D4 | The Bool printer form is `1` or `0` (streamDone gives `some 1`). |
| D5 | The 10 review rows run before `ollama_rows`. Thus a review row is the first killer of M3, M4, M5, M7 and M9. The named killer also fails for each. |
| D6 | A live Ollama listened at 127.0.0.1:11434 (`lsof`). The session permission gate refused the connect probe. USER ruling (2026-10-22):  run M4 against the live Ollama. The M4 rows sent their requests to it:  `/api/chat` gave `404: model 'm' not found`, and the `/mock/*` paths gave `404: 404 page not found`. |
| D7 | M8:  the first killer is `ollama one`, not the named `ollama echo`. The mock reads one byte less than the driver sends, then closes with that byte unread, thus the driver gets `Connection reset by peer`. `ollama echo` also fails. |

S7 CLOSED 2026-10-22:  the USER live Ollama probe
(agent-lang-work/S7-ollama-probe.sh, outside the sandbox, at the default
endpoint 127.0.0.1:11434, OLLAMA_HOST not set) is a PASS. The model is
llama3.2 (`ollama list` showed no model, thus the USER did
`ollama pull llama3.2` first). The probe `generate` (`/api/generate`,
`"stream": false`) gave `inr`:  an array of 1 object with the response
`Hello! How can I assist you today?`, the last object `"done":true`,
rc 0. The probe `stream` (`/api/generate`, a stream) gave `inr`:  an
array of 10 objects (9 with `"done":false`), the last object
`"done":true`, rc 0. The probe `chat` (`/api/chat`, `"stream": false`)
gave `inr`:  an array of 1 object with the message
`{"role":"assistant","content":"Hello! How can I assist you today?"}`,
the last object `"done":true`, rc 0. The first call has a load_duration
of 59 s (the model load). 10 of 10 mutants are killed (M1 to M10, chunk
C). The close changes the docs only:  docs/PLAN.md (the row S7) and
docs/STATUS.md (this line).

## S8:  the examples, mutants and docs (2026-10-22)

### Chunk A:  the organizer and the example rows

Hand build on 127c4dc (the USER commit of the S7 close), from the S8
kickoff (agent-lang-work/S8-kickoff.md, outside the repo).

RULINGS: Q1=a Q2=a Q3=a Q4=a Q5=a Q6=a Q7=a Q8=a Q9=a Q10=a Q11=a Q12=a Q13=a Q14=a Q15=a

- docs/PLAN.md section 1:  the `### USER ruling (S8)` block.
- examples/organize.lang, one file with no import (Q1 (a)):  the folds
  itemsOf, fieldOf and textOf of examples/ollama.lang, firstText,
  lastText, lastDot (Q8 (a):  the last "." at index 1 or later), the
  table lowerTable (26 pairs A to Z) with lowerByte and lower, extOf,
  folderOf, join, planLine, report, 7 sample defs, result, moveOne,
  fileItem, item (kind `file` only, a leading "." stays, Q9 (a)), items,
  tree, organize and main.  `organize DIR` writes the plan;  `organize
  DIR --apply` (the last argument, Q10 (a)) moves each file, writes its
  line with `: ok` or `: TEXT`, then one line with the find response of
  DIR for the glob `*` (Q11 (a)).
- test/eval/expect.txt:  7 evals (gzFolder `gz`, dotFolder, bareFolder
  and trailFolder `other`, upperFolder and capsFolder `txt`, samplePlan
  `b.TXT -> txt/b.TXT`).  test/json/organize.json:  11 instances.
- test/terminal.c:  the table example_rows (Q12 (a)) and fixture_source
  (examples/EXAMPLE.lang for an example row, else test/term/NAME.lang);
  fixtures adds the example rows.  The fs rows organize-plan,
  organize-apply and organize-collide, each with the tree a.txt, b.TXT,
  c.md, .hidden, noext, x.tar.gz, the dir sub and the link l to a.txt
  (organize-collide also has txt/a.txt).  test/term:  `.args`, `.code`
  and `.out` for each row, no `.lang`.
- test/terminal-env.c:  one check that an example row builds
  examples/NAME.lang.
- No change:  domain/domain.lang, src/front/check.c,
  src/runtime/driver.c, the fuel row budget (380).

Gate:  `make -B check` GREEN:  examples 35, parse refusals 14, check
refusals 88, evals 191, json 35, json refusals 4, `gate: 0 failures`,
regressions 6, printer regressions 2, path regressions 300, terminal
environment 7, terminal 28.  `make -B check-clang` rc 0.  The dash sweep
and `git diff --check` are clean.  No mutant run (chunk C runs M1 to
M10).

- D1:  `langc eval` gives arguments only to an entry with Nat or Fin
  parameters (EVAL_ARGS), thus each eval is a closed sample def (for
  example `gzFolder := folderOf "a.tar.gz"`).
- D2:  noBool of examples/ollama.lang does not move:  only boolOf uses
  it.
- D3:  the find response for `*` holds the dirs and the link l too (the
  paths sorted), thus the tree line of organize-apply has 12 paths.
- D4:  the line text comes from planLine, not from the move
  destination, thus M6 changes the inl text and the tree line only.
- D5:  for chunk C, the text `"."` occurs 2 times (lastDot and
  fileItem):  the M5 edit needs the unique text `n 0 1) "."`.  The M7
  edit replaces `(applyArgs a)` with `false` after the review fix below.

Review (2026-10-22): fixed mode selection that could move files without
the final apply flag after a directory argument. Before the fix,
`organize DIR --apply ''` ignored the empty final argument, and
`organize --apply` applied to a directory named `--apply`. Both now
write the plan. `lastText` preserves an empty final argument, and
`applyArgs` requires at least two arguments and the final `--apply`.

Five pure mode samples cover no arguments, a lone `--apply`, an empty
final argument, a final apply flag and a flag followed by another
argument. The terminal runner preserves empty argument lines and accepts
`""` for an empty argument, with an environment check and an
organize-empty-arg row built from the example.
That row failed before the example fix and passes after it. The JSON
golden now has 16 instances.

Review validation in an isolated copy: `make check` GREEN, including
the clang check, examples 35, parse refusals 14, check refusals 88,
evals 196, json 35, json refusals 4, regressions 6, printer regressions 2,
path regressions 300, terminal environment 8 and terminal 29. No checks
were weakened. No remaining review findings.

### Chunk B:  the chat example and the chat rows

Hand build on 87aa5d9 (the USER commit of S8 chunk A with the review
fix), from the S8 kickoff (agent-lang-work/S8-kickoff.md, outside the
repo).  RULINGS Q1 to Q15 = a.

- examples/chat.lang, one file with no import (Q1 (a)):  noJson,
  itemsOf, fieldOf, textOf and firstText of examples/organize.lang,
  entry, snocList (the Log fold into a function on JsonList), messages,
  request (`"stream": false`, Q2 (a)), reply (the message.content of the
  first object), transcript, 4 sample defs, answer, ask, turn and main.
  `chat MODEL` (Q3 (a):  with no argument, llama3.2) sends one
  `/api/chat` call for each input line and writes the reply.  The Log
  holds one entry for each message (Q4 (a)).  At a failed call, chat
  writes the error text and the user line drops (Q5 (a)).  At the end
  of the input, chat writes the transcript as one JSON array line (Q6
  (a)).
- test/eval/expect.txt:  4 evals (demoTranscript, demoRequest,
  sampleReply `hi there`, threeOrder:  the order of a 3 entry Log).
  test/json/chat.json:  the golden of `langc json examples/chat.lang`.
- test/mock-ollama.c:  the script MOCK_API_CHAT at `/api/chat` (Q7 (a)):
  one chat object with the content `reply N`, N the number of `"role":`
  in the request body (mock_api_chat).  The switch of mock_answer stays
  exhaustive.  test/path-regressions.c:  the row `ollama api chat` (2
  entries with a role key give `reply 2`).
- test/terminal.c:  the example rows ollama-chat-down and
  ollama-chat-loop (examples/chat.lang).  fixture_env gives port 1 to
  ollama-refused and ollama-chat-down.  test/term:  `.args` (`m`),
  `.code` (0), `.in` and `.out` for each row, no `.lang`.
  ollama-chat-loop:  3 input lines give `reply 1`, `reply 3`, `reply 5`
  and a transcript of 6 entries.  ollama-chat-down:  2 lines give 2
  `Connection refused` lines, then `[]`.
- test/terminal-env.c:  one check that ollama-chat-down gets
  OLLAMA_HOST=127.0.0.1:1.
- No change:  domain/domain.lang, src/front/check.c,
  src/runtime/driver.c, the fuel row budget (380).

Gate:  `make -B check` GREEN:  examples 36, parse refusals 14, check
refusals 88, evals 200, json 36, json refusals 4, `gate: 0 failures`,
regressions 6, printer regressions 2, path regressions 301, terminal
environment 9, terminal 31.  `make -B check-clang` rc 0.  The dash sweep
and `git diff --check` are clean.  No mutant run (chunk C runs M1 to
M10).

The Q13 (a) measure (1000 input lines against the scripted mock, built
in $TMPDIR from test/mock-ollama.c, no fix):  rc 0, 3.112 s (a second
run:  2.86 s real).  The output has 1001 lines:  815 replies (`reply 1`
to `reply 1629`), 185 lines `Connection reset by peer` (rounds 816 to
1000) and the transcript line (65354 bytes, 1630 entries).

- D1:  the USER commit 87aa5d9 is not the staged tree 0627d623 (the
  review fix of chunk A:  applyArgs, fixture_args, the row
  organize-empty-arg).  Thus the base counts are evals 196, terminal
  environment 8 and terminal 29, and the chunk B counts are evals 200,
  terminal environment 9 and terminal 31 (the kickoff:  about 195, 8
  and 30).
- D2:  mock_answer reads at most 65535 bytes of a request.  At round 816
  the request body is larger:  the mock answers before the end of the
  body and closes, and the call gives `Connection reset by peer`.  The
  failed lines drop (Q5 (a)), thus the Log stays at 815 exchanges.  This
  is a limit of the test mock, not of the driver.
- D3:  no peak RSS for Q13:  in the sandbox, `ps` gives no row and
  `/usr/bin/time -l` gives no RSS line (and exits 1).
- D4:  ollama_case sends no role key (the mock gives `reply 0`), thus
  the `/api/chat` regression calls fs_case with its own body.
- D5:  for chunk C, the M8 to M10 texts are unique in
  examples/chat.lang:  `rest (jlCons e t)` (snocList), `inr (logAppend
  lu` (answer, leg inr) and `inr l)` (answer, leg inl).

### Chunk C:  the mutants and the docs

Hand build on 2b2c0a9 (the USER commit of S8 chunk B, tree 5581e2c5),
from the S8 kickoff (agent-lang-work/S8-kickoff.md, outside the repo).
RULINGS Q1 to Q15 = a.  The base `make -B check` is GREEN at the chunk B
counts.

Mutants (agent-lang-work/S8-C-mutants.sh, outside the repo, one zsh
runner;  the output is agent-lang-work/S8-C-mutants-run1.txt).  For each
mutant:  an `sd -F` edit of a text that occurs 1 time, a `git diff`
check, `make -B check`, then `git checkout` of the file.  Each rc is the
exit of make (2).  After the run, `git status --short` is empty and
`make -B check` is GREEN at the chunk B counts.

| Id | Site and edit | Killer (the first FAIL line) | Other FAIL lines | rc | Result |
|---|---|---|---|---|---|
| M1 | organize.lang lastDot:  `pair 1 noNat` to `pair 0 noNat` | gate.sh `FAIL eval organize dotFolder` (`"bashrc"`) | json organize | 2 | KILLED |
| M2 | organize.lang lastDot:  `(some (first acc))` to `(option (some (first acc)) (fun (k : Nat) => some k) (second acc))` | gate.sh `FAIL eval organize gzFolder` (`"tar.gz"`) | json organize | 2 | KILLED |
| M3 | organize.lang lowerTable:  `(pair "T" "t")` to `(pair "U" "u")` (D1) | gate.sh `FAIL eval organize upperFolder` (`"TxT"`) | capsFolder, samplePlan, json organize | 2 | KILLED |
| M4 | organize.lang item:  `"file"` to `"link"` | terminal organize-apply (D2) | organize-collide, organize-empty-arg, organize-plan | 2 | KILLED |
| M5 | organize.lang fileItem:  `n 0 1) "."` to `n 0 1) "#"` | terminal organize-apply (D2) | organize-collide, organize-plan | 2 | KILLED |
| M6 | organize.lang moveOne:  `join (join d f) n` to `join d f` | terminal organize-apply | organize-collide | 2 | KILLED |
| M7 | organize.lang main:  `(applyArgs a)` to `false` | terminal organize-apply | organize-collide | 2 | KILLED |
| M8 | chat.lang snocList:  `rest (jlCons e t)` to `jlCons e (rest t)` | gate.sh `FAIL eval chat demoTranscript` | demoRequest, threeOrder, json chat | 2 | KILLED |
| M9 | chat.lang answer, leg inr:  `inr (logAppend lu` to `inr (logAppend l` | terminal ollama-chat-loop | none | 2 | KILLED |
| M10 | chat.lang answer, leg inl:  `inr l)` to `inr lu)` | terminal ollama-chat-down | none | 2 | KILLED |

10 of 10 mutants KILLED.  Each mutant dies at the part of its named
killer (gate.sh or terminal).  No mutant stops at an earlier part.

- D1:  M3:  a delete of `(cons (pair "T" "t") ` leaves one `)` too many
  at the end of lowerTable.  The runner replaces the pair with a second
  `U` pair:  the table has no `T` pair, and the parentheses stay
  balanced.
- D2:  terminal sorts the rows by name, thus organize-apply is the first
  FAIL line of M4 and M5.  The named row organize-plan also fails for
  both.
- Docs:  README (`## Examples`:  the 2 examples, the build and run
  commands, the live chat and OLLAMA_HOST;  `## Status`), docs/PLAN.md
  (the row S8 and the plan end in section 8), this record and
  `## Plan close`.
- The USER live chat probe (Q14 (a)):  agent-lang-work/S8-chat-probe.sh,
  outside the repo.  It runs `ollama list`, builds langc and
  examples/chat.lang, and gives 2 input lines (the model is the first
  argument, else llama3.2).  A pass:  2 replies, a transcript of 4
  entries, rc 0.  Not run in this chunk (it uses the live Ollama at
  127.0.0.1:11434).
- No change:  src/, domain/, test/, examples/.

Gate:  `make -B check` GREEN:  examples 36, parse refusals 14, check
refusals 88, evals 200, json 36, json refusals 4, `gate: 0 failures`,
regressions 6, printer regressions 2, path regressions 301, terminal
environment 9, terminal 31.  `make -B check-clang` rc 0.  The dash sweep
and `git diff --check` are clean.

## Plan close (2026-10-22)

The plan (docs/PLAN.md) is CLOSED (S8 Q15 (a)):  S8 is the last row.
The counts at the end of each slice (from the slice records above;
`none`:  the suite is not there yet):

| Slice | examples | check refusals | evals | json | path regressions | terminal environment | terminal | Mutants |
|---|---|---|---|---|---|---|---|---|
| S1 | 20 | 60 | 48 | 20 | 67 | none | none | 9:  8 killed, M7 lived (S2 case 110 kills it) |
| S2 | 23 | 67 | 61 | 23 | 111 | none | none | 13:  12 killed in the run, N4 killed by case 111 |
| S3 | 28 | 72 | 127 | 28 | 147 | none | none | 15:  run 2 killed 15 |
| S4 | 31 | 78 | 151 | 31 | 173 | none | none | 13 killed |
| S5 | 32 | 81 | 163 | 32 | 206 | none | 12 | 13 killed |
| S6 (S6a, S6b) | 33 | 86 | 179 | 33 | 262 | 4 | 21 | 13 killed |
| S7 | 34 | 88 | 184 | 34 | 300 | 6 | 25 | 10 killed |
| S8 | 36 | 88 | 200 | 36 | 301 | 9 | 31 | 10 killed |

The mutant totals:  96 mutants in S1 to S8, 96 killed at the plan end
(the S1 survivor M7 and the S2 survivor N4 are killed by later tests).

Open items:

- O22 stays (b):  one arena for the whole run (PLAN section 9, S5 Q6
  (a)).  A long run can stop at the arena limit (OOM, exit 1).  The
  chat request grows as the square of the rounds;  1000 rounds against
  the mock give rc 0 (S8 chunk B, Q13).
- The test mock reads at most 65535 bytes of a request (S8 chunk B D2):
  from round 816 of the Q13 measure, a call gives `Connection reset by
  peer`.  This is a limit of the test mock, not of the driver.
- No peak RSS measure in the sandbox (S8 chunk B D3):  `ps` gives no row
  and `/usr/bin/time -l` gives no RSS line.
- The S6 items with no test (`## S6 close`, the open items:  S6b chunk B
  D1, D3, D4 and D5, and S6b chunk C D4, no Linux goldens).
- The USER live chat probe (S8 Q14 (a)):  DONE 2026-10-22, a PASS (the
  close line below).

S8 CLOSED 2026-10-22:  the USER live chat probe
(agent-lang-work/S8-chat-probe.sh, outside the sandbox, at the default
endpoint 127.0.0.1:11434, OLLAMA_HOST not set) is a PASS.  The model is
llama3.2 (`ollama list` showed `llama3.2:latest`, a80c4f17acd5, 2.0 GB).
The probe built langc and examples/chat.lang, then gave the chat 2 input
lines.  The input `Say hello in one short line.` gave the reply
`Hello!`.  The input `Now say goodbye in one short line.` gave the reply
`Goodbye.`.  The last output line is the transcript:  a JSON array of 4
entries (user, assistant, user, assistant).  The user contents are the 2
input lines, and the assistant contents are the 2 replies.  The stderr
is empty, and the chat rc is 0.  The probe line:
`PASS rc 0 (2 replies, a transcript of 4 entries, model llama3.2)`.
10 of 10 S8 mutants are killed (M1 to M10, chunk C).  The close changes
the docs only:  docs/PLAN.md (the row S8 and the plan end) and
docs/STATUS.md (this line and the open item).

## S9:  fsq, the filesystem assistant (2026-10-25)

### Chunk A1:  layer and check

Chunk A1 adds the layer of the 11 S9 operations (PLAN 10.4, O-S9-1 to
O-S9-7 (a)). domain/domain.lang adds the constructors 16 to 26 to IOF
after `ollamaOp`:  `statOp`, `realPathOp`, `nowOp`, `readFileMaxOp`,
`findMaxOp`, `searchMaxOp`, `treeSizeOp`, `moveExclOp`, `appendLogOp`,
`confirmOp` and `getEnvOp` (28 fields, each `<op><Role>`). Thus each S7
fold arm keeps its place. It adds the 11 defs in the form of `trash`
after `ollama`, and the 11 arms in each leg of `ioBind` and in `ioLoop`.
Each fold over IOF now takes 26 functions, then the target.
examples/io.lang adds the 11 arms in `layers` and `result`, the helpers
`showBool`, `showOption` and `showInt64`, and 11 trace defs (`statTrace`
to `getEnvTrace`). A `layers` arm gives the name, the Text fields, the
JSON text of a Json field and the decimal of an Int64 field. driver.c
does not change (A2):  `io_names` gets each constructor by its name, as
in S7 chunk A.

Precondition:  HEAD 06854bf (the USER S8 close commit),
`git status --short` = ` M docs/PLAN.md` (the S9 kickoff, 2026-10-23,
and the rulings, 2026-10-24). The USER ruling:  O-S9-1 to O-S9-7 (a)
(PLAN section 1, `### USER ruling (S9)`).

| Suite | Count |
|---|---|
| examples | 36 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 99 |
| evals | 211 |
| json | 36 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 301 checked, 0 failed |
| terminal environment | 9 checked, 0 failed |
| terminal | 31 checked, 0 failed |

`make -B check-clang` gives rc 0. The dash sweep is empty.
`git diff --check` is clean.

The name probe tested the 11 def names, the constructors and the 3
helpers against examples/, test/ and domain/ (`*.lang`, `*.js`):  no
hit before the edit.

Edit sites:

- domain/domain.lang:  the IOF line, its comment, the IO monad comment,
  the 11 defs (with a comment) after `ollama`, `ioBind` (2 legs) and
  `ioLoop`.
- examples/io.lang:  the trace comment, `layers`, `result`, the 3
  helpers and the 11 trace defs. test/eval/expect.txt:  11 rows after
  `io ollamaTrace`. test/json/io.json:  the new text of examples/io.lang.
- test/check:  11 TYPE_MISMATCH files (io-stat-nat-path,
  io-realpath-nat-path, io-now-text, io-readfilemax-text-bytes,
  io-findmax-text-options, io-searchmax-nat-options,
  io-treesize-nat-path, io-moveexcl-nat-path, io-appendlog-bind,
  io-confirm-text and io-getenv-nat-name) and 11 rows in expect.txt.
- test/path-regressions.c:  the 11 arms after `(fun p j k => 0)` in
  each of the 6 guest folds over `out`, the 2 budgets and their
  comments.
- docs/PLAN.md:  the S9 kickoff (section 1, 6.2, the S9 row and section
  10) and the rulings of 2026-10-24.

Budget (one runner script under $TMPDIR;  a copy of the repo reads each
budget from an environment variable, and one bisection gives both):

| Row | S7 budget | S9 A1 minimum | Budget |
|---|---|---|---|
| `ioLoop of 1000 rounds` | 380 | 458 (457 gives status 1) | 468 |
| `layer 3 operations at one segment` | 305 | 367 (366 gives status 1) | 377 |

| Id | Deviation |
|---|---|
| D1 | No builder agent. On 2026-10-24 the wf-builder (Fable, req_011CgMU7UpK79vHt1mCSNtJF) and the opus fallback (req_011CgMUBkkcUHu7jfP6b94wM) died on `[reasoning_extraction]` before an edit. On 2026-10-25 a one-command probe of each died the same way (Fable req_011CgNgYwJbtR1JkB2Vqbcuw, opus req_011CgNgaTHCF1sLwFLvorLqr). The main loop built A1 by hand. |
| D2 | The 11 evals are in examples/io.lang only. The kickoff names io.lang and fs.lang, but `trace` and `showJson` are in io.lang. |
| D3 | The kickoff names no fixed responses. The `layers` and `result` arms give `{}` (stat, findMax, searchMax, treeSize), `"/d"` (realPath), `"text"` (readFileMax), unit (moveExcl, appendLog), 1700000000 (now), false (confirm) and none (getEnv). |
| D4 | With the 11 new arms, both budget rows fail (status 1) at the S7 budgets. Each new budget is the new minimum + 10. The kickoff note gives 370 for `ioLoop of 1000 rounds`;  370 is the S7 minimum, and 380 is the S7 budget. |
| D5 | The kickoff names no refusal texts. The 11 rows refuse a Nat path or name (6), a Text or Nat where Json or Int64 is necessary (3), and a wrong result type (now and confirm at IO Text) or a wrong bind type (appendLog). |

| Id | Mutant | Killer |
|---|---|---|
| L1 | `ioBind` leg `inl`:  the statOp arm gives `k (inl "")` in place of `k r` | gate.sh `FAIL eval io statTrace` (KILLED;  then `FAIL json examples/io.lang`) |
| L2 | `statPath : Nat` and `def stat : Nat -> ...` (the binders of `stat`, `ioBind` and `ioLoop` follow, thus the domain loads) | gate.sh `FAIL examples/io.lang: langc: TYPE_MISMATCH: layers: the binder type Text differs from the expected type Nat` (KILLED;  then `FAIL io-stat-nat-path.lang: want exit 1 and TYPE_MISMATCH, got exit 0` and the io evals) |

L1 and L2 ran after `git add`, each with `make -B check`, and were
restored from the original text (`git diff --quiet` gives 0).
`make -B check` after the restore is GREEN. M1 to M11 run in A2.

### Chunk A2:  driver part 1

Chunk A2 adds the driver part of 8 of the 11 S9 operations (PLAN 10.4
and 10.5):  `stat` (14), `realPath` (15), `now` (16), `readFileMax`
(17), `moveExcl` (21), `appendLog` (22), `confirm` (23) and `getEnv`
(24). Each operation is a Layer value with its `io_step` case. A
failure is `inl` of `OP: PATH: TEXT` (S6 Q12). rt_main.c reads
AGENT_LANG_OLLAMA_TIMEOUT_MS into `IoEnv.ollama_timeout_ms` (O-S9-4
(a)):  not set or empty gives 300000, `0` gives no timeout, and a value
that is not a decimal from 0 to 86400000 stops the program before
`front_load` (exit 1, `IO_ENV: NAME: TEXT`). This changes S7 Q9.
`findMax`, `searchMax` and `treeSize` come in A3.

Precondition:  HEAD 96e5473 (D2), tree 707caeee, `git status --short`
empty, the A1 gate GREEN.

| Suite | Count |
|---|---|
| examples | 36 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 99 |
| evals | 211 |
| json | 36 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 325 checked, 0 failed |
| terminal environment | 11 checked, 0 failed |
| terminal | 42 checked, 0 failed |

`make -B check-clang` gives rc 0. The dash sweep is empty.
`git diff --cached --check` is clean.

Edit sites:

- src/runtime/driver.c:  `_DARWIN_C_SOURCE` (macOS) or `_GNU_SOURCE`
  (other) after `_POSIX_C_SOURCE`. 8 IoNames fields and 8 `find_ctor`
  calls, 8 Layer values and `layer_of` arms, the keys `size` and
  `mtime`, and 8 `io_step` cases. One block before
  `/* The trash name of the base name BASE`:  `json_int`, `stat_path`,
  `fs_plain_rest`, `real_path`, `now_seconds`, `read_file_max`
  (READ_MAX_BYTES, 16 MiB), `rename_excl` (`#ifdef __APPLE__`
  `renamex_np` with `RENAME_EXCL`, else `renameat2` with
  `RENAME_NOREPLACE`), `move_excl` (the S6b `force_exdev` seam, no copy
  leg), `append_log`, `confirm_tty` (CONFIRM_LINE, 256 bytes) and
  `get_env`.
- src/runtime/driver.h:  `IoEnv` gets `int tty_fd;` (-1:  open
  `/dev/tty` with `O_RDWR | O_NOCTTY`) and `const char *log_path;` at
  the end, and its comment.
- src/runtime/rt_main.c:  `action_log()`
  (`HOME/.local/state/fsq/actions.log`), `ollama_timeout()`
  (OLLAMA_TIMEOUT_DEFAULT_MS 300000, OLLAMA_TIMEOUT_MAX_MS 86400000) and
  the `IoEnv` initializer `..., 0, -1, NULL}`.
- test/path-regressions.c:  `#include <sys/socket.h>` and `<time.h>`,
  `pr_tty_fd` and `pr_log_path` in the `IoEnv` initializer (a row sets
  them and sets them back), and one block `fs_s9_rows` before
  `big_fold_fuel`, called after `fs_write_rows()` in `main`. The
  helpers `fs_stat_case`, `fs_real_case`, `fs_now_case`,
  `fs_confirm_case` (a socket pair holds the answer, then
  `shutdown(SHUT_WR)`;  the prompt `ok? ` must come back) and
  `fs_env_case`. The 24 rows (3 for each operation, the trees under
  build/fs/pr/s9*):  `stat file`, `stat link M10`, `stat missing path`,
  `realPath missing tail`, `realPath link out of the root M9`,
  `realPath dot dot in the rest`, `now one`, `now two in order`,
  `now three in order`, `readFileMax 4 of 10 bytes M8`,
  `readFileMax count above 16 MiB`, `readFileMax link refused`,
  `moveExcl file`, `moveExcl destination there M6`,
  `moveExcl EXDEV no copy M7`, `appendLog two appends M4`,
  `appendLog link refused M5`, `appendLog no HOME`, `confirm yes`,
  `confirm yep M1`, `confirm y at the end of input`, `getEnv set`,
  `getEnv not set` and `getEnv NUL byte`.
- test/terminal.c:  `run()` spawns each child with
  `POSIX_SPAWN_SETSID` (thus `confirm` gives false and an interactive
  `make check` does not wait;  the mock child is not changed). The 11
  rows 32 to 42:  stat-file, real-path, now-clock, read-file-max,
  move-excl, append-log, confirm-no-tty (M2), confirm-pipe (`y` on
  standard input, false, M3), get-env, timeout-bad (exit 1, `IO_ENV`)
  and ollama-timeout (`/mock/slow` with the variable at 200, M11).
  `fs_rows` gets append-log, move-excl, read-file-max, real-path and
  stat-file, and `fs_items` gets their trees. `fixture_env`:
  append-log gets HOME under build/fs/term/append-log/home (one `%s`
  form with trash-home), timeout-bad gets
  AGENT_LANG_OLLAMA_TIMEOUT_MS=2s, ollama-timeout gets the mock
  OLLAMA_HOST and AGENT_LANG_OLLAMA_TIMEOUT_MS=200, and each copied
  environment drops the parent AGENT_LANG_OLLAMA_TIMEOUT_MS.
- test/terminal-env.c:  the helpers `env_one` and `mode_is`. Row 10 runs
  append-log and checks the log `one\n` (mode 0600) and the directories
  .local, .local/state and .local/state/fsq (mode 0700). Row 11 sets a
  parent AGENT_LANG_OLLAMA_TIMEOUT_MS=5 and checks the row environments:
  ollama-timeout has 200 and the mock host, timeout-bad has 2s,
  ollama-stream and append-log have no value.
- test/term/:  34 new files (NAME.lang, NAME.code and NAME.out for the
  11 rows, confirm-pipe.in (`y` and a newline) and timeout-bad.err
  (D11);  timeout-bad has no .out).

| Id | Deviation |
|---|---|
| D1 | No builder agent. The wf-builder (Fable) and the opus fallback died on `[reasoning_extraction]` 6 times, each before an edit:  2026-10-24 Fable req_011CgMU7UpK79vHt1mCSNtJF and opus req_011CgMUBkkcUHu7jfP6b94wM;  2026-10-25 Fable req_011CgNgYwJbtR1JkB2Vqbcuw and opus req_011CgNgaTHCF1sLwFLvorLqr;  2026-10-26 (A2) Fable req_011CgQxWcCDyXCRcWAFyR8QV and opus req_011CgQxYcKxwCmTfFdjXJQNf. The main loop built A2 by hand in 4 sessions. |
| D2 | STEP 0.1:  Claude made 96e5473 (`-s`, author Onyeka Obi) and pushed it at the USER request "comit and push" (2026-10-26). It is the A1 commit;  tree 707caeee. |
| D3 | An empty AGENT_LANG_OLLAMA_TIMEOUT_MS is no value (300000), as S7 Q15 for OLLAMA_HOST. |
| D4 | `appendLog` writes the text as given (one write, no newline added):  the guest gives the newline. Each missing directory above the file (each `/` prefix after the first byte) gets `mkdir` with mode 0700 after an `lstat` ENOENT. |
| D5 | `realPath` removes the trailing slashes of the leading part before realpath(3), thus `FILE/` resolves. A rest component that is empty (`a//b`, a trailing `/`), `.` or `..` gives `inl` `realPath: PATH: a component after the leading part is empty, . or ..`. |
| D6 | `confirm`:  a prompt write that fails gives false. An end of input after `y` with no newline gives true. 256 bytes with no newline give false. |
| D7 | M3 changes two sites. A mutant that only reads fd 0 fails at the prompt write (the read end of a pipe), and thus survives for a wrong reason. |
| D8 | The 24 path regressions make the expected texts that depend on the host at test time:  the mtime (`lstat`), the cwd (realpath(3) of the leading directory), strerror(EXDEV) (macOS `Cross-device link`, glibc `Invalid cross-device link`) and the clock (each number from `time(NULL)` before the run to `time(NULL)` after it, in order). |
| D9 | Terminal 42, not 41:  the stall row ollama-timeout is a terminal row, as PLAN 10.7 M11 and the A2 prompt say. The PLAN 10.6 terminal target (47) does not count the stall row;  thus the S9 terminal target is 48. Terminal environment row 10 checks the log HOME, and row 11 checks the variable in the row environments. |
| D10 | The terminal rows write fixed text for host values:  `inr` for a `stat` and a `realPath` that succeed (the mtime and the cwd change), `true` for `now` at or after 1700000000, and `some` for `getEnv` PATH. The path regressions check the values. |

| D11 | test/term/timeout-bad.err holds the full IO_ENV line and its newline, as spin.err. The prefix with a space at the end failed `git diff --cached --check` (trailing whitespace) after `git add`. |
| D12 | The first M6 anchor (`rename(from, to)` in place of `rename_excl(from, to)`) made `rename_excl` an unused function, thus the build failed (`-Werror`) and no row ran. That is not a valid kill. The M6 mutant now adds `(void)rename_excl;`, and the second run is a row kill. |

| Id | Mutant | Killer |
|---|---|---|
| M1 | `confirm` takes each answer that starts with `y` | path regression `FAIL IO driver: confirm yep M1: status 0, 4 bytes "true"` (KILLED;  then `FAIL fs row: confirm yep M1: the prompt or the socket pair`) |
| M2 | `confirm` gives true when `/dev/tty` does not open | terminal `FAIL terminal confirm-no-tty: the output differs from test/term/confirm-no-tty.out` (KILLED;  then confirm-pipe) |
| M3 | `confirm` reads standard input and writes the prompt to standard output (2 sites, D7) | terminal `FAIL terminal confirm-no-tty: the output differs from test/term/confirm-no-tty.out` (KILLED;  then `FAIL terminal confirm-pipe: the output differs from test/term/confirm-pipe.out`) |
| M4 | `appendLog` opens with `O_TRUNC`, not `O_APPEND` | path regression `FAIL fs check: appendLog two appends M4: build/fs/pr/s9-log/state/fsq/actions.log holds 4 bytes "two\n"` (KILLED) |
| M5 | `appendLog` has no `O_NOFOLLOW` | path regression `FAIL IO driver: appendLog link refused M5: status 0, 4 bytes "unit"` (KILLED) |
| M6 | `moveExcl` is a plain `rename` (D12) | path regression `FAIL IO driver: moveExcl destination there M6: status 0, 4 bytes "unit"` (KILLED) |
| M7 | `moveExcl` copies at `EXDEV` | path regression `FAIL IO driver: moveExcl EXDEV no copy M7: status 0, 4 bytes "unit"` (KILLED) |
| M8 | `readFileMax` ignores N | path regression `FAIL IO driver: readFileMax 4 of 10 bytes M8: status 0, 12 bytes ""0123456789""` (KILLED) |
| M9 | `realPath` is lexical only (`strdup` in place of realpath(3)) | path regression `FAIL IO driver: realPath missing tail: status 0, 28 bytes ""build/fs/pr/s9/d/new/x.txt""` (KILLED;  then `realPath link out of the root M9` and `realPath dot dot in the rest`) |
| M10 | `stat` uses `stat`, not `lstat` | path regression `FAIL IO driver: stat link M10: status 0, 44 bytes "{"kind":"file","size":10,"mtime":1793411548}"` (KILLED) |
| M11 | the timeout variable is not read | terminal `FAIL terminal ollama-timeout: the output differs from test/term/ollama-timeout.out` (KILLED;  then `FAIL terminal timeout-bad: want exit 1, got 0`) |

M1 to M11 ran after `git add`, each with `make -B check`, and each was
restored from the index (`git diff --quiet` gives 0). The runner is
s9a2-mutants.py in the work folder (each anchor must occur once, one
log for each mutant). After the restore, `make -B check` is GREEN and
`make -B check-clang` gives rc 0 (the final gate, with D11).

#### A2 review

The review reproduced a confirmation error: a line of 256 `n` bytes
followed by `yes` and a newline rejected the first prompt but approved
the next one with the same line. `confirm_tty` now drains an overlong
line through its newline or end of input before another prompt reads.
Two C regressions check that its tail cannot approve the next prompt
and that an answer on the following line is preserved.

After the fix, `make check` passes, including `check-clang`: path
regressions 327, terminal environment 11, terminal 42, all with zero
failures. The review found no CI or test weakening.

### Chunk A3:  driver part 2

Chunk A3 adds the driver part of the last 3 of the 11 S9 operations
(PLAN 10.4 and 10.5):  `findMax` (18), `searchMax` (19) and `treeSize`
(20), with the walk options (O-S9-2 (a), O-S9-3 (a), O-S9-7 (a)). Each
operation is a Layer value with its `io_step` case. A failure is `inl`
of `OP: ROOT: TEXT` (S6 Q12). The S6 `fs_walk` (find, search) does not
change.

Precondition:  HEAD d77e4e8 (the USER commit of A2 and the A2 review
fix, D1), `git status --short` empty, the A2 gate GREEN. A3 is a hand
build in 2 sessions:  session 1 (2026-11-06) did the driver and the path
regressions, session 2 (2026-11-12) did the terminal rows, the mutants,
the docs and the close.

| Suite | Count |
|---|---|
| examples | 36 checked, 0 failed |
| parse refusals | 14 |
| check refusals | 99 |
| evals | 211 |
| json | 36 |
| json refusals | 4 |
| gate | 0 failures |
| regressions | 6 |
| printer regressions | 2 |
| path regressions | 346 checked, 0 failed |
| terminal environment | 11 checked, 0 failed |
| terminal | 45 checked, 0 failed |

`make -B check-clang` gives rc 0. The dash sweep is empty.
`git diff --cached --check` is clean.

Edit sites:

- src/runtime/driver.c:  4 IoNames fields (`find_max`, `search_max`,
  `tree_size`, `jbool`) and their `find_ctor` calls, the keys `hits`,
  `files`, `cut`, `skipped`, `dirs` and `bytes`, 3 Layer values and
  `layer_of` arms, and 3 `io_step` cases. One block before
  `/* The trash name of the base name BASE`:  the walk options (`Opt`,
  `opt_names`, `opt_defaults`, `opt_ceilings`, `WalkOpts`, `walk_opt`,
  `walk_num`, `walk_list`, `walk_opts`), the capped walker (`WalkItem`,
  `Walk`, `WalkDir`, `walk_free`, `walk_error`, `walk_name_skipped`,
  `walk_path_skipped`, `walk_cap`, `walk_entry`, `walk_dir`,
  `walk_order`, `walk_size_order`, `walk_scan`), `walk_hit`,
  `walk_value`, `find_max`, `walk_line`, `search_max` and `tree_size`.
- test/path-regressions.c:  `fs_s9a3_rows` with the 14 rows of PLAN
  10.6 (3 for each operation, 5 for the walk options) and 5 review cases, the trees
  `fs_s9w_three`, `fs_s9w_skip`, `fs_s9w_depth`, `fs_s9w_search`,
  `fs_s9w_long` and `fs_s9w_tree`, the macros `FS_X5`, `FS_X25`,
  `FS_X100`, `FS_OPT` and `FS_NUM`, and the helpers `fs_cat`,
  `fs_hit_text`, `fs_blocks` and `fs_walk_case`. The rows make the
  expected texts that depend on the host at test time (A2 D8).
- test/terminal.c:  the fs rows find-max, search-max and tree-size in
  `fs_rows`, and their trees in `fs_items`.
- test/term/:  9 new files (NAME.lang, NAME.code and NAME.out for
  find-max, search-max and tree-size).
- formers/tcc-json.md:  `## S9 shapes` (stat, findMax, searchMax and
  treeSize).

The generators s9a3-rows.py and s9a3-term.py in the work folder made
the rows. Each anchor occurs once.

| Id | Deviation |
|---|---|
| D1 | The USER commit d77e4e8 holds the A2 review fix (`confirm_tty` drains a long line, 2 rows, `#### A2 review`). Thus the base count of the path regressions is 327, not 325. |
| D2 | A new capped walker (`walk_entry`, `walk_dir`, `walk_scan`) does the three operations. The S6 `fs_walk` (find, search) does not change. |
| D3 | Depth:  the root is level 0. The walk lists an entry at a level of `maxDepth` or less. It enters a folder at level L only when L is less than `maxDepth`. `maxDepth` is a bound, not a cut (`cut` stays false). |
| D4 | `cut` is true when `maxFiles` stops the walk (one more entry was there), or when there are more hits (treeSize:  folders) than `maxHits`. |
| D5 | `files` is the count of the entries that the walk looked at (`lstat`). A skipNames entry is not in the count. searchMax on a regular file root gives `files` 1 unless `maxFiles` is 0; then it gives `files` 0, no hits and `cut` true (A3 review). searchMax on a link root gives `files` 0 and no hits (S6 rule). |
| D6 | skipNames (fnmatch, flags 0, on the base name):  the walk does not list or enter the entry. skipPaths:  the walk lists the folder but does not enter it. The walk resolves paths before comparing them (A3 review), with literal matching when resolution fails. The walk does not enter a root that is in skipPaths. |
| D7 | The option errors are `inl OP: ROOT: TEXT` (S6 Q12):  `the walk options are not an object`, `the walk option K is not known`, `... is given twice`, `... is not an integer`, `... is negative`, `... is above N`, `... is not a list of texts` (skipNames) and `... is not a list of absolute paths` (skipPaths;  also a NUL byte or an item that is not a text). minSize and minMtime are not known keys of searchMax and treeSize. |
| D8 | searchMax does not read a regular file above `maxFileBytes`, and the file counts in `skipped`. The walk reads a binary file, but the file gives no hits (S6). The hit text stops at 240 bytes, then moves back to the start of a UTF-8 character. A read error gives `inl` (S6). After more than `maxHits` hits, the walk reads no more files. |
| D9 | treeSize is `du -x`:  the walk enters each level (`maxDepth` limits only the list). It does not enter a folder on another device (the bytes of that folder are 0, and it counts as an entry). Each folder at a level of `maxDepth` or less, the root included, is `{"path", "bytes", "files"}`. `bytes` is `st_blocks` times 512 of the folder and of each entry under it. `files` is the count of the entries under it. The largest comes first, a tie in byte order. A hard link counts each time. |
| D10 | A walk error (opendir EACCES or EPERM) gives `inl`, as S6. CLOSED in chunk B:  the USER ruled O-S9-8 (a) on 2026-11-20, thus the walk lists a refused folder under the root but does not enter it (`### Chunk B`, D2). |
| D11 | A Json Bool is `jbool` of `val_nat` 0 or 1. IoNames got the `jbool` constructor. |
| D12 | No row uses a negative literal. Row 11 (`walk options maxHits above the ceiling`) tests the ceiling. |
| D13 | The terminal rows find-max and tree-size write `host` in place of each `mtime` and each `bytes` value (a `mask` def:  a fold over Json with `boolIf` and `textEq`), as A2 D10. The row search-max has no host value. The path regressions check the values. |
| D14 | M12 also kills `searchMax maxHits 1 of 5` and `treeSize maxHits 1 of 2 cut`, because the three operations use the same `walk_cap`. |
| D15 | The final gate ran while the docs were written. The docs are not build inputs, and driver.c and the tests did not change after the mutant restore. |

| Id | Mutant | Killer |
|---|---|---|
| M12 | the hit cap lets one more hit in (`walk_cap`:  `count > maxHits + 1`) | path regression `FAIL IO driver: findMax maxHits 2 of 3 M12: status 0, 278 bytes` (3 hits, `"cut":false`) (KILLED;  then `searchMax maxHits 1 of 5` and `treeSize maxHits 1 of 2 cut`, D14) |
| M13 | the walk ignores `skipPaths` (`walk_entry` enters a skipped folder;  `walk_scan` still uses `walk_path_skipped`, thus no unused function) | path regression `FAIL IO driver: findMax hit in a skipped folder M13: status 0, 268 bytes` (the hit `skip/a.txt` is in, `"files":4`) (KILLED) |

M12 and M13 ran after `git add`, each with `make -B check`, and each was
restored from the index (`git diff --quiet` gives 0). The runner is
s9a3-mutants.py in the work folder (s9a2-mutants.py with a new LOGS and
MUTANTS). Each mutant built, thus each kill is a row kill (A2 D12).
After the restore, `make -B check` is GREEN and `make -B check-clang`
gives rc 0 (the final gate).

#### A3 review (2026-11-20)

- MEDIUM: absolute skipPaths did not prune folders when the root was
  relative or ended with a slash. Four new C cases reproduced entry into
  a skipped folder in findMax, searchMax and treeSize. Resolve option
  paths and walked folders before comparison, retaining the original
  response path spelling and literal matching when resolution fails.
- MEDIUM: searchMax on a regular file ignored maxFiles 0. A new C case
  reproduced a hit with files 1 and cut false. The direct-file branch
  now returns no hits, files 0 and cut true without reading the file.

All five review cases failed before their fixes. make check, including
check-clang, passes with 346 path regressions, 11 terminal environment
checks and 45 terminal checks. No test or CI check was weakened.

### Chunk A close

Chunk A is closed. A1 (96e5473) added the layer and the check of the 11
S9 operations. A2 (d77e4e8, with the A2 review fix) and A3 added the
driver part of each operation, the `tty_fd` and `log_path` seams and the
timeout variable. The 13 driver mutants M1 to M13 (PLAN 10.7) are
killed:  M1 to M11 in A2, M12 and M13 in A3.

| Suite | S8 close | Chunk A end | S9 target (after chunk C) |
|---|---|---|---|
| examples | 36 | 36 | 37 |
| check refusals | 88 | 99 | 99 |
| evals | 200 | 211 | 221 |
| json | 36 | 36 | 37 |
| path regressions | 301 | 346 | 347 |
| terminal environment | 9 | 11 | 11 |
| terminal | 31 | 45 | 48 |

The path regression target is 347, not 340, because the A2 review added
2 rows and the A3 review added 5. The terminal target is 48, not 47 (A2 D9). Chunk B adds
examples/fsq.lang, the make target `fsq`, 10 closed evals and the
mutants M14, M15 and M18. Chunk C adds the round trips, the fsq rows,
the mutants M16 and M17 and the S9 close. A3 D10 (HOME holds EPERM
folders) was OPEN for chunk B or C:  chunk B closed it (D2).

### Chunk B:  the program

Chunk B adds the guest program fsq (PLAN 10.3 and 10.5):
`examples/fsq.lang` (the tool definitions, the loop, the policy, the
cut, `confirm` and `appendLog`), the make target `fsq`, 10 closed evals,
the json golden and the mutants M14, M15 and M18. It also adds the walk
rule of O-S9-8 (a) (D2).

Precondition:  HEAD a8f5867 (the USER commit of A3 and the A3 review,
D1), `git status --short` empty, the A3 gate GREEN. B is a hand build in
the main loop in 3 sessions:  sessions 1 and 2 (2026-11-20 to
2026-11-23) did the walk rule, fsq.lang, the evals, the golden, the gate
and the mutants. Session 3 (2026-11-30) did the docs and the close.

| Suite | A3 (a8f5867) | Chunk B |
|---|---|---|
| examples | 36 checked, 0 failed | 37 checked, 0 failed |
| parse refusals | 14 | 14 |
| check refusals | 99 | 99 |
| evals | 211 | 221 |
| json | 36 | 37 |
| json refusals | 4 | 4 |
| gate | 0 failures | 0 failures |
| regressions | 6 | 6 |
| printer regressions | 2 | 2 |
| path regressions | 346 checked, 0 failed | 350 checked, 0 failed |
| terminal environment | 11 checked, 0 failed | 11 checked, 0 failed |
| terminal | 45 checked, 0 failed | 45 checked, 0 failed |

`make -B check-clang` gives rc 0. The dash sweep is empty.
`git diff --cached --check` is clean.

Edit sites:

- examples/fsq.lang (new, 289 lines):  the closed parts (the policy, the
  cut, the result text and the request, D3) and the IO part (the loop,
  the tool calls, `confirm` and `appendLog`, D9 and D10).
- Makefile:  `fsq` in `.PHONY`, and the targets `fsq` and `build/fsq`
  (D11).
- src/runtime/driver.c:  `walk_dir` does not enter a refused folder
  under the root (D2).
- test/eval/expect.txt:  the 10 fsq evals (D3).
- test/json/fsq.json:  the golden of examples/fsq.lang.
- test/path-regressions.c:  the tree `fs_s9b_denied` and `fs_s9b_rows`
  (4 rows, D2).
- formers/tcc-json.md:  `## S9 shapes`, the walk rule for a refused
  folder (D2).
- docs/PLAN.md:  10.9, the item O-S9-8 and its ruling (D2).
- docs/STATUS.md:  A3 D10 and the chunk A close point to D2, and this
  section.

| Id | Deviation |
|---|---|
| D1 | STEP 0 drift. The A3 USER commit a8f5867 has tree c04dc4a4, not the staged 9d88fab6:  it holds the A3 review (2026-11-20, `#### A3 review`):  skipPaths compared after realpath, searchMax with maxFiles 0 on a file root, 5 path regression rows (341 to 346). The USER accepted it as the B base (2026-11-20). |
| D2 | O-S9-8 (A3 D10), RULED (a) by the USER 2026-11-20 (PLAN 10.9). The walk (findMax, searchMax, treeSize) lists a folder under the root that opendir refuses with EACCES or EPERM (macOS TCC in HOME), but does not enter it, as a skipPaths folder. No response field changes. A root that opendir refuses still gives `inl`. Edit sites:  driver.c `walk_dir` (`level > 0u` and EACCES or EPERM gives 1);  test/path-regressions.c `fs_s9b_denied` and `fs_s9b_rows` (4 rows:  findMax, searchMax and treeSize over a mode 0 folder, and a denied root). The 3 walk rows failed before the fix (s9b/prefix-run.log). Path regressions 350 at B;  the C target is 351 (347 + 4). |
| D3 | fsq.lang has closed parts and an IO part. The closed parts are the policy (`allow`, `inRoot`, `under`, `denied`, `deniedName`, `deniedFolders`, `absPath`), the cut (`keepEntries`, `cutText`, `utf8Back`, `note`), the result text (`walkText`, `findText`, `hitsView`, `readText`) and the request (`requestWith`, `tools`). Thus the 10 evals and the 3 mutants use only closed functions. The 10 evals:  sampleRequest, toolNames, sampleCalls, sampleAnswer, rootInside, rootOutside, linkOut (M14), deniedRead, findDenied (M15), cutSixty (M18). |
| D4 | A model path that does not start with "/" is put under the root (`absPath`);  "" is the root. The system message tells this to the model. Each model path goes through `realPath` (it resolves the longest existing part, thus a new path of make_dir, move or copy also resolves), then `allow` checks the resolved path. |
| D5 | A change (make_dir, move src and dst, copy dst, trash) needs a path below the root:  the root itself is refused (`inRoot` with C true). A read and the copy src accept the root. |
| D6 | The denylist applies to the resolved path. The walks also get skipPaths = the 4 denied folders (O-S9-2). The hits of a walk with a denied path drop before the cut (`pathOk`);  the list_dir entries with a denied path drop before `stat` (`nameOk`). |
| D7 | find `modified_within` is a count of days:  minMtime = now minus days * 86400, 0 or less gives no limit. The defaults:  find maxDepth 8 and name_glob `*`, search_text maxHits 50, disk_usage maxDepth 2. |
| D8 | read_file reads at most 4096 bytes (`capRead`:  max_bytes 0 or less gives 4096). The note counts the stat size minus the kept bytes. `utf8Back` drops at most 3 end bytes;  a text that is still not UTF-8 gives `binary file, N bytes` (N = the stat size). |
| D9 | A tool message is `{"role":"tool","tool_name":N,"content":T}`. The calls of one reply run in order. At step 8 with tool_calls, fsq does not run the calls:  it writes `fsq: stopped after 8 steps` and the content of the last reply. An ollama error writes `fsq: E` and stops. |
| D10 | The appendLog line is `{"time","op","paths","result"}` plus "\n":  the driver writes the text as given (driver.c line 1142 comment). A log failure writes `fsq: the log failed: E` and gives the model `RESULT; the log failed: E`. |
| D11 | The Makefile had no S8 example target (`rg -n 'organize\|chat' Makefile` finds none). `fsq` is the first example target:  `.PHONY` holds `fsq`, and `build/fsq` depends on build/langc and examples/fsq.lang. No install target (PLAN 10.8). |
| D12 | The mutant sites. M14:  in `allow`, `inRoot c r q` becomes `inRoot c r (absPath r p)` (a lexical check of the model path). M15:  in `hitsView`, the `filter (pathOk h)` goes. M18:  `keepEntries` gives `pair l ""`. |

| Id | Mutant | Site | Killing eval | Verdict | FAIL line |
|---|---|---|---|---|---|
| M14 | the root check before `realPath` (lexical) | `allow` (D12) | linkOut | KILLED (rc 2) | `FAIL eval fsq linkOut: want "refused: /h/link: the path is not under the root", got exit 0: "ok: /etc/passwd"` |
| M15 | no denylist on the `findMax` result | `hitsView` (D12) | findDenied | KILLED (rc 2) | `FAIL eval fsq findDenied` (the hit `/h/.ssh/id_rsa` stays) |
| M18 | no cut | `keepEntries` (D12) | cutSixty | KILLED (rc 2) | `FAIL eval fsq cutSixty` (60 entries kept, no note) |

M14, M15 and M18 ran after `git add`, each with `make -B check`, and
each was restored from the index (`git diff --quiet` gives 0, and the
staged diff did not change). The runner is s9b/s9b-mutants.py in the
work folder (s9a3/s9a3-mutants.py with a new LOGS, MUTANTS and FSQ).
Each mutant built, thus each kill is an eval FAIL line, not a build
error (A2 D12). Each log also has `FAIL json examples/fsq.lang`, because
the golden differs. After the restore, `make -B check` is GREEN and
`make -B check-clang` gives rc 0 (the final gate).

Chunk C targets:  path regressions 351 (the chunk A close target 347
and the 4 D2 rows), terminal 48, and the mutants M16 and M17 (PLAN 10.5
and 10.7).

Review follow-up for chunk B. The host walks receive both denied paths
and denied names. fsq caps model depth and hit limits at their defaults
and floors the mtime threshold at zero before subtraction can overflow.
The additional walkOptionsSample eval brings the eval total to 222.
