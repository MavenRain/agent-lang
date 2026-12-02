# TinyCC JSON realization

Paths below are relative to this host kit, or to the root of a generated
language. The template's `formers/FORMERS.md` gives the host-neutral laws.
The front end in `src/front/` is a fork of the tcc-wasm front end (`README.md`,
section Origin). Each status covers `langc check`, `langc eval` and
`langc json`. `test/gate.sh` checks every example, every eval line in
`test/eval/expect.txt` and every JSON golden in `test/json/`. `make check`
also runs `test/regressions.js` for type safety, complete type metadata,
binder scope and domain declarations.

| ID | Former | Status and evidence |
|---|---|---|
| F1 | Product | DONE: `pair`, `first`, `second`; `examples/formers.lang`, `examples/functions.lang` |
| F2 | Coproduct | DONE: `inl`, `inr`; `examples/formers.lang`, `examples/laws.lang` |
| F3 | Option | DONE: `none`, `some`; `examples/formers.lang`, `examples/monad.lang` |
| F4 | List | DONE: `nil`, `cons`; `examples/formers.lang`, `examples/inventory.lang` |
| F5 | Monad pure/map/bind | DONE over Option, Sum E and List: `examples/monad.lang`, `examples/laws.lang` |
| F6 | Algebra fold | DONE over Nat, List and each family: `examples/algebra.lang`, `examples/entries.lang` |
| F7 | Algebra unfold | DONE into List with a Nat step limit: `examples/algebra.lang`. DONE at a cofamily (S4): `unfold g s` takes 2 arguments, and `out` gives the layer `F ps (C ps)`: `examples/stream.lang`, `examples/colist.lang`, `examples/mealy.lang`. A def at a cofamily type is not in the JSON document. An instance that holds a cofamily value stops the build with JSON_VALUE: `test/emit/codata.lang` (`## S4 shapes`) |
| F8 | Filter | DONE over Option and List: `examples/monad.lang`, `domain/domain.lang` |
| F9 | Non-dependent Pi | DONE: `examples/functions.lang` |
| F10 | Dependent Pi | DONE: `examples/functions.lang`, `examples/universes.lang` |
| F11 | Sigma | DONE: `pack`, `witness`, `payload`; `examples/sigma.lang` |
| F12 | Eq refl/symm/trans | DONE: `examples/equality.lang`, `examples/laws.lang` |
| F13 | Eq transport/cong | DONE: `examples/equality.lang` |
| F14 | Universes | DONE: `Type 0` and `Type 1`, without cumulativity; `examples/universes.lang`, `test/check/cumulative.lang`, `test/check/type2.lang` |
| F15 | Generic indexed family | DONE in `domain/` only (rule R1): `Lot` in `domain/domain.lang`, `examples/inventory.lang` |

JSON output of each former: `README.md`, section The JSON document.
Functions, types, families and equality proofs are not instances. Thus
F9, F10, F14 and the F12 and F13 proofs have no JSON value of their own.
A Sigma payload of `Eq` type is `null`.

S1 rows (the coin-lang 61f1c8e kernel port, 2026-10-19). Each status
covers `langc check`, `langc eval` and `langc json`.

S1 replaces the kit `Eq` encoding above: paths, including Sigma payloads,
retain their structure. Formal `hcomp` objects include `phi`, `tube` and
`base`; `phi` and `tube` are source strings in the same interval context.

| ID | Feature | Status and evidence |
|---|---|---|
| C1 | Paths: `PathP`, `Path`, `@`, `refl` | DONE: `examples/paths.lang`, `examples/equality.lang` |
| C2 | `transp` | DONE: `examples/kan.lang` |
| C3 | `hcomp` | DONE: `examples/kan.lang`, `examples/circle.lang` |
| C4 | Glue, `glue`, `unglue` | DONE: `examples/glue.lang` |
| C5 | `ua`, `uaArrow` | DONE: `examples/univ.lang`, `examples/equiv.lang` |
| C6 | HITs `S1`, `Trunc1`, `Trunc0`, `Quot` | DONE: `examples/circle.lang`, `examples/trunc.lang`, `examples/quot.lang` |
| C7 | `Fin` and the Fin transport tables in JSON | DONE: `examples/fin.lang`, `examples/dec.lang`, `test/json/fin.json` |
| C8 | The builtins `Empty` and `absurd` | DONE: `examples/dec.lang`, `test/path-regressions.c` |

