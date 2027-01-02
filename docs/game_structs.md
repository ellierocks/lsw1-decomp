# LSW1 game struct headers

The first Phase 3 game-header batch uses sparse GC layouts under
[`include/game`](../include/game). Engine headers remain independently owned.
Names describe the checked consumers; unknown bytes remain `char unk[N]`.
Only explicitly documented strides or allocation sizes establish full extents;
other `sizeof` values describe confirmed views and must not be used for arrays.

## Selection and access ranking

Retail assembly was scanned in `auto/game/{creature,obstacle,pickups,turret}`,
`auto/characters/apiobject` and `auto/ai`. Ranked discovery signatures:

| Rank | Type | Candidate accessing functions | Signature |
| --- | --- | ---: | --- |
| 1 | `NUGAMEOBJECT_s` | 50 | `lwz +0x60` and `lwz +0x64` through the same register in one function |
| 2 | `NUAIPACKET_s` | 35 | `lwz/stw/lfs/stfs` through incoming r5 at one of the confirmed packet offsets, in aisys |
| 3 | `NUAISCRIPTPROCESS_s` | 2 | timer `+0x24` through incoming r4 in aisys |
| 4 | `NUCHARACTERDATA_s` | 1 | character-data load `+0x64`, then callback load `+0x1C` within four instructions |
| 4 | `NUAPIOBJECT_s` | 1 | owner `+0x50`, then float `+0x1E8` in `Condition_StuckTime` |

These are reproducible syntactic candidate counts, not a whole-program type or
alias proof: register reuse and other structs can create false hits, and moved
pointers and other members create misses. Character data is included despite
its narrow callback signature because it is reached from the highest-ranked
object. The strict consumers below establish the published fields. Local scan
lists are retained in `work/gameheaders_{character,ai}_rank.json`.

## Confirmed fields

[`creature.h`](../include/game/creature.h), `NUGAMEOBJECT_s`:

| Offset | Field / width | Retail evidence in `fn_800AA92C` |
| --- | --- | --- |
| `0x60` | `characterModel`, pointer | `lwz`, passed to renderer |
| `0x64` | `characterData`, pointer | `lwz`, then callback load |
| `0x208` | `motionFlags`, u32 | `lwz`, mask `0x800` skips draw |
| `0x28C` | `drawResult`, u8 | renderer result `stb`, subsequent `lbz` |
| `0x290` | `drawUpdated`, u8 | `stb 1` |
| `0xEEC` | `playerPacket`, pointer | `lwz`, argument formed at `+0x194` |
| `0xF28` | `flagsF28`, u32 | `lwz/stw`, draw mask `0x200`, result bit `0x100` |
| `0x1060` | `drawFlags`, u32 | `lwz`, renderer argument |
| `0x1080` | `drawMatrixEnabled`, u8 | `lbz`, selects matrix argument |

The loop advances by **0x1098** at `0x800AAA0C`. Matrix arguments at `+8`,
`+0xC8`, `+0x108`, `+0x148` remain opaque: passing an address does not prove
member extents. The API-object relationship is not established by this batch;
no embedding or cast between `NUGAMEOBJECT_s` and `NUAPIOBJECT_s` is declared.

[`character.h`](../include/game/character.h), `NUCHARACTERDATA_s`: `drawFn`
at `0x1C`, a function pointer taking the object and returning void, loaded and
called by the same loop. The GC array stride is `0x48`, established below.

[`apiobject.h`](../include/game/apiobject.h), `NUAPIOBJECT_s`: `stuckTime`
at `0x1E8`, `lfs` in `Condition_StuckTime` after loading the owner from the packet.
The name identifies this condition's observable value; it does not establish
whether other consumers use it as a respawn timer.

[`ai.h`](../include/game/ai.h), `NUAIPACKET_s`:

| Offset | Field / width | Strict consumer |
| --- | --- | --- |
| `0x50` | `owner`, pointer | `Condition_StuckTime` |
| `0x54`, `0x58` | `nearestOpponent`, pointer; `nearestOpponentRange`, f32 | `Condition_NearestOpponentRange` |
| `0x64`, `0x68` | `opponent`, pointer; `opponentRange`, f32 | `Condition_GotOpponent`, `Condition_OpponentRange` |
| `0xF8` | `triggerArea`, pointer | `Condition_GotTriggerArea` |
| `0xFC` | `locator`, pointer | `Condition_GotLocator` |
| `0x118` | `pathFlags`, u32 | `Condition_OnPath`, mask `0x8000` |
| `0x1A0` | `movementFlags`, u32 | `Condition_PathBlocked`, mask `0x100` |
| `0x1C0` | `timeOffPath`, f32 | `Condition_TimeOffPath` |

