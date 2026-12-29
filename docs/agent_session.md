# Agent session

`tools/lsw1_session.py` is one front door to what the checkout knows about a
retail function: unit, target assembly, callers/callees, data references,
objdiff percent, C definition, JP PC pair, hillclimb attempts, park reason,
facts and local artifacts. It wraps existing tools without replacing them:
`score` runs `score_fn.py`, `verify` runs `verify_fn.py --strict-symbols`, and
`decompile` reads or writes `work/NAME/` artifacts.

## Running it

```sh
python3 tools/lsw1_session.py info
python3 tools/lsw1_session.py lookup NuFileOpen
python3 tools/lsw1_session.py asm 0x800035F4 max_lines=40
python3 tools/lsw1_session.py callers NuFileSeek depth=2
python3 tools/lsw1_session.py twins NuFileOpen near=true
python3 tools/lsw1_session.py help
python3 tools/lsw1_session.py brief
python3 tools/lsw1_session.py serve                       # JSON lines on stdin/stdout
python3 tools/lsw1_session.py mcp                         # MCP over stdio
```

One-shot commands print the result (`asm` and `decompile` text first); pass
`--json` for raw JSON. `key=value` sets parameters and a bare first argument
fills the op's main parameter.

### JSON lines

Send one JSON object per line with `op` and parameters (`id` is echoed):

```jsonl
{"id":1,"op":"lookup","function":"NuFileOpen"}
{"id":1,"ok":true,"token":0,"result":{"name":"NuFileOpen","address":"0x800035F0",...}}
```

Error codes: `not-found` (with `candidates`), `bad-request`, `unknown-op`,
`no-asm`, `no-artifact`, `invalid-fact`, `timeout`, `bad-json`, `internal`.
Errors do not terminate the session.

### MCP

`mcp` speaks newline-delimited JSON-RPC 2.0 on stdio (`initialize`, `ping`,
`tools/list`, `tools/call`). Read-only ops set `readOnlyHint: true`; `score`,
`verify`, `annotate` and `retract` do not. Opt in per session (off by default
to avoid paying 16 tool schemas in every turn):

```sh
claude --mcp-config tools/lsw1.mcp.json
```

## Freshness and `changes_since`

Each request checks mtime and size of `symbols.txt`, `splits.txt`,
`report.json`, `facts.jsonl`, `plan.toml`, `build/GL5E4F/asm/*.s`, `src/`,
PC anchors, hillclimb ledgers and `rejected_renames.tsv`, reloading changed
inputs and advancing the `token` for functions whose hashed answer changed.

In a `serve` or `mcp` process, `changes_since token=N` lists functions whose
answer changed after `N` (one-shot calls always start at token 0). If `info`
reports `report_older_than_src`, run `tools/build-quiet` (the session never
rebuilds).

## Facts

`config/GL5E4F/facts.jsonl` is an append-only store of claims about retail
addresses, written via `annotate` or `tools/lsw1_facts.py add` and read via
`lookup`/`facts`.

| Status | Use when | `evidence` names |
|---|---|---|
| `proven` | target assembly, relocations or runtime capture show it | the instructions, relocation or capture |
| `likely` | heuristic or donor lead (OpenSaga, JP PC pair, call-graph match) | the lead |
| `asserted` | someone stated it (Ellie's gameplay answer or reviewer) | who and when |

Kinds: `name`, `type`, `sig`, `field` (`OFFSET NAME TYPE`), `note`. Records
without evidence, non-identifier `name`s, or names in `rejected_renames.tsv`
are refused. A fact is not progress and never overrides `symbols.txt`, headers
or target assembly; a differing `name` fact appears as a pending rename for
`tools/ls1_rename.py`. Retractions append a new record with a reason. Validate
with `tools/lsw1_facts.py check`.

## What each answer says

| Op | Says | Does not say |
|---|---|---|
| `info` | inputs read, ages, counts, token | that the build matches your sources |
| `functions` | symbols filtered by name, unit, status and size, with objdiff percent | strict verification or promotion |
| `lookup` | unit, direct callers/callees, addressed data, data tables pointing at it, objdiff %, defining C file, JP PC pair/audit, hillclimb attempts, park, facts, local artifacts | indirect callers, strict verification, or that a `likely` fact or PC pair is right |
| `asm` | retail instructions with resolved relocations | anything about your compiled object |
| `callers` / `callees` | direct `bl` and `@ha`/`@l` references to a depth | indirect calls through pointers |
| `xrefs` | functions addressing a data symbol via `@ha`/`@l`/`@sda21` | accesses through a base register after first load |
| `twins` | retail functions with matching or near instruction shapes | that a twin's C compiles to this function |
| `decompile` | Ghidra (GC), JP PC body (`supported` pairs only) or m2c draft | matching source |
| `score` | whether compiled code matches retail and the first difference | acceptance |
| `verify` | `VERIFIED` or the first strict difference on the current build | `PROMOTED` |
| `facts` | recorded claims with status, evidence, author and date | that a claim is right |
| `changes_since` | functions whose answer changed after a token | changes before the process started |

An objdiff percentage of 100 is not `VERIFIED`, and `VERIFIED` is not
`PROMOTED` ([invariants](../AGENTS.md#invariants)).

## Twins

`twins` reduces functions of ≥12 instructions to mnemonic + operand-kind shapes
(`pattern_library.shape`), dropping registers, offsets, constants and targets.
Without a function argument, it lists exact-shape families mixing matched and
unmatched functions; `near=true` ranks matched functions by Jaccard overlap of
4-instruction shape windows. Worth one check before drafting, not a standalone
lane.