## S2 shapes: indexed constructors, block folds and elims

The three S2 goldens show the shapes that S2 adds. The emitter does not
change the 20 S1 goldens.

- An indexed constructor value is an object with `tag` and one member for
  each field, in field order. The index arguments of the type are not
  fields, so they do not appear in the value (`test/json/indexed.json`):
  `{"name":"vecTwo","type":"Vec (Fin 2) 2","value":{"tag":"vcons","consLen":1,"consHead":0,"consTail":{"tag":"vcons","consLen":0,"consHead":1,"consTail":{"tag":"vnil"}}}}`.
  A path constructor of an indexed family keeps the S1 shape
  `{"path":NAME,"args":[...]}`, for example `{"path":"vswap","args":[0,0,1,{"tag":"vnil"}]}`.
- A value of a block sort has the same object shape. A field of a sibling
  sort is printed at the sibling type: the `adopt` value of `Charter Nat`
  holds a `Ratified Nat (genesis Nat)` field, and the single constructor
  of `Ratified` prints without a `tag` (`test/json/mutual.json`):
  `{"name":"charterOne","type":"Charter Nat","value":{"tag":"adopt","adoptBase":{"tag":"genesis"},"adoptRule":{"ratifyBase":{"tag":"genesis"},"ratifyRule":7}}}`.
  A block fold that computes is a plain value: `{"name":"adoptedOne","type":"Nat","value":7}`.
- An elim that computes is a plain value (`{"name":"vecTwoCountE","type":"Nat","value":2}`)
  or a refl (`{"name":"quotEqAtE","type":"PathP (fun _ => Trunc0 (Fin 4)) (trunc0 (Fin 4) 2) (trunc0 (Fin 4) 2)","value":{"refl":{"trunc":2}}}`).
  A stuck elim on a formal `hcomp` is printed as a path with `from`, `to`
  and the `term` as source text (`test/json/elim.json`, `hcompE`):
  `"value":{"from":{"tag":"vcons",...},"to":{"tag":"vcons",...},"term":"fun j => elim (fun k => fun w => Vec (Fin 2) k) (vnil (Fin 2)) (fun _x0 => ... ) (hcomp (Vec (Fin 2) 2) (j \/ ~j) (fun i => [ ... ]) (...))"}`.

## S3 shapes: Text, Int64, big Nat and JSON

The three S3 goldens (`test/json/text.json`, `test/json/int64.json`,
`test/json/json.json`) show the shapes that S3 adds. The emitter does not
change an S2 shape.