Pointer target types for locator/area remain forward declarations. The same
header's `NUAISCRIPTPROCESS_s` confirms only `timer`, f32 at `0x24`, via
`Condition_Timer` (`lfs`) and `Action_ResetTimer` (`stfs`).

## Donors, matching and limits

OpenSaga pin `7bb2402aa902d08f0979892ca23ee80e809e5ee1` was inspected through
`legoapi/items/base/apiobject.h`, `legoapi/characters/core/character.h`,
`legoapi/ai/game/creature.cpp`, `legoapi/ai/core/aisysall.cpp` and
`gameapi/ai/aisys/aiscript_types.h`. The semantic leads transfer, but donor
layout does not: game-object stride is GC `0x1098`, callback GC `+0x1C`
versus donor `+0x20`; packet owner is GC `+0x50` versus donor `+0xD0`;
time off path is GC `+0x1C0` versus donor `+0x204`.
Donor `GotLocator`/trigger-area uses processor fields while GC uses the packet;
`PathBlocked` uses a different byte/mask; TCS `ResetTimer` parameter parsing is
absent from GC. These transfers were rejected, and all other regions stay opaque.

Each of the 12 consumers above has a task pack, donor review and
`hillclimb.py try --donor-note` record locally. Reproduce acceptance with:

```sh
python3 tools/verify_fn.py NAME --unit auto/ai/aisys/aisys --build --strict-symbols
python3 tools/verify_fn.py fn_800AA92C --unit auto/game/creature --build --strict-symbols
```

Eleven functions are new matches; `Condition_Timer` already matched and now uses
the shared type. None is parked. The draw loop improved from 58/64 to 64/64
instructions by keeping conditional arguments inline. `Condition_TimeOffPath`
improved from 4/7 to 7/7 with a minimized redundant guard found by
`tools/permute_setup.py Condition_TimeOffPath --run -- -j 4 --stop-on-zero --best-only`
(75 generated candidates). Manual/ledger attempts stayed below 15 per target;
shared-tool `Text file busy` retries are retained in the ledger. There were no
independent-store ordering near-misses requiring `order_search.py`.

Both units remain **NonMatching**: the other functions and complete unit sections
and relocations are unproven. **Zero promoted bytes**, no split, symbol, pin or
oracle changes. Timestamps live locally in `work/gameheaders_timing.txt`.
The pre-rebase report moves from 1,322 to 1,323 functions and 186,400 to
186,656 code bytes: objdiff does not count the ten new AI strict matches whose
constant relocations use section-relative rather than retail symbol names.
Strict verification checks the referenced bytes; the two measures stay separate.

Next: API-object position/flags and its relation to the creature prefix, character
data extents, then the pickup and turret records; prove each with additional
consumers before expanding these views.

## Round 2 access ranking

The following counts are discovery ranks: number of functions in each retail
unit containing a direct load or store at the offset, excluding stack and SDA
bases. They are upper bounds for a particular struct because register provenance
was not tracked, and miss indexed or rebased accesses. The field evidence below
traces the relevant pointers before publishing a type.

| Unit | Direct offsets, descending function count |
| --- | --- |
| apiobject | `+0x78` and `+0x20C`: 4 each; `+0x80`, `+0x1F8`, `+0x1FC`, `+0x200`, `+0x204`, `+0x208`, `+0x210`: 3 each; `+0x218`: 2; `+0x7C`, `+0x90`, `+0x1EC`, `+0x1F0`: 1 each |
| pickups | `+0x39`, `+0x710`: 9 each; `+0x18`: 7; `+0x38`, `+0x122`: 6 each; `+0x1C`: 5; `+0x100`: 4; `+0x2C`, `+0x71C`: 3 each; `+0x734`: 1 |
| turret | `+0x6E`: 3; `+0x73`: 2; `+0x70`, `+0x74`, `+0xF04`: 1 each |

Character-data accesses were ranked by tracing the object `+0x64` load:
`+0x20` occurs throughout creature processing; `+0x04` is used in at least
six functions, and `+0x2C`, `+0x38`, `+0x40`, and `+0x1C` have the
specific consumers listed below. These are conservative counts.

## Round 2: API-object prefix