- A `Text` that is valid UTF-8 is a JSON string. The emitter writes `"`,
  `\` and each byte below 0x20 as `\u00xx` (lowercase) and copies all the
  other bytes: `{"name":"greeting","type":"Text","value":"hello, world"}`.
- A `Text` that is not valid UTF-8 is an object with one member `bytes`:
  two lowercase hex digits for each byte (Q4):
  `{"name":"rawBytes","type":"Text","value":{"bytes":"c080"}}`.
- An `Int64` is a JSON number in decimal, also when it is negative:
  `{"name":"wrapped","type":"Int64","value":-9223372036854775808}`.
- A `Nat` at or above 2^64 is a bare JSON number of any length (Q6 (a)),
  not a string: `{"name":"bigSum","type":"Nat","value":18446744073709551616}`.
  A reader that keeps a number as a double loses the low digits.
- A `Json` value has the family shape. `jnum` holds a `Sum Int64 Text`:
  `{"inl":7}` for an integer that fits Int64, `{"inr":"1.5"}` for each
  other number text (`test/json/json.json`, `doc`):
  `{"tag":"jnum","jnumValue":{"inr":"1.5"}}`.

## S4 shapes: cofamilies

S4 adds no JSON shape. A cofamily value is an infinite object, thus the
emitter does not write it (S4 Q7). The emitter does not change an S2 or an
S3 shape.

- A cofamily type, for example `Stream Nat` or `Mealy Nat Nat`, is not an
  instance type.
- A def at a cofamily type is not in the document, as a def at a function
  type is not. A program with `def nats : Stream Nat := unfold ...` and
  `def two : Nat := 2` gives
  `{"agent-lang":1,"instances":[{"name":"two","type":"Nat","value":2}]}`.
- An instance that holds a cofamily value stops the build with JSON_VALUE
  (`test/emit/codata.lang`, `held : Prod (Stream Nat) Nat`):
  `langc: JSON_VALUE: held: the instance holds a coinductive value, which has no JSON form`.

## S5 shapes: IO

S5 adds no JSON shape. `IO A` is a cofamily, thus the S4 rule applies to
`IO` (S5 Q11). A def at an IO type is not in the document, and an
instance that holds an IO value stops the build with JSON_VALUE. The
golden `test/json/io.json` of `examples/io.lang` holds only the closed
values: `noText`, `lines`, the 8 trace texts and the 4 Option values. The
IO defs and the functions are not in it. The kit `build` verb is now
`langc json PROG [-o OUT]` (O20 (a)). `langc build PROG -o OUT` writes a
console program (`docs/PLAN.md`, section 7).

## S6 shapes: filesystem responses

S6a adds no instance shape. The IO rule of S5 applies: a def at an IO
type is not in the document. The golden `test/json/fs.json` of
`examples/fs.lang` holds only closed values. At run time the driver gives
each response as a domain value of `Sum Text Json` or `Sum Text Text`.
The `inr` values have these forms (`jsonRender` renders the Json
payloads; readFile returns Text directly):

- listDir: `inr` of an array of `{"name","kind"}`, sorted by the name in
  byte order, without `.` and `..`. The kind is `file`, `dir`, `link` or
  `other` (from `lstat`), for example
  `[{"name":"a.txt","kind":"file"},{"name":"l","kind":"link"},{"name":"sub","kind":"dir"}]`.
- find: `inr` of an array of path texts, sorted in byte order. A path is
  the root, a `/`, then the path under the root, for example
  `["build/fs/term/find-glob/a.c","build/fs/term/find-glob/sub/c.c"]`.
- readFile: `inr` of the Text with all the bytes of the file. A NUL byte
  stays in the Text.
- search: `inr` of an array of `{"path","line","text"}`, sorted by the
  path, then by the line, for example
  `[{"path":"build/fs/term/search-text/a.txt","line":1,"text":"one apple"}]`.
  The line starts at 1. The text has no `\n`.
- diskUsage: `inr` of `{"total","free","available"}` in bytes.
- A number (a search line or a diskUsage value) is `jnum (inl n)` with an
  Int64 when it is at most INT64_MAX, else `jnum (inr t)` with the
  decimal text (Q9).
- A failure is `inl` of an error Text. OS errors use `OP: PATH: TEXT`,
  with the operation name, the failing path (which can be a descendant
  of a walk root) and `strerror` for the error, for example
  `listDir: build/fs/pr/read/none: No such file or directory`.
- Input validation has its own detail text: a NUL byte in a path gives
  `OP: the path holds a NUL byte`, without the path; a NUL byte in a
  find glob gives `find: ROOT: the glob holds a NUL byte`; an empty
  search text gives `search: ROOT: the search text is empty`.

## S7 shapes: ollama responses

S7 adds no instance shape. The golden `test/json/ollama.json` of
`examples/ollama.lang` holds only closed values. At run time the driver
gives each response as a domain value of `Sum Text Json`:

- `inr` of an array of each response object, in the order of the
  NDJSON lines. An empty line is skipped. A `"stream": false` body gives
  one object, for example
  `[{"model":"m","response":"hi","done":true}]`.
- A stream gives one object for each line, for example
  `[{"response":"a","done":false},{"response":"b","done":false},{"response":"","done":true}]`.
- A failure is `inl` of `ollama: URL: TEXT`, with the URL
  `http://HOST:PORT/PATH`, for example
  `ollama: http://127.0.0.1:1/api/chat: Connection refused`.
- A non-2xx status gives `STATUS: TEXT` with the `error` string of the
  body, else the raw body, for example `404: model 'x' not found`.
- A line that is not JSON gives `line N: byte B: TEXT` (the jsonParse
  text), for example `line 2: byte 5: expected a value`.
- A cut body gives `the stream ends before its end`. Headers without
  CRLF CRLF give `the headers do not end with CRLF CRLF`. A timeout gives
  `the read timed out`. A body over 64 MiB gives `the response is larger
  than 67108864 bytes`.
- Input validation has its own detail text: `ollama: PATH: the path does
  not start with /`, `ollama: PATH: the path holds a space or a control
  byte` and `ollama: OLLAMA_HOST: TEXT` for a bad OLLAMA_HOST.