The GC collision routines `APIObjectCollisions` and `GameObjectForceApart2D` use the same
object view. `APIObjectCollisions` reads three floats at `+0x90`, `+0x94`, `+0x98`
for the collision separation, floats at `+0x1EC` and `+0x1F0` for its
radius/height calculation, and two 32-bit mask words each at `+0x1F8` and
`+0x200` (including the adjacent words). `GameObjectForceApart2D` reads the 32-bit
flags at `+0x20C` and reads/writes floats at `+0x78`, `+0x80`, `+0x210`
and `+0x218`; its typed C strictly matches 84/84 instructions. The middle
velocity word at `+0x7C` is read by `APIObjectCollision`. These facts add the sparse
`NUAPIOBJECT_s` fields; other bytes remain opaque.

`fn_800A3224` accesses character model and data at `+0x60` and `+0x64`,
`motionFlags` at `+0x208`, the float at `+0x1E8`, and flags at `+0x20C`
on the same creature pointer. Together with the matching offsets and the
collision consumers, this supports a shared prefix. The two types remain
separate views pending proof of the allocation and embedding relationship.
OpenSaga's similarly named fields lie at different offsets; GC accesses
control this layout.

### Character-data view

| Offset | Width | GC access evidence |
| --- | --- | --- |
| `0x04` | word flags | `DrawLocatorShadows` and `InitPlayerAI` load and mask it |
| `0x1C` | callback pointer | `fn_800AA92C` loads and calls it; strict match retained |
| `0x20` | pointer | `InitPlayerSabreLights` loads it and accesses the pointed-to data |
| `0x2C` | float | `UpdateLocatorShadows` and `NewPlayerCharacter` use `lfs` |
| `0x38` | float | `ResetPlayer` and `NewPlayerCharacter` use `lfs` |
| `0x40` | word flags | `InitPlayerAI` loads it and combines flag masks |

`NewPlayerCharacter` multiplies the character index by `0x48`, adds it to the
character-data array pointer, and stores the result at object `+0x64`
(`0x800A4224` and `0x800A4274`–`0x800A4280`). `AddCreature` repeats
that indexing and then dereferences the resulting `+0x20` pointer. This
establishes a GC array stride of `0x48`; the last four bytes stay opaque.
OpenSaga uses a `0x4C` record and its callback is at `0x20`, four bytes later
than GC, so those donor offsets do not transfer.

### Pickup records

`InitPickups` iterates six groups, loading pointers at `+0x71C` and
counts at `+0x734` from the pool and stepping each record by `0x40`. It
stores a float at record `+0x2C` and bytes at `+0x38` and `+0x39`;
`SetupPickupList` reads and writes words at `+0x18` and `+0x1C`.
The strictly matched `SetupPickupList` converts negative links to null and
nonnegative links from either record indices or byte offsets to addresses.
It also saves Y and clamps signed kinds above two when the first record
selects that kind family.
The group initialization `InitPickups` remains parked at 41/51: loop
register allocation and float-load placement differ. Its earlier 45-second
permuter run found no match. The next hypothesis is to preserve the loop
index in r11 and defer the float load until after the count check.

The matched `ResetAllPickupShadows` confirms record floats at `+0x04` (current Y),
`+0x20` (base Y) and `+0x24` (saved Y), and a signed kind byte at `+0x3E`.
Its height table has a `0x34`-byte stride. The comparison stores the computed
height for ordered values (`y <= height || y > height`); preserving its NaN
behavior is necessary for the strict match.

`fn_8013EF38` aligns pool `+0x184` to four bytes, checks the resulting end
against `+0x188`, and reserves `0x4000` plus `0x1000` bytes. It records the
buffer starts at `+0x714` and `+0x718` and clears the index at `+0x750`.
`NewPickupDebris` confirms the signed record halfword at `+0x36` and passes the
pool pointer at `+0x1B8` to the pickup effect helper. Both functions strictly
match; the full pool size remains unknown.

The matched `fn_8013E190` requires both `+0x39` and `+0x3C` record bytes
to be nonzero before collision testing. It filters the signed room ID at
`+0x36`, copies the position to `+0x0C` and unlinks the record through
`+0x18` and `+0x1C` on success. Its actor view has bounding vectors at
`+0x188` and `+0x194`; this view is separate from the pool.

`fn_8013E34C` strictly matches collection across the six groups and the
secondary buffer. Its definition table has a `0x34` stride, a word award at
`+0x1C`, flags at `+0x22`, and a float collision radius at `+0x30`. The
collection switch handles signed kinds 0–2, 4 and 5; the local actor and
definition views retain unknown fields.

`fn_8013E8F8` strictly matches the heart award: it increments the signed
held count at actor `+0x1085` only between zero and the unsigned total at
`+0x1084`, and bounds the owner heart counter at `+0x7D7`. The owner is
reached through actor `+0xEEC`; its floats at `+0x708` and `+0x730`
control the projected effect vector.

The strictly matched `fn_8013DF98` confirms the signed player byte at actor
`+0x284`, the owner award word at `+0x140`, and the definition-table signed
effect halfword at `+0x20`. The pool handles have a `0x10` stride from
`+0x774`. A permuter-generated temporary for the reloaded signed kind
resolved the last three register differences. The effect creation helper
returns a pointer, whose `+0x93` byte is set to five in mode 21.

The strictly matched loader `fn_8013D550` confirms the secondary record
pointer at pool `+0x714`, six group pointers at `+0x71C`, six counts at
`+0x734`, and the secondary count at `+0x74C`. It reads records at stride
`0x40`, reloads the data pointer after each reader call, and converts saved
link indices after loading. A permuter-generated minimum-version local
preserved the retail comparison against one. These remain local views.

A separate callback record has a float at `+0x100` and a signed halfword at
`+0x122`: `fn_8013F1B0` stores the float and `fn_8013F1DC` loads both.
Both consumers strictly match. Its full size is unknown. OpenSaga lookup found
no same-name hits and a pickup search did not establish an equivalent.

### Turret records

`fn_8014068C` aligns and clears an allocation of `0xF08` bytes and stores
the incoming word at `+0xF04`; its typed allocation consumer strictly matches.
`ResetTurrets` walks a separate record at stride `0x78`, copying halfwords
`+0x70` to `+0x6E` and bytes `+0x74` to `+0x73`; `HitTurret` loads and
modifies `+0x6E` as a halfword flag field and `+0x73` as a byte counter.
The relationship between this array and the allocated turret record remains
unconfirmed. OpenSaga lookup found no same-name hit and a turret search did not
establish an equivalent.

## Levels scene and spline views

[`levels.h`](../include/game/levels.h) types the object behind `lbl_80409410`
without renaming the global. These are sparse views, not complete object sizes.

| View / offset | Field | Retail consumer |
| --- | --- | --- |
| scene `0x198`, `0x19C` | 32-bit level and mode values | levels comparisons; pickups mode checks |
| scene `0x1A8`, `0x1AC` | opaque pointers | levels flag and nested-object accesses |
| scene `0x1C0` | scene handle | `RetakeDInit`, `RetakeEInit`: first argument to `NuSpecialFind` |
| scene `0x240`, `0x244` | area array and signed count | `fn_800C9490`: array stride `0x94` |
| scene `0x1974` | spline pointer | `GunganBAlwaysUpdate` family |
| spline `0x2`, `0x8` | signed point stride and point storage pointer | spline family: `lha`, `lwz`, then x/z reads at points and points + stride |
| area `0x60`, `0x64`, `0x70`, `0x74` | spline, centre vector, radius, opaque block | `fn_800C9490`: four-point centre and maximum distance; block passed to `fn_8000CBF4` |

`AveragePlayerPos` takes a vector output: it clears 12 bytes and uses `NuVecAdd`
and `NuVecScale`. Its second output remains opaque. Header types feed the
sweep's m2c context; strict matches of the consumers validate their code generation.

## Full layouts from lsw-decomp

[`include/lsw`](../include/lsw) holds the engine and game types of
[lsw-decomp](https://github.com/Byrgenwerth-Labs/lsw-decomp), the matching
decompilation of the PlayStation 2 version of this game (CC0), with the
GameCube layout of the members that differ. The functions that came with them
pass `verify_fn.py --strict-symbols`. A comment that begins with `guess:` marks
what no function proves. These headers name the same records as the sparse
views in `include/game`, so a unit uses one of the two for a given type.

`docs/symbol_donors/lsw_decomp_names.tsv` lists the functions that got their
names with this import, and the evidence of each.

`SmartTextEx` (0x8007B298) has a matching source there as well, but its
constants stand at 0x8019BC34..0x8019BC48, just before the `.rodata` range of
`auto/ai/aisys/aiscript`. It can go in when that split begins at 0x8019BC34.