## S9 shapes: stat and walk responses

S9 adds no instance shape. The goldens of `examples/io.lang` and
`examples/fs.lang` hold only closed values. At run time the driver gives
the response of `stat`, `findMax`, `searchMax` and `treeSize` as a
domain value of `Sum Text Json`. The `inr` values have these forms
(`jsonRender` renders the Json payloads):

- stat: `inr` of `{"kind","size","mtime"}` from `lstat`. The kind is the
  S6 kind (`file`, `dir`, `link` or `other`), thus a link gives `link`.
  The size is `st_size` in bytes. The mtime is `st_mtime` in seconds
  after the epoch, as `jnum (inl n)` with a signed Int64 (an mtime
  before the epoch stays negative), for example
  `{"kind":"file","size":2,"mtime":1794491689}`.
- findMax: `inr` of `{"hits","files","cut"}`. A hit is an entry with a
  base name that the glob matches (as find), a size of `minSize` or
  more and an mtime of `minMtime` or more. Each hit is
  `{"path","kind","size","mtime"}` (from `lstat`, as stat). The hits are
  in byte order of the path, for example
  `{"hits":[{"path":"build/fs/term/find-max/a.c","kind":"file","size":2,"mtime":1794491689}],"files":3,"cut":false}`.
- searchMax: `inr` of `{"hits","files","skipped","cut"}`. Each hit is
  `{"path","line","text"}`, as search. The text stops at 240 bytes,
  then moves back to the start of a UTF-8 character. `skipped` is the
  count of the regular files above `maxFileBytes`, which the walk does
  not read, for example
  `{"hits":[{"path":"build/fs/term/search-max/a.txt","line":1,"text":"one apple"}],"files":2,"skipped":1,"cut":false}`.
- treeSize: `inr` of `{"dirs","files","cut"}`. Each dir is
  `{"path","bytes","files"}` for the root and for each folder at a level
  of `maxDepth` or less (the root is level 0). `bytes` is `st_blocks`
  times 512 of the folder and of each entry under it, on the device of
  the root (as `du -x`). `files` is the count of the entries under it.
  The largest comes first, a tie in byte order of the path, for example
  `{"dirs":[{"path":"r","bytes":8192,"files":3},{"path":"r/d","bytes":4096,"files":1}],"files":3,"cut":false}`.
- In each walk response, `files` is the count of the entries that the
  walk looked at (`lstat`). For a directory root, the root and a skipNames entry are not in
  the count. A searchMax regular file root counts as one, unless
  maxFiles is zero: then no file is read, files is 0 and cut is true. `cut` is true when `maxFiles` stops the walk, or when there
  are more hits (treeSize: dirs) than `maxHits`. `maxDepth` is a bound,
  not a cut. A count or a byte number follows the S6 number rule (Q9).
- The walk options are one Json object. A missing key takes its
  default:  `maxDepth` 8 (ceiling 64), `maxHits` 50 (1000), `maxFiles`
  20000 (200000), `maxFileBytes` 1048576 (16777216), `minSize` 0 and
  `minMtime` 0 (findMax only, no ceiling), `skipPaths` and `skipNames`
  empty.
- skipPaths names absolute folders that the walk does not enter.
  Existing paths are resolved before comparison, so relative roots,
  trailing slashes and aliases match the same folder. The response
  retains the original path spelling.
- A folder under the root that opendir refuses with EACCES or EPERM
  (for example a macOS TCC folder in HOME) is listed but not entered,
  as a skipPaths folder (O-S9-8 (a), S9 chunk B). No response field
  changes. A root that opendir refuses still gives `inl` (S6 Q12).
- A failure is `inl` of `OP: ROOT: TEXT` (S6 Q12). A walk option error
  has the texts `the walk options are not an object`, `the walk option
  K is not known`, `... is given twice`, `... is not an integer`, `...
  is negative`, `... is above N`, `... is not a list of texts`
  (skipNames) and `... is not a list of absolute paths` (skipPaths), for
  example `findMax: build/fs/pr/s9w-three: the walk option maxHits is
  above 1000`. A NUL byte in the root gives `OP: the path holds a NUL
  byte`, a NUL byte in the glob gives `findMax: ROOT: the glob holds a
  NUL byte`, and an empty search text gives `searchMax: ROOT: the search
  text is empty`.
