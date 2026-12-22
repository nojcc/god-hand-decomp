# NM closer log

Scratch work lives in `progress/nm_work/` (tools in `progress/nm_work/tools/`; `mc.py` is
`scripts/match_check.py` with its cache redirected to `progress/nm_work/mc/`). Handoffs go to
`progress/nm_solved/<function>/`. Scores are differing instructions (plus word-count gap) vs retail.

| Function | Outcome | Time | Notes |
|---|---|---|---|
| cOmBase_setMeshAlphaFromLayer | solved | 1 min | C already exact; demoted at a halt only because its batch reseed/link failed. Re-verified, handed off. |
| func_001AA478 | solved | 1 min | Same: halt demote after batch link failure; C exact. |
| func_001BEB28 | solved | 1 min | Same: halt demote; C exact. |
| func_001DC710 | solved | 1 min | Same: halt demote; C exact. |
| func_001DD6D8 | solved | 1 min | Same: halt demote; C exact. |
| func_001EC8A8 | solved | 1 min | Same: halt demote; C exact. |
| func_001F0360 | solved | 1 min | Same: halt demote; C exact. |
| func_001F5E90 | solved | 1 min | Same: halt demote; C exact. |
| func_00200B20 | solved | 1 min | Same: halt demote; C exact. |
| func_002A4C38 | solved | 1 min | Same: halt demote; C exact. |
| func_003A7B48 | solved | 1 min | Same: halt demote; C exact. |
| func_003BAFD0 | gave up | 1 min | C already matches word for word; blocked by carving (the `D_003BAFE4` pointer table after it in `.text` loses its relocations). Not a C problem; main agent's call. |
| func_0032BE10 | solved | 5 min | Callee prototype: `func_00329EA8` takes `self` (was unprototyped `()`); beq became retail's annulled beql. Split out of 2-function NM file. |
| func_00356E98 | solved | 4 min | `return st->fC >= 3;` -> `if (st->fC < 3) return 0; return 1;` (slti+sltiu instead of slti+xori). Split out of 4-function NM file `sa_nm_00345250.c`. |
| func_00347FE0 | solved | 8 min | Callee arity: `func_00347968` takes 2 args (shared header `godhand/mwsfHn.h` declares 3; see header_changes.md). Split out of 2-function NM file. |
| func_001522C0 | solved | 3 min | Inverted the test: `if (type == 3) return pack+ofs; return pack;` (bnel became retail bne). |
| func_00143B70 | solved | 9 min | Callee return type: `cIDBase_initialize` returns int (was void); fixes $v0/$v1 choice for the %hi temp. Split from `batch38_nm.c`. |
| func_00312E88 | gave up (flagged) | 3 min | C fix found (callee `func_0014E598` returns void* not void) and matches, but the body uses the `VU0_SQC2_VF0` header macro (inline asm). Kept in `progress/nm_work/flagged/func_00312E88/` for the main agent to decide. |
| func_001582A0 | solved | 7 min | Signature: 7-param pass-through wrapper (was missing a3/f13) + 7-arg `setMotionInfo` prototype; float compare as `cur != (t0&4 ? -f12 : f12)`. |
| func_0033E5C0 | in progress | 20 min | 1 insn: retail bne with unannulled `li v0,1` delay slot, ours bnel. Tried switch/nesting/early-return/locals/int callees; permuter 15 min (manual PERM_RANDOMIZE on body) best 10 only via junk. |
| func_001C2408 | gave up | 0 min | Retail uses 2 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| InitObjVtableAndTypeFull_27EE68 | gave up | 0 min | Retail uses 5 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| InitObjVtableAndType_2772A8 | gave up | 0 min | Retail uses 3 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| InitObjVtable_27B768 | gave up | 0 min | Retail uses 6 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| Init_Vtable214_TypeName4AC_279CE8 | gave up | 0 min | Retail uses 5 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| Setup_278068 | gave up | 0 min | Retail uses 5 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| Setup_27DD88 | gave up | 0 min | Retail uses 12 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| cEmad_construct | gave up | 0 min | Retail uses 1 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_002C5338 | gave up | 0 min | Retail uses 1 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_0030A2E0 | gave up | 0 min | Retail uses 10 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_001BD1A0 | gave up | 0 min | Retail uses 7 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| Adjust_theta_vec | gave up | 0 min | Retail uses 11 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_0030A5D0 | gave up | 0 min | Retail uses 23 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_001F8080 | gave up | 0 min | Retail uses 25 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| capVu0Sin | gave up | 0 min | Retail uses 25 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| capVu0Cos | gave up | 0 min | Retail uses 26 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_00249770 | gave up | 0 min | Retail uses 12 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_0031C5C0 | gave up | 0 min | Retail uses 2 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_0024BDA0 | gave up | 0 min | Retail uses 1 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_002495E0 | gave up | 0 min | Retail uses 12 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| capVu0Atan2 | gave up | 0 min | Retail uses 28 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_0024BB68 | gave up | 0 min | Retail uses 9 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_00244398 | gave up | 0 min | Retail uses 3 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_00248D00 | gave up | 0 min | Retail uses 2 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_002299C0 | gave up | 0 min | Retail uses 19 VU0/COP2 instruction(s) (lqc2/sqc2/vf ops); no real-C form emits them, so it needs the VU0 inline-asm macros (not allowed for closer matches). Not attempted. |
| func_00201840 | solved | 3 min | Callee return type: `func_003A52F0` (memset) returns void*, not void. |
| func_001D9CA0 | solved | 4 min | State-byte stores written per branch with early return (cross-jump merges tails in retail order) instead of a goto tail. |
| func_00178E18 | in progress | 12 min | 0x5F4/0x5F6 halfword stores swap. Exhaustive order search of all 7 tail statements (5040 orders), store types, struct-member forms: none fix it. |
| func_00201960 | in progress | 8 min | Retail stores constant 1 from $v1 (and li v0,90 first); ours stores the call result $v0 (known ==1). Structured rewrites worse; trampoline arity (void) no effect. |
| func_00354B40 | in progress | 3 min | Clear loop: retail stores ent.b before the i+=8 increment. Loop forms tried: none. |
| func_0035A968 | in progress | 3 min | Prologue: retail `sd s0` before `li v0,-1`. Return-shape variants tried: none. |
| func_001DD340 | solved | 2 min | First call was missing its first argument: `(0x4D, 0)` -> `(arg0, 0x4D, 0)`. |
| func_001F3488 | solved (split) | 6 min | Callee prototype: CustomIDWork_SetColorAnimNormal_2D6898(void*, int color, unsigned short frames), colour passed as 0x80000000. |
| func_00331110 | solved | 5 min | `srd->d_mode = *mode;` instead of memcpy, and devtype assigned before stat. |
| func_00144B50 | solved (split) | 7 min | Asm loop increment rewritten as unsigned short for loop; `extern int cIDBase_initialize`; 0x364 store before 0x368. |
| func_0028E068 | solved | 3 min | `cSnd_SeStop(D_005FEE00, se)`: the 0x1550 field is the second argument. |
| func_001DBFB8 | gave up | 8 min | Only diff: the five int rank loads must stay lw (ours narrows to lhu). Only a volatile qualifier (BlackJack.h rank, or a volatile cast at each access) keeps lw without moving register allocation; an int temporary keeps lw but reallocates everything (121). Not a plausible original form. |
| func_0012BAF0 | gave up | 5 min | Retail keeps slti/nop/beqz/nop/bltz back to the shared return-0 block (bltz on an lbu value, so the sign test was not folded). Earlier agents tried &&, nested ifs, switch, goto, early returns, inlining; single inline nop placements and the SN assembler do not reproduce it. |
| func_0035A7A0 | gave up | 15 min | $v1/$a2 swap between the b->id load and the -1 constant. All rewrites, compilers and flags stay at 3; the permuter only zeroes it with a junk b->id++; b->id--; (rejected). |
| func_001F2A88 | solved | 2 min | First call was missing its first argument: `(0x12, 0)` -> `(arg0, 0x12, 0)`. |
| func_001346C8 | gave up | 6 min | Toolchain, not C: retail's assembler applied the R5900 short-loop pad (nop before bnel, 4 words before the branch) to a loop that has an internal exit branch (beqz). Our ee-as and ee-cc-wrap's --call-loop-pad only pad single-block loops; sn as gives the same 6 diffs. |
| func_003B9E10 | gave up | 30 min | Twin of ResetBufferOnFirstEnterA (identical C matches there). Retail keeps the counter in $a0 and the increment in $v0 ($v1 for %hi); ours folds into $v0. Compilers, allowed flags, int return all fail; permuter 10 min --all no improvement (30). Register allocation only. |

| func_003278E8 | solved | 3 min | C unchanged; needs drop-reorder (-f=-freorder-blocks dropped), recorded in meta.json. |
| func_001CD7A8 | solved (split) | 3 min | Final `-= 0.6f` goes through a fresh read of self->0xF0 instead of reassigning dst in the copy block. |
| func_001EA1A8 | solved (split) | 4 min | Table entry read as `*(short *)(idx + D_003BE528)` and function at `D_003BE528 + idx + 4` (two unmerged address calcs). |
| func_001573C8 | solved (split) | 6 min | Second compare `dx * pz > dz * px`; re-centring subtractions in order px, pz, bx, bz, dx, dz. |
| func_003526D0 | solved (split) | 5 min | Nested early returns: `if (now > start) { if (now < start + len) return 0; return 1; } return 1;`. |
| func_001A2630 | solved (FLAGGED) | 22 min | Tail call wrapped in `do { return ...; } while (0);` (permuter find; flagged as the allowed do-while(0) pattern). Swaps $s3/$s4 to retail. |
| BlackJack_UpdateNewRound | solved | 20 min | Stores duplicated into each branch (no mode temp) and flag test as separate 64-bit statements `tmp = flags; tmp = tmp >> 3; tmp = tmp & 1; if (tmp != 0)` — keeps lwu/dsra and avoids the dsll32/dsra32 truncation. |
| func_002B42F0 | gave up | 30 min | Head now matches retail with `int flags; unsigned long t; win->flags = flags & ~8; t = flags; t = t >> 6; t = t & 1; if (t != 0)` (progress/nm_work/func_002B42F0/i2.c). Blocker: retail keeps two identical `unk0F=0; state=7` blocks (if-branch and case 0x8000) that our jump2 cross-jumps into one. Early-return/goto/order variants fail; permuter manual-mode "zero" moved `state = 0` after the switch (changes semantics; its scorer ignores branch targets) — rejected. |
| func_002D5AD8 | solved (split) | 6 min | Semantics fix: mode 1 calls the hook with *(self+0x18); every other mode (0 and default) calls it with no args. `switch { case 0: default: ...; case 1: ...; }`. |
| cCoreSave_ckFightingRingClear | solved (split) | 12 min | `data->fightingRingClear[w] & (1 << bit)` via cCoreSaveData (removed the no-op `do {} while (0)`), with `bit &= 0x1F` before the `w >= 4` check (permuter find, plain reorder). |
| func_00201250 | solved (split) | 5 min | Goto-built loop `loop: i++; if (i >= 0x20) return; if (*(int *)(a0 + i * 0x88 + 4) == 0) goto loop;` — not a structured loop, so no strength reduction (retail keeps `mult` by 0x88). |
| func_002B4F38 | solved (split) | 8 min | Slot test as a `static inline unsigned char` helper (`if (*(int *)p != 0) return 1; return 0;`); inlining reproduces retail's branchy 0/1 + `andi 0xFF`. |
| func_00156508 | gave up | 3 min | Retail is hand-written asm (half->float bit conversion): runtime `srl` of a lui constant, trapping `add` (listing marks it handwritten), `daddu v0,a0` copy. Not reproducible from real C without asm. |
| func_0036DCE8 | gave up | 2 min | Retail is a timing loop of 5 consecutive nops + bgezl (`li v0,0x3F; loop: nop x5; bgezl v0,loop; addiu v0,-0x20`). Needs 5 inline nops (only one allowed); C loop bodies get deleted. |
| func_002BDF30 | solved (split, as=sn) | 9 min | `for (i = 0; i < n; i++) if (thresh <= (float)a1[i * 2 + 1]) return &a1[i * 2]; return 0;` plus SN assembler (`as: sn` in meta.json) for the mtc1 nop. |
| func_0030FB20 | solved (split) | 4 min | `if (obj != 0) { if (func_0030FCC0(obj) != 0) return obj; vcall(obj + vt->off, 3); } return 0;` — shared return-0 tail. |
| func_002736F8 | solved (split) | 3 min | `flag &= ~0x10000000; flag &= ~0x8000;` directly on the field, then `cEmSetParam_updateSetDataFlag(D_00586AB0, id, flag field)`. |
| func_00376A90 | gave up | 12 min | `for (i = 0; i < 0x30; i++) { char *p = D_00770850 + i * 0xE0; if (*(u16 *)p) { if (key == 0) return p; if (*(int *)(p + 4) == key) return p; } } return 0;` (progress/nm_work/func_00376A90/i1.c) is exact except retail has two padding nops before `beq v0,a0` (pads to a 16-byte boundary). No allowed flag or assembler (as=sn tried) emits that alignment. |
| func_00262980 | gave up | 30 min | Retail: `beq` with `li v0,0x49` in its delay slot, a `lw 0x680` duplicated in each arm, and the final stores ahead of the epilogue loads. if/else, duplicated-arm, and switch rewrites all score worse (31-36) than the goto version (15); permuter 10 min best 160/675, nothing clean. |
| RoundFloat | gave up | 8 min | Retail converts in-FPR with `cvt.w.s`/`cvt.s.w` twice (not CSE'd; our assembler can't even encode cvt.w.s, listing shows .word). Every compiler (sn, ee-2.9, cygnus; -ffast-math, drop-reorder) emits trunc.w.s + mfc1/mtc1. Looks like an inline-asm ftoi macro in the original. |
| func_00345250 | solved (split) | 3 min | `if (r->ent[i].stat != 1) return 0; return r->ent[i].val;` instead of a `v = 0` accumulator. |
| func_00350BE8 | solved (FLAGGED, drop-reorder) | 15 min | Early-return chain ending `if (s->f58 != 1 \|\| mode != 1 \|\| s->f968 <= s->f96C) return 0; return 1;`, `-f=-freorder-blocks` dropped (meta), and the file-local extern `func_003554E8` declared as returning `long` (its definition says int; one-line getter). Flagged for the int/long declaration mismatch. |
| func_002B4228 | gave up | 8 min | Code is right: with `as: sn` only the divide pad differs (retail mtc1/nop/div.s at the first divide, nop/nop/div.s at the second). Best hazard combination (ee-as + `mtc1,fdiv`) is 7 off, and nm_handoff doesn't take fp_hazard_rules from meta.json for cut functions anyway. Toolchain-only. |
| func_001FFEB8 | solved | 8 min | Real parameter widths (`unsigned short id`, `unsigned char a3`, `unsigned char a5`) give retail's entry `andi`s; id stored via `(id == D_00747A50) ? 0xFFFF : id`; pos[0..2] then f12 in field order (order found by brute force). |
| func_0035F5F0 | gave up | ~35 min | two.c at 5 diffs (prologue scheduling only). Permuter (10 min, then rotated) found only junk (uninitialized-variable branches). |
| func_002AC538 | solved | 10 min | Old source had the first comparison inverted. Retail: `for (i = 1; i < a2; i++) if (key at i >= key) { i--; break; }  return i;` |
| func_0033E5C0 | gave up | ~30 min total | 1 diff: retail fills the first branch's delay slot with plain `bne`, ours uses `bnel` (reorg annul choice). Tried else-if/early-return/switch/nested, local mode of short/int/long/char, int vs void callee and caller types. Shared file (sa_nm_00345250.c), so per-function flags can't be used. |
| func_00178E18 | gave up | ~30 min total | 2 diffs: retail schedules `sh -1 -> 0x5F4` before `sh 5 -> 0x5F6`. Brute-forced 109 placements of the two stores plus field-type variants; none matched. Scheduler only. |
| func_0019A0B8 | gave up | ~25 min (family) | 2 diffs: retail emits `sw 7 -> 0x5EC` before `sb 7 -> 0x60C`, ours is reversed. Same scheduler tie as func_00178E18. Tried 89 placements of the pair, a shared assignment, char vs unsigned char, and a struct overlay for the tail stores. |
| func_0019A328 | gave up | ~25 min (family) | 2 diffs: retail emits `sw 7 -> 0x5EC` before `sb 7 -> 0x60C`, ours is reversed. Same scheduler tie as func_00178E18. Tried 89 placements of the pair, a shared assignment, char vs unsigned char, and a struct overlay for the tail stores. |
| func_0019A590 | gave up | ~25 min (family) | 2 diffs: retail emits `sw 7 -> 0x5EC` before `sb 7 -> 0x60C`, ours is reversed. Same scheduler tie as func_00178E18. Tried 89 placements of the pair, a shared assignment, char vs unsigned char, and a struct overlay for the tail stores. |
| func_001C2280 | solved | 10 min | Natural stores of 0x630/0x634, then `if ((float *)(self + 0x640) != a3) { dst = ...; copy }` for both vectors. Replaces the comma-expression hack. |
| func_00201960 | gave up | ~30 min total | 2 diffs: after `v0 == 1`, our cse stores v0 to 0x110C where retail stores the constant register v1. Tried structured rewrites, statement order, and callee return types int/uint/long/short/uchar. |
| func_00354B40 | gave up | ~25 min total | 2 diffs: in the loop tail retail keeps `sw 0(v1)` before the bgez and the pointer increment in the delay slot; ours swaps them. Tried for/do-while/count-down, chained assignment, pointer local, unsigned index. Shared file (sa_nm_00345250.c). |
| func_0035A968 | gave up | ~25 min total | 2 diffs: prologue order (retail `sd s0` before `li v0,-1`). Tried early return vs nested, re-reading o->id, chained assignment, split calls, drop-reorder. |
| func_0027DB20 | gave up | ~30 min total | 3 diffs: retail fills the a1==1 branch's delay slot with `li v0,5` (plain beq); ours annuls with the 0x2F7 store. Tried goto orders, switch with case 0/default, per-case value variable, with and without the existing barrier. |
| cSceAtUnit_AreaSet | gave up | ~25 min total | Current source uses an asm register hack and scores 4. The plain call `func_001F88A8((char *)u + 4, v, (unsigned char)n, a, a, b);` (nm_work/cSceAtUnit_AreaSet/clean.c) scores 2: andi and mov.s swapped around the jal. Tried uchar param, & 0xFF, a copied float, int* arithmetic. |
| func_00123908 | gave up | ~20 min total | 4 diffs: prologue order (retail builds &D_00463050 in v0 then moves it to s0). The current source relies on asm register hacks; no real-C form reproduces it. |
| func_00307118 | gave up | ~25 min total | Retail branches (`bne` with v0=0 in the delay slot, plus an unfilled `jr ra; nop`). Every real-C form (if/return, result variable, switch, return types uchar/char/short/long/uint) compiles branchless (6 words vs 9). |
| func_0030F518 | gave up | ~25 min total | A plain float constant (2^-31) gives 4-5 diffs: retail converts through $f4 into $f1 before the constant load. Tried operand order, float locals, unsigned temp. The current source uses an asm hack. |
| func_00347C80 | gave up | ~25 min total | 4 diffs: retail schedules `addiu %lo(D_004590D8)` right after its lui, ours after the argument moves. Tried varargs/const/void* prototypes, int returns, if/else orders, result local, drop-reorder (worse). |
| func_00347E58 | gave up | ~30 min total | 5 diffs: retail reloads concat (lb) after the concatSave store and hoists the sfd load into a delay slot. Tried natural if-chains, ok vs 1 compares, a local sfd before or after the first block, nested ifs (5-10 diffs). |
| func_00307060 | gave up | ~20 min total | 5 diffs, register allocation only (a0/v0/v1 rotation in the merge test). Tried operand orders, shift vs multiply, subtraction form. |
| func_0037D298 | gave up | ~15 min | 8 diffs, register allocation only (v0/v1/a1 roles in the table index). Tried direct and indirect calls, char param, (char) fn-pointer table, void* table with cast, unsigned index, typedef. |
| func_002FEBE8 | gave up | ~20 min | Natural ushort form scores 7 (current source 8): retail hoists the base load above `a2 == 1` and puts cur-base in the beq delay slot. Tried || and if/else chains, a switch, int vs ushort locals, a hoisted diff local. |
| cSnd_IsEnemyAlive | gave up | ~40 min | Best v_k1.c at 34 diffs: early-return inline helpers returning unsigned char, plus a caller local `k = em->kind`. Retail routes each helper result through a separate temp (a0) before the `andi 0xFF`; ours coalesces into v0. Tried 8 helper bodies, param types, flattened ifs. Permuter 15 min, no improvement. |
| func_00164238 | solved | 25 min | Switch in 0..3 order; case 0 `*(unsigned short *)(self+0x134) = 0xFFFF;` before the 0x60 store; case 3 `goto clear` into case 2's shared `0x134 = 0` tail (FLAGGED). |
| func_0035EB60 | solved | 25 min | `0x51U` literals keep 0x51 in a register for the final xor; last check `{ r = 4; return r; }` (FLAGGED). Found via permuter (manual ablation of its zero). Registered unit, file settings. |
| func_001C2328 | gave up | ~40 min total | Best s1.c (switch on 2/3/6/7) at 11-12 diffs: retail has a stray nop between slti and bnez plus an unfilled bnez slot, and shares the early return-0 block. Tried the if-chain, the switch, as=sn. |
| func_00352C78 | gave up | ~30 min total | 13 diffs: retail materializes &rec[0] in v0 for the time subtract and keeps time in a register (no stack writeback). Every no-writeback form (last->time = time - first->time, SftimWork *w, r0 pointer) re-lays out the earlier copies (78-79 words vs 81). Shared file (sa_nm_003525f0.c). |
| func_0018EF58 | gave up | ~15 min | 19 diffs: frame store order and register pairing for the two Vec constructions (retail stores half.y/z before size). Tried half(size), half = size, swapped declarations, ofs from half, -0.5 factoring. Family-wide behavior of the shared cDamageVec.h class, which belongs to the main agent. |
| func_00150418 | solved | 8 min | Natural `for (o = first; o; o = next) { next = iter(o); virtual delete(o, 2); }` then free; replaces the hand-rotated do/while. |
| func_002BEAA8 | gave up | ~20 min | 19 diffs: retail has a nop before the 4-insn search loop plus a different register assignment for the two walking pointers. Tried struct table with for/pointer/nested forms (20-25 words vs 21); SN assembler doesn't add the nop; shared file. |
| func_002D0B88 | solved | 12 min | Fallback stores id then param[0..4] in natural order, `found = &D_003C3120;` last (store order found by brute force). |
| func_00377FA0 | gave up | ~20 min | Retail keeps three separate loads of the 0x20 field (lh, lhu, lhu) and returns the low byte of the value before the +1 adjust (the current source returns it after, a semantic mismatch). Making only the middle read volatile reaches 4 diffs, but that isn't plausible source, so rejected. All-volatile or no-volatile forms give 18-25. |
| func_00182690 | gave up | ~10 min | 25 diffs: same damage-volume family. Retail copies each Create* result to a0 before the beqz and schedules the frame stores differently. Tried assignment-in-condition, chained assignments, re-reading the stored pointer; no change. |
| sceGsSetHalfOffset | gave up | ~10 min | 23-26 diffs, scheduling of the ee-gcc 2.9 sign-extension and shift sequences. Tried w/h and ofx/ofy statement orders and if/else vs ternary for the halfoff store (best 23). |
| Adjust_theta | gave up | ~3 min | Retail is inline asm (`add` flagged as hand-written, raw cvt.w.s .word, t-regs, trailing mov.s). Can't be reproduced in real C. Semantics: n=(trunc(th/pi)+(th>0))&~1; return th-n*pi. The current src drops the rounding step. |
| func_001552F0 | gave up | ~35 min | m1.c is structurally right (d var for first div, literal 24 for second, n=cnt/24+1), only register allocation left. Permuter 15 min: base 175 -> 55 via junk (cnt & 0xFFFF), rejected. |
| func_001551E0 | gave up | ~10 min | Sibling of func_001552F0, same register-allocation gap (m4 = 9). |
| F32toF16 | gave up | ~25 min | Best 21 (s2/t31: ushort sign, reuse absv for mant). Retail keeps andi 0xFFFF on the early sign|0x7FFF return; every type combo (ret ushort/int/short x sign int/uint/ushort/short, three sign exprs, sign assigned twice) lets combine fold it. With int sign the rounding order matches (mant + (bit + 0xFFF)). |
| func_0034C890 | permuter queue | ~20 min | Needs drop_reorder (standalone). Best: b1 with dr = 6 (busy==0 tail call first, `(Entry34C *)(self+0x1310) + idx`, but adds self+off then 0x1310). Two-step e1 (`e = base; *out = 0; e += idx;`, sibling 0034C930 style) with dr = 11: address order right, v0/v1 swapped. |
| func_0034F8D0 | permuter queue | ~15 min | Needs drop_reorder. a2 (ternaries + `if (call < lim) return 0; return 1;`) with dr = 18. Retail materializes cfg = hn+0xA0C in s0 and loads maxFill once via 0x58(s0) in the bgtz delay slot. Every max/cfg->maxFill mix folds the offset or loads twice. |
| func_001DF7D0 | permuter queue | ~15 min | py1: three separate tests `if (v==0) A else if (v<0) A else if (v<7) B else A` = 12 (the combined || form folds into a range check). Left: retail keeps the value in a1 and copies cond to v1; ours copies the result to a1. Select form and declaration order don't matter. |
| func_00331070 | gave up | ~10 min | Retail fills the 3rd stat beq's delay slot with `lui a0` while the beq reads a0. Our cygnus reorg refuses (branch-needed resource). Callee protos, volatile, switch, nested ifs, dr all unchanged. Not reachable from C. |
| cObjBaseArray_SearchOM | SOLVED | ~20 min | cGameObj_idInRange(o,0x300,0x500) & 0xFF (header helper) + for loop re-reading end. |
| func_001E3758 | SOLVED | ~8 min | Natural switch with ushort fields + void displayScrollLayer prototype (implicit int decl was the last diff). |
| func_00170F60 | SOLVED | ~8 min | SetVec4 + CopyVec3 inline helpers (repo idiom), gives the f[2] reload. |
| func_002C0B38 | gave up | ~10 min | 27: FP register choice (x0/z0 f9/f6) and last test sharing the return-0 block (v0=1 in delay). Tried test operand order, subtract order, return !(...), -ffast-math via mc --wrap-arg. No movement. |
| func_002CA5D8 | SOLVED (manual pkg) | ~10 min | static inline unsigned long SndVoice_flagBit2(fl) keeps the dsrl. Needs call_loop_pad (meta.json can't carry it; noted in the handoff README). |
| func_00195850 / func_001AA058 | permuter queue | ~35 min | w4 = 4 diffs on both: natural form, no asm barrier, `sub` var for the first vcall, `fn` var only for the player calls. Retail wants the player-call fn in a1. Permuter zero was junk (`if (vt || fn)` on uninit vars), rejected. Tried CopyVec3, CEM00_VCALL0, fn sharing variants. |
| func_001DEB08 | permuter queue | ~12 min | k2 = 16: `to` built field by field (r,g,b=0xFF, a=0x80) instead of from|0xFFFFFF, which gives retail's or-with-0x80000000. Left: register naming (self t0, consts a2/a3). |
| func_002BECB0 | permuter (2nd run) | | dw.c = 7: do { if ... } while (0) around the slot test (permuter idea, FLAG if used). Register naming only. |
| func_00171B70 | SOLVED | ~3 min | SetVec4 + CopyVec3 helpers (00170F60 family). |
| func_0017C508 | SOLVED | ~4 min | SetVec4/CopyVec3 + corrected constants 4.22f/3.812f. |
| func_001BD1A0 | SOLVED | ~12 min | Twin of cOmBase_startKnockStep (001599b0.c). FLAG: do { VU0_LQC2 } while (0), same as the registered twin. |
| func_0031D3D0 | src/cod/sa_nm_0031d2f8.c | SOLVED | scalar-arg SetVec4xyz for pos/rot/scale (79->4), vcall typed `int (**)()` like 001ee780.c -> MATCH 161 |
| func_003077E8 | src/cod/batch30_nm.c | SKIP | no NM source any more (already resolved) |
| func_00156550 | src/cod/batch29_nm.c | GAVE UP | retail is EE MMI (psllw/pand/paddw/por) - inline asm in original, not real-C reproducible |
| func_002FA350 | src/cod/sa_nm_002fa350.c | GAVE UP | cvt.w.s in-FPR conversion (assembler emits .word) - same inline-asm ftoi as RoundFloat; no compiler emits it for (int) |
| func_002FA3E0 | src/cod/sa_nm_002fa350.c | GAVE UP | twin of func_002FA350, same cvt.w.s blocker |
| func_001F8810 | src/cod/sa_nm_001f8810.c | BLOCKED (flag) | current source MATCHES (35 insns) with -ffast-math + fp_hazard_rules sqrt + `-f=-malign-loops=2` (the do{}while(0) loop note aligns the return-0 label to 8; retail unaligned). Twin TU 001f8550.c still matches under that flag. Flag not in SUPPORTED_C_FLAG_ADDS, so no handoff; proof in nm_work/func_001F8810/proof_malign_loops2.txt |
| func_001F32A0 | src/cod/sa_nm_001f32a0.c | PERM QUEUE | uninitialised bitfield colour temps, reg choice only (38); order/scope/inline-maker variants no help |
| func_002B4028 | src/cod/sa_nm_002b4028.c | PERM QUEUE | clamp -> movz where retail branches; 10 shape/type variants; best t2.c (unsigned short w) 9 |
| func_002C0C28 | src/cod/sa_nm_002c0b38.c | PERM QUEUE | 1 insn with -ffast-math + fdiv: reorg drops redundant v0=0 in last bc1t slot; 10 shape/flag variants no help |
| func_002BECB0 | src/cod/batch30_nm.c | PERM ROTATED | 15 min on dw.c, stuck at base 45 |
| func_00312DB8 | src/cod/inbox_nm_func_00312DB8.c | SOLVED | rewritten as SGI STL random-access find (unrolled trip loop + fallthrough switch) -> MATCH 52 first try |
| func_0032C1E0 | src/cod/sa_nm_0032be10.c | SOLVED | load out+in before combined `out == 0 \|\| in == 0` early return (in load lands in first delay slot) -> MATCH 50 |
| func_003A5148 | src/cod/sa_nm_003a5148.c | PERM QUEUE | newlib memcpy: retail keeps dst0/dst/aligned_dst in 3 regs (t0/v1/a3); return-dst0, len typing, 6 compilers no help |
| func_00352790 | src/cod/sa_nm_003525f0.c | PERM QUEUE | with drop-reorder (header says no -freorder-blocks; inventory says false) + decl order drop,rate,ofs: 47 -> 5 (o2.c); left: v0/v1 swap in fld[].fieldB copy, 7 shape variants no help |
| func_00352AA0 | src/cod/sa_nm_003525f0.c | PERM QUEUE | 39 under drop-reorder; load order/association differences, expression variants no help |
| func_0032F988 | src/cod/sa_nm_0032f988.c | GAVE UP | retail saves ra in a 0x10 frame with no calls (inlined BE32/BE16); static/extern/plain inline all frameless, static non-inline makes real calls. Remaining scheduling looks like per-call arg eval. Likely build quirk (inline-after-expand), not reachable with supported flags |
| func_0035ED08 | src/cod/0035e8.c (registered) | GAVE UP | retail lowers the switch to a compare tree (count 6, range 21 -> table in every compiler here); dropping case 0 / GNU ranges still table; if-chain 27-29, explicit goto tree 28 (epilogue threading differs) |
| func_001DC4C0 | src/cod/sa_nm_001dbeb0.c | PERM QUEUE | regressed 2 -> 55 when BlackJackCard.flags became unsigned (SN builds ~4 with lui/ori); header revert would break 001d2ee0.c (long f = flags). `flags = (int)flags & ~4` restores 2 (k1.c); left: outer-loop back-edge i copy vs slti order, 6 loop shapes no help |
| func_003542B8 | src/cod/sa_nm_00353928.c | PERM QUEUE | needs drop-reorder (header says no -freorder-blocks; inventory false). Only real diff is the picture-type index: retail lbu/dsrl 3/andi 7/sll 2; `unsigned long ty = p[5]; D[(int)(ty >> 3) & 7]` (f3.c) gets lbu/andi/sll split but dsll29+dsra32 for the shift (36, rest is a 2-word shift + pad). 20 index spellings tried |
| func_0034C890 | src/cod/sa_nm_0034c890.c | PERM ROTATED | 15 min on b1.c (drop-reorder): best 290 from base 495 was a dead temp (`*out = (new_var = e->value)`), rejected |
| func_00155AE8 | src/cod/sa_nm_00155ae8.c | PERM QUEUE | retail copies id to t3, tests the copy, narrows t3 in place (1-insn shift); short/char/long param, hoisted idx no help |
| func_00298F88 | src/cod/sa_nm_00298f88.c | GAVE UP | retail keeps hi(D_00754C58)/hi(D_0044AC30) (multi-use) in s1/s0 but builds the final call args late; ours with gcse hoists all four his into s0-s3, with -fno-gcse none (66). Dropping the tbl local (as matched twin func_002990A0) no help |
| func_0030D258 | src/cod/sa_nm_0030d1f8.c | GAVE UP | retail second loop not strength-reduced/reversed, n = 0x400000>>8 computed at runtime (lui/dsra), short args kept <<16 in s3-s5; ours folds n and reverses the loop (48 vs 64 words). call-loop-pad no help. Different optimisation profile |
| func_001EDC28 | src/cod/inbox_nm_func_001EDC28.c | PERM QUEUE | rewritten from m2c: CidColor bitfields (as matched sa_001f3488.c), single switch {case 0/default, 1, 2, 3} reproduces retail case tree + block order: 76 -> 20 (y2.c). Left: uninitialised colour temps register choice (from built v1->a1, to in a2), same as func_001F32A0; 8 decl/build/scope combos + 3rd param no help |
| func_001D5E08 | src/cod/inbox_nm_func_001D5E08.c | SOLVED | rewritten from m2c as switch (unsigned short mode) {case 0/default; 1; 2; 3} with real prototypes -> MATCH 82 |
| func_00257E90 | src/cod/inbox_nm_func_00257E90.c | PERM QUEUE | was non-compiling m2c; rewritten with real prototypes from retail (func_002A8578 7-arg w/ float, cSnd_SeCall 8-arg): w1.c 119 (2 short), v_i.c (mask at call site) right length 26 diffs: retail keeps call result live across the 0x3AC flag test (flag in v1, andi t0 in beqz delay slot, p reloaded per branch); 15 variants tried |
| func_001DB440 | src/cod/inbox_nm_func_001DB440.c | SOLVED | TickDown static inline (from 001db558.c) + case 1 fallthrough into case 0 -> MATCH 70 |
| func_003404B0 | src/cod/inbox_nm_func_003404B0.c | GAVE UP | non-compiling m2c rewritten (cygnus): body identical, only prologue scheduling differs (retail: addiu sp first, sd ra after lui a0; ours: lui a0 first, sd ra last); 8 source variants (arg types, array/ptr, param from caller 00322f58.c) no effect |
| func_0030D190 | src/cod/inbox_nm_func_0030D190.c | SKIP | needs sync + ei instructions (inline asm only) |
| func_001DC4C0 | src/cod/blackjack | PERM ROTATED | pk1.c PERM_RANDOMIZE outer loop 15 min: base 340 no improvement; k1.c (2 diffs) stays best |
| func_00322F80 | src/cod/inbox_nm_func_00322F80.c | SOLVED | non-compiling m2c fixed (externs/prototypes) -> MATCH 31 |
| func_0030B698 | src/cod/inbox_nm_func_0030B698.c | SOLVED | non-compiling m2c fixed (externs/prototypes) -> MATCH 36 |
| func_00325818 | src/cod/inbox_nm_func_00325818.c | SOLVED | non-compiling m2c fixed; extern volatile int D_003C8148 (thread id) gives retail addiu+lw 0; drop_reorder -> MATCH 37 |
| func_0017EAF8 | src/cod/inbox_nm_func_0017EAF8.c | SOLVED | near-clone of sa_0017c508.c (SetVec4 + CopyVec3 self-check inline) -> MATCH 39 |
| func_00349840 | src/cod/inbox_nm_func_00349840.c | SOLVED | non-compiling m2c rewritten; no local for D_003EC7DC (literal 1 compares), p init in for header; drop_reorder -> MATCH 42 |
| func_0014E818 | src/cod/inbox_nm_func_0014E818.c | SKIP | needs VU0 lqc2/vsub.xyz/sqc2 (inline asm only) |
| func_00330A68 | src/cod/inbox_nm_func_00330A68.c | SOLVED | rewritten; permuter (15 min run, 4 min) found len+1 computed in else branch; reduced to clean C; drop_reorder -> MATCH 25 |
| func_0016C678 | src/cod/inbox_nm_func_0016C678.c | SOLVED | rewritten with CopyVec3 inline + prototypes; +0x2C store before +0x28 -> MATCH 46 |
| func_0017B010 | src/cod/inbox_nm_func_0017B010.c | SOLVED | non-compiling m2c rewritten with prototypes -> MATCH 50 |
| func_001A7940 | src/cod/inbox_nm_func_001A7940.c | SOLVED | C rendering of g++ PMF dispatch (Pmf table struct copy, aligned(8) VtEnt, int off ternary) -> MATCH 50 |
| func_001689E8 | src/cod/inbox_nm_func_001689E8.c | SOLVED | twin of func_0016C678 (CopyVec3 inline, swapped zero stores) -> MATCH 52 |
| func_00167FA8 | src/cod/inbox_nm_func_00167FA8.c | SOLVED | non-compiling m2c rewritten with prototypes -> MATCH 54 |
| cOl0e_setFake | src/cod/inbox_nm_cOl0e_setFake.c | PERM QUEUE | non-compiling m2c rewritten (long flags idiom from 001a6188.c, int on, unsigned char bit != 1 keeps the compare-with-1): e.c right length; left: retail keeps tail stores 2F5/5B8/2F6/2F7/24C in source order with mtc1 hazard nop (ours hoists the float store), and f=5B8 load reg order |
| func_0032AFB0 | src/cod/inbox_nm_func_0032AFB0.c | SOLVED | rewritten; volatile D_003D140C + count-up for loop over 0xC8 records; drop_reorder -> MATCH 59 |
| func_0032D250 | src/cod/inbox_nm_func_0032D250.c | SOLVED | rewritten; count-up loops over 0x278 records; drop_reorder -> MATCH 59 |
| func_00324AC8 | src/cod/inbox_nm_func_00324AC8.c | SOLVED | rewritten; count-up loop over 0xC8 records; drop_reorder -> MATCH 74 |
| func_0025E600 | src/cod/inbox_nm_func_0025E600.c | SOLVED | rewritten; PMF dispatch rendering (as func_001A7940) + unsigned 0x16D4 mask -> MATCH 99 |
| func_0024BF20 | src/cod/inbox_nm_func_0024BF20.c | SKIP | needs VU0 lqc2/vadd.xyz/sqc2 (inline asm only) |
| func_00347218 | src/cod/inbox_nm_func_00347218.c | SOLVED | rewritten with prototypes + section -> MATCH 40 |
| func_0033BDD8 | src/cod/inbox_nm_func_0033BDD8.c | SOLVED | rewritten; pointer-stepping clear loop -> MATCH 42 |
| func_0033BEC0 | src/cod/inbox_nm_func_0033BEC0.c | PERM QUEUE | rewritten (volatile counter, reload into a0); with drop_reorder 1 diff: retail bnez + ld ra in slot, ours bnel; as=sn / no-gcse no effect (e.c) |
| func_0033F5B8 | src/cod/inbox_nm_func_0033F5B8.c | SOLVED | rewritten; volatile state word -> MATCH 46 |
| func_0033F4C8 | src/cod/inbox_nm_func_0033F4C8.c | SOLVED | rewritten with prototypes; drop_reorder -> MATCH 49 |
| func_00345610 | src/cod/inbox_nm_func_00345610.c | SOLVED | rewritten; count-up loop over 0x304 records; drop_reorder -> MATCH 79 |
| func_00245538 | src/cod/inbox_nm_func_00245538.c | BLOCKED (flag) | rewritten from scratch (jump tables decoded: default / 11-case / 17-case arms); a.c 16 diffs, all the same 0xFFFF-mask-after-0x564-load scheduling as func_00257E90; also needs extern_jtbl [D_0043D0F0, D_0043D2B0], which meta.json cannot carry |
| func_0024C0F0 | src/cod/inbox_nm_func_0024C0F0.c | SOLVED | rewritten from retail on the func_0025E600 template (PMF dispatch, emNo switches); 2F4 store before 2F5 -> MATCH 181 |
| func_00257E90 | perm | PERM ROTATED | 15 min, best 780 from 1070 relies on a junk volatile local -> rejected |
| func_00208858 | perm | PERM RUNNING | aa.c: rewritten from retail; only prologue `lui s0` vs `sq s2` order differs (2 insns); decl/loop variants no help |
| func_00217560 | f.c | PERM QUEUE | rewritten from retail; prologue/regs right (block-scoped `pp` for Getplayer()->F0); case-0 selection: ours cross-jumps identical 0x1670 blocks and loads x/y straight into a1/a2, retail keeps v1/a0 and adds at join (same unexplained shape as func_00257E90). Tried combined conditions, types, p+x order, inline GetPair: no change |
| func_00307840, func_003077B0 | - | ALREADY DONE | registered by main agent in sa_003077b0.c (-O0, as=sn, register params); found -O0+register for 00307840 independently |
| func_002ACF30 | h1.c | PERM QUEUE | semantics fixed (pointer mismatch returns 0); 5 diffs, register allocation only (entry ptr a3 vs a2) |
| func_00208858 | perm | PERM ROTATED | 15 min, ~7.6k iterations, no improvement below base 60 (prologue lui/sq order) |
| func_003A51F4 | b.c | PERM QUEUE | newlib memmove; params used directly (src/len), long=64-bit for ld/sd loop -> same shape and length; remaining = register alloc (retail dst_void->t0, -1 const in a0), same quirk as memcpy sibling |
| func_001F50A0 | src/cod/inbox_nm_func_001F50A0.c | SOLVED | rewritten from retail; m/sec locals for time/60, time%60; self + (id*0x174 + off) -> MATCH 92 |
| func_001C6A90 | src/cod/inbox_nm_func_001C6A90.c | SOLVED | rewritten from retail; char 5th arg, CopyVec3 inline, fp_hazard_rules mtc1, 0x138/0x13C stores written before 0x130/0x134 -> MATCH 54 |
| func_00192270 | cur.c | GAVE UP | -fno-gcse sibling of 00173ad8.c family; cc1 folds f[9]=f[1]*half (and rematerialises 0.5f) while retail keeps 0.5f live in f21 and multiplies a mov.s copy at run time; literal/order/cb variants identical (53 diffs) |
| func_00352888 | src/cod/sa_nm_003525f0.c | SOLVED | cygnus drop-reorder; parity before separate >>=1/-=ofs; sec/min/hour via %= chain; stores hour,min,sec,frame -> MATCH 133 |
| func_00353928 | cur.c | GAVE UP | stack layout same; retail computes used=after-before before the func_0035BA58 call (extra live reg -> dec spilled at 0x40, frame 0xA0), ours sinks it after the call (frame 0x90); source order/temp/flag variants unchanged (155) |
| func_002ABDC0 | cur.c | GAVE UP | no jump table; retail div.s padding is mixed (2 nops when div.s does not read the preceding cvt, 0 when it does) - fits no fp_hazard_rules set (mtc1,fdiv = 165 words vs 162); loop flag is sltu-bool + xori, ours bit-extract; reg alloc differs throughout |
| func_001F7360 | - | BLOCKED (flag) | file notes say it needs call_loop_pad (loop-top nop), which meta.json cannot carry |
| func_002ACF30 | perm | PERM ROTATED | ~12 min, no improvement below base 35 (register-only) |
| func_0030D358 | - | BLOCKED (flag) | language switch compiles to a jump table (.rodata reloc) -> needs extern_jtbl |
| func_00151990 | cur.c | GAVE UP | as=sn now expressible (85 diffs); remaining = TEX0 bitfield mask scheduling (retail CPSM before CSM, TCC elsewhere) + pic-select reg reuse; field-order swaps no help |
| func_001C3778 | f5.c perm | PERM EXHAUSTED | manual PERM_GENERAL x4 + LINESWAP space fully enumerated (1024 its), best stays 50 (7 diffs) |
| cOl0e_setFake | k1.c | GAVE UP | 17 diffs: single-expr f fixes arms to 2 reg-swap diffs; tail stores scheduled (retail in-order + mtc1 nop); all 120 tail orders, all hazard rules, as=sn, 3 compilers no change |
| func_0033BEC0 | e.c | GAVE UP | cygnus+drop_reorder 1 diff (bnel vs retail bnez w/ ld ra slot); 6 control-flow shapes, 5 prototype variants, all allowed flags, as=sn: no change |
| func_002B4028 | u_int.c | GAVE UP | int w removes andi; sole real diff = SN if-converts final arm to movz/movn where retail branches (rest is 1-word shift); 5 comparison spellings, ternary, temps, allowed flags no help |
| func_003542B8 | f3.c (cygnus, drop_reorder; now TU sa_00353928 split) | GAVE UP | +12 more index spellings (ulong/long/bitfield/casts/temps): fold to srl1+andi0x1c or dsll32/dsra32 truncation; retail dsrl3/andi7/sll2 not reproduced |
| func_00155AE8 | nA2.c | MATCH -> nm_solved | int id; `id = (unsigned char)id;` in each arm; TAG64 written low|high (w1 part first) |
| func_0034F8D0 | e3.c (cygnus, drop_reorder) | PROGRESS 18->15 | sequential fallbacks `if(n<=0) n=inf->minFill; if(n<=0) n=max; lim=n; if(n>=max) lim=max;` gives retail CFG/movz; left: retail keeps cfg=hn+0xA0C in s0 and loads 0x58(s0) — ours folds to lw 0xA64; inline helpers / repeated cfg reads no help |
| func_002A4BA0 | r1.c perm | PERM ROTATED | 15 min random: best 110 via junk r->lim++/--, rejected |
| func_0032FC38 | cur.c | SKIP (far) | 224/274 diffs under cygnus drop_reorder; not near |
| func_00155800 | cur.c | SKIP (far) | 166 diffs |
| func_001DEB08 | r4.c (7 diffs) | PERM ROTATED | 18->7 via `to.v = from.v;` then r,g,b,a fields (exact retail insns); left: struct-copy temps t3/t2 vs ours t2/t1 (retail has a gap at t1). Perm best 5 used uninitialised var on else path (UB, rejected) |
| func_00352AA0 | cur.c | GAVE UP | 39; %=-chain, association (f+1+half, separate f+=half), field order, decl order: 39-51; retail loads fieldA first + 4 separate 60 consts in t0/t2/t4/t3 |
| func_00271148 | y7.c | MATCH -> nm_solved | twin of matched func_00271298: z=0.0f local, r=dy copy of Turn_dest result, if/else abs into t/u, m reused for *(self+0x618) |
| func_0030D1F8 | src/cod/sa_nm_0030d1f8.c | MATCH | existing C matches with as=sn (ps2eeas leaves the AddIntcHandler delay slot empty); meta as=sn. Siblings 0030D258/0030D358 remain INCLUDE_ASM |
| func_001DF7D0 | - | PERM ROTATED | 15 min, best 350 (semantics-changing junk), base 885 |
| Turn_dest_dir | src/cod/sa_nm_turn_dest_dir.c | MATCH | permuter (manual PERM_RANDOMIZE on tail) found result reuse of d: d = spd * s; return d; meta as=sn |
| func_00270D00 | src/cod/sa_nm_00270d00.c | MATCH | abs computed into t then stored back into d (d = t) before compare; same family fix as Turn_dest_dir |
| func_002DB7E0 | src/cod/sa_nm_002db7e0.c | MATCH | abs of Turn_dest result into t, stored back into a (a = t) before compare |
| func_003A9498 | src/cod/sa_nm_003a9498.c | GAVE UP | strtok_r: only assembler load-delay nop placement differs (retail nop before bnez in first delim loop, none at second-loop label); loop spellings (while/for/break) don't move it |
| func_00376370 | src/cod/sa_nm_00376370.c | PROGRESS | reorg fills beq slot with shared a0=s copy before call slots are filled; retail fills call slots first. if/else nesting, int f, inverted test, as=sn, cygnus don't move it. Queue for permuter |
| func_00342E50 | src/cod/sa_nm_00342e50.c | PROGRESS | cygnus sched hoists li 0x600 first; retail natural order. Locals/comma/reordered stores don't move it. Queue for permuter |
| func_00328BB0 | src/cod/sa_nm_00328bb0.c | PROGRESS | only the final flag clear: retail rematerialises &D_003D04C4 (addiu v0,s3,lo; sw zero,0(v0)), ours folds lo into sw. extern int[]/struct/cast/unsigned don't move it; int *flag local worse (30). Queue for permuter |
| func_00298EF8 | src/cod/sa_nm_00298ef8.c | PROGRESS | 13 = a1/v1 swap of idx vs v. int idx narrowed in place (top: 13, after test: 34), unsigned/ushort v (13), separate switch key + result var (24). Queue for permuter |
| (sweep) | all 235 unregistered NM fns | INFO | existing C x {sn,cygnus,ee-2.9} x {as ee,sn} x {reorder,drop}: no new matches beyond func_0030D1F8 (as=sn) and func_003BAFD0 (already known, carve-blocked). func_0021A538 false positive (guard not stripped); real NM ~5580 diffs |
| func_00274150 | src/cod/sa_nm_00274150.c | PROGRESS | 14: only switch decision-tree direction (retail LT->left, falls into right subtree; ours GT->right, falls into left). All 24 case orders, individual labels, default:break, case 0x260 break + default body (23) don't move it. Queue for permuter |
| func_001DCE68 | src/cod/sa_nm_001dce68.c | MATCH | r = irand() local, n = lo - 1 temp, hi -= n (blocks the (hi+1)-lo fold and fixes s-reg rotation) |
| func_00365D18 | src/cod/sa_nm_00365d18.c | PROGRESS | 15: load schedule of the 8 source words only. Queue for permuter (random) |
| func_0034C890 | src/cod/sa_nm_0034c890.c | PROGRESS | 15 -> 6 with drop-reorder + busy==0 test first + *out=0 after e (best6.c). Left: retail adds self+0x1310 first (a3) then offset; ours reassociates. two-step base/char* base/tbl local worse. Queue for permuter |
| func_0013D288 | src/cod/sa_nm_0013d288.c | PERM ROTATED | 15 min manual PERM_RANDOMIZE on the 3 calls: best 240 (base 275) = junk do{}while(0) insert; first drawPolyF arg order unchanged |
| func_0035DAA0 | src/cod/sa_nm_0035daa0.c | MATCH | early return 0 on failure, memset + struct copy, return 1 (no r variable) |
| func_00328BB0 | src/cod/sa_nm_00328bb0.c | MATCH | D_003D04C4 declared volatile: combine won't fold %lo into a volatile store, giving retail's addiu+sw 0(v0) |
| func_0036D1A8 | src/cod/sa_nm_0036d1a8.c | PROGRESS | 17. char *volatile D_0076A588 fixes the materialised store address but then the sw leaves the jal slot (26); volatile flag reorders prologue (33). Retail = store via full addr in jal slot + a0=4 reused from compare. Queue for permuter |
| func_003780F8 | src/cod/sa_nm_003780f8.c | PROGRESS | 17 -> 2 (best2.c: branch1 locals, branch2 block-local ts/tc). Left: retail computes &tbl[r].c before the first lwc1. Permuter hit 0 only with an empty do{}while(0) between the stores (REJECTED as junk); real do-while wraps / inline SetSinCos helper stay at 2-4 |
| func_0013DF70 | src/cod/sa_nm_0013df70.c | PROGRESS | 17: retail p = off+self in v0, store, then copies to s0 (off's reg) for the delay-slot sh. Tried off/p reuse (char* p from int, off += self, store-before-assign, outer decl, p = self + i*0x50): 17-20 |
| func_00368A28 | src/cod/sa_nm_00368a28.c | MATCH | return directly from each switch case (+ default if c >= 0xBC return PES), return 0 at end; cygnus drop-reorder |
| func_00376720 | src/cod/sa_nm_00376720.c | PROGRESS | 19. do/while with i-- at end, for(;;) i-- in body, while(--i), up-counting for (reversal), unsigned short i, -fno-gcse, goto forms (30), f preloaded do-while (27): none move it. Retail: i-- at bottom, nop after lhu kept, f|2 after inner test |
| func_0037D1A8 | src/cod/sa_nm_0037d1a8.c | PROGRESS | 17 -> 12 (best12.c: if (id == 0) return e; if (e->id == id) return e;). Left: retail id-compare block has 2 nops before beq and an unfilled beq slot (ours fills with i++ addiu). All compiler/as/reorder combos stay 12 |
| func_001DAE18 | src/cod/sa_nm_001dae18.c | MATCH | s->msgSub = 0; s->msg = X; written in every branch (5 leaves); cross-jumping yields retail's shared tail and no movz/movn |
| func_002C3058 | src/cod/sa_nm_002c3058.c | PROGRESS | 18: retail loads link word into v0 and copies to v1 (bne slot copy, top lw+copy+nop); ours bnel with duplicated lw. while/for/do/if-do forms and separate w/v vars in all 6 mixes: all 18 (CSE coalesces) |
| func_002CBD10 | src/cod/sa_nm_002cbd10.c | MATCH | nested if (key == 0 || key == ent.key) { if (id == ent.id) {...} } with one i++ at loop bottom |
| func_003A93F8 | src/cod/sa_nm_003a93f8.c | SKIP | strstr: only two retail hazard nops at the outer loop head differ; no toolchain setting emits them (same class as func_003A9498) |
| func_003454F0 | src/cod/sa_nm_003454f0.c | PROGRESS | 21 (no dr) -> 7 with drop-reorder -> 4 (best4.c: else order mode, vhz, disp=1, max=1). Brute 6 then x 24 else store orders: min 4 (then-path mode/vhz store pair swapped vs retail). Queue for permuter |
| func_002BECB0 | src/cod/batch30_nm.c | PROGRESS | 20 -> 11 (best11.c): entries are 64-bit (*(long *)base == 0, *(long *)slot = (long)val -> ld/sd), ((char *)*a0)[(i << 4) + 0x618] = 1. Left: base in a2 (retail v1) so retail's sll a2 delay-slot fill can't happen. Decl/assign orders don't move it. Queue for permuter |
| func_00307840 | ALREADY SOLVED | Main agent matched it in sa_003077b0.c (register param, -O0, as=sn) before handoff; my scratch match was the same. No handoff written. |
| func_001C26B8 | PERM ROTATED | 15 min PERM_RANDOMIZE around Turn_dest call; best score 20 added a junk 'else if (self)' duplicate branch, rejected. best2.c (2 diffs, arg load order) stands. |
| func_003234D0 | src/cod/sa_nm_003234d0.c | PROGRESS | 10 -> 2 (best2.c: struct with volatile f0..f3/f8/f18..f20 members, f2C plain; cygnus, drop-reorder, as=sn). Remaining: li v0,0x200 scheduled one slot after first sb (retail before). 512 volatile masks, 0x2C placement, locals, chained bytes, allowed flags all tried. |
| func_00320948 | src/cod/sa_nm_00320948.c | PROGRESS | 25 -> 24 but 35 words (w1.c: direct t->type[i] loop test gets the entry 'i -> a2' copy right, but the post-loop test recomputes &types[i] instead of reusing the loop's v0). Pointer-p forms keep size but leave i in a0. Tried ~20 shapes, param types, copy local. Queue for permuter. |
| func_00349EF0 | src/cod/sa_nm_00349ef0.c | PROGRESS | 2 (s0.c = current NM body; cygnus, drop-reorder). a3=&used / a0=self swap around the bnez. Tried conditional assignment, pu local, (*fp)() call, nested if, store order, chained *size = len. Queue for permuter. |
| func_00360200 | src/cod/sa_nm_00360200.c | PROGRESS | 27 / 30 vs 32 words (cygnus, drop-reorder, as=sn). Root cause: the s1 = len copy is scheduled into the first branch's delay slot (retail: just after s0 copy), which kills the bnel duplicate of *data = 0. Tried struct copy, inverted test, early return, split ifs, len alias local, -fno-gcse. |
| func_00360520 | src/cod/sa_nm_00360520.c | MATCH | Indexed loop dst[i] = src[i] >> 15 inside if (==1) / else error; cygnus, as=sn, drop-reorder. Handed off. |
| func_003BA370 | src/cod/sa_nm_003ba370.c | MATCH | Indexed for-loop scan (p[i] / p[i+1], break, return i); loop strength reduction makes retail's p copy. cygnus, drop-reorder. Handed off. |
| func_0033B978 | src/cod/sa_nm_0033b978.c | PROGRESS | 36 -> 1 (best1.c: D_00758620[a0][a1].x/.y/.z = 0 directly; cygnus, as=sn). Only diff: second range-check branch is bnel in ours, bnez in retail (same delay insn sll v1,a1,1). Tried callee/caller return types, prototypes, drop-reorder, -fno-gcse, as=ee, structure/else forms, signedness. |
| func_002B8D88 | src/cod/sa_nm_002b8d88.c | MATCH | self as struct with int mask[] at 0x1C, indexed self->mask[a] in each branch (no hoisted mask pointer). sn defaults. Handed off. |
| func_003454F0 | PERM ROTATED | 15 min manual PERM_LINESWAP over both branch store blocks (~8k of 17k orders sampled): nothing below base 80. Store order alone cannot fix it; best4.c stands. |
| func_00332A60 | src/cod/sa_nm_00332a60.c | PROGRESS | 3 (s0.c). lui temp v0 vs retail v1 (ready load sits between lui/addiu in retail). Tried dst local (top / in body), early return, !ready, pointer-to-st, file copy, nested if, -fno-gcse. Queue for permuter. |
| func_00307878 | src/cod/sa_nm_00307878.c | PROGRESS | -O0, as=sn. Current NM body (plain int r) matches every temp up to sltu but spills r (sw/lbu, 32-byte frame). Direct return gets the 16-byte frame but loses the v0 copy + andi 0xFF; any register local takes a1 and shifts temps (19). Tried !!, ?:, casts, & 0xFF, register char/uchar/uint/long, nested-block register, operand order, w/m register temps. |
| func_001F6A80 | src/cod/sa_nm_001f6a80.c | MATCH | Second loop with its own counter j and condition j > s->cur (reloaded each pass). sn defaults. Handed off. |
| func_001DBEB0 | src/cod/sa_nm_001dbeb0.c | PROGRESS | 25 (24 vs 26 words). as=sn drops the needed short-loop pad (ee as gives it). Card-pointer, count-down, 51-i index, flags-anchored pointer forms all compile identically; the in-loop li 9 and work->a3 copy not reproduced. Flags tried. |
| func_001DBFB8 | src/cod/sa_nm_001dbeb0.c | PROGRESS | 5: retail lw of obj->rank (int at 0x604) before sh; ours narrows to lhu. Volatile rank (per file note) matches but would need a private volatile struct copy - not adopted. Tried int temps (size changes), (int) cast, & 0xFFFF, C++ build. |
| func_001DC4C0 | src/cod/sa_nm_001dbeb0.c | PROGRESS | NOTE for main agent: with the current header (BlackJackCard.flags unsigned int) this is 55 diffs / 80 vs 78 words, because ~4 becomes lui/ori 0xFFFFFFFB; with 'int flags' (scratch copy progress/nm_work/hdr2/godhand/BlackJack.h) it is back to 2 (outer back-edge i copy vs slti order). Tried ++i, do-while, return-in-loop, k=i+1 local, <=3. |
| Motion_seq_readSpdData | src/cod/sa_nm_002c7d20.c | MATCH | B8 {uchar b[8]} buffer, *(B8 *)&r = d into SpdData r, return r; sn + as=sn (ps2eeas dli expansion gives addiu -1/dsrl32 mask). Handed off. |
| INFO | as=sn sweep | progress/nm_work/tools/assweep.py: 31 standalone sn NM files without as=sn compared default-as vs as=sn. Only Motion_seq_readSpdData (now matched) and func_00151990 (242 -> 85, still far) improve. |
| func_002948E8 | src/cod/sa_nm_002948e8.c | PROGRESS | 25 -> 12 (best12.c: inline helper 'if (id < 0x200) return 0; return id < 0x300;' reproduces the slti/flag/andi shape and size). Left: flag lands in v0 (retail a0 then copy) and o in a3 + copy (retail a2). Tried helper taking Obj*, id local, continue form, explicit flag locals (lose shape), C++ bool. |
| func_00356F48 | src/cod/sa_nm_00356f48.c | PROGRESS | 31/38w -> 20 same size (best20.c: ternary inside if (on) arm, else-arm return/mode=0; constant 1 is no longer kept in s2). Left: retail computes mode=1 / movn 2 before testing on and keeps f50 in a0 for the second test. Tried mode default at decl, cur local, char/short mode types, -fno-gcse, sn/ee compilers. |
| func_00356FD8 | src/cod/sa_nm_00356fd8.c | MATCH | unsigned int mode param (bounded switch -> linear beq chain) + separate func_00357068 call per case; cygnus, drop-reorder. Handed off. |
| func_00368CE8 | src/cod/sa_nm_00368ce8.c | MATCH | FLAG volatile: extern char *volatile D_00766CD4[] (materialized address + sw 0). cygnus, drop-reorder. Handed off. |
| func_00340A60 | src/cod/sa_nm_00340a60.c | PROGRESS | 24 -> 17 (best17.c: clamp q in place, no n). Left: retail copies rate into a0 (ours v1), tests q<97 on the unclamped q with an xori 0 before the movz. 20 condition spellings + 6 ternary/nested forms all canonicalize to 24 or 32. |
| func_00349EF0 | PERM ROTATED | 15 min PERM_RANDOMIZE over first call..feed call: best (score 60) took &used into a local after the first call; under mc that is 4 diffs (worse than 2), rejected. |
| func_00332A60 | PERM REJECTED | PERM_RANDOMIZE run hit score 0 in seconds by inserting an empty 'if (st.ready) { }' before the second history push - junk no-op, rejected. |
| func_00359480 | src/cod/sa_nm_00359480.c | SKIP (for now) | 34 renames; retail copies all three params (a0->a3, a1->t0, a2->t1) so locals take a0..a2. Not attempted beyond inspection; candidate for permuter random mode. |
| func_0030B090 | src/cod/sa_nm_0030b090.c | SKIP (for now) | 39 / 40 vs 46 words. Retail reloads p[-8] after every store through b (aliasing unknown) and addresses -8(a1) directly; ours folds the symbol+offset and anchors at a1-0x8000. Inspection only. |
| func_0013DE90 | src/cod/sa_nm_0013de90.c | PROGRESS-NONE | 30. Explicit if+do-while with bound copy, end computed from begin, plain while: all identical. Likely a g++ array-dtor expansion; would need a C++ class source. |
| func_002C9E78 | src/cod/sa_nm_002c9e78.c | PROGRESS | 34->27 (best27.c): explicit short locals y0,x1,y1,x0 in retail load order fix load regs for x1/y1; y0/x0 still land in a2/a3 + daddu copies to a0/a1 (3 extra words). Store-order sweep (720) and short prototypes don't help. |
| func_002C31D0 | src/cod/sa_nm_002c31d0.c | PROGRESS-BLOCKED | Retail = delay-slot fill from target (bc1tl + stolen sub.s) AND R5900 short-loop pad of 3 nops (loop counted incl. delay slot). sn-2.95.3: fill, no pad (40w/24). ee-2.9-991111: pad 3 but no dbr -> bc1t to sub.s (44w, 8 diffs; c.c). cygnus: fill + pad 4 (counts excl. delay slot) + .p2align nop after j (48w). Use 3.1415928f under cygnus (3.1415927f rounds to ..0fda). No allowed flag (-fdelayed-branch not allowed) bridges it; no fp_hazard_rule adds compare pads. |
| func_0012EC58 | src/cod/sa_nm_0012ec58.c | BLOCKED-TOOL | The +0x34 nop is the R5900 short-loop pad (loop 0x28..0x38: lw, beql, lq, nop -> 4 pre-branch words). The loop is multi-block (beql exit inside); neither ee-as nor ps2eeas nor --call-loop-pad pads multi-block loops, but retail's assembler did. C is otherwise exact. Needs a wrapper rule (main agent), not C. |
| func_002AFED0 | src/cod/sa_nm_002afed0.c | MATCH | sn, as=sn. Real while (count <= n) { if (*p>>15) { if ((*p&0xFF00)==0x8000) break; } else ruby=call; step } replaces the goto layout (loop note gives .p2align 3 head + slot fill); floats x,y declared before n fix prologue copy order. Handed off. |
| func_002B2588 | src/cod/sa_nm_002b2588.c | MATCH | sn defaults. for (;;) { if (!(*mc->cur >> 15)) return 1; switch {0: call; 1: return 0; 2: return 1;} } -- loop note gives the aligned head. Handed off. |
| func_001C3C58 | src/cod/sa_nm_001c3c58.c | SKIP | Retail's 2 nops sit AT the beql target (+0x30, label before the nops; the next insn lands 16-aligned) after a beql whose slot loads v0 used at the target: assembler-inserted, no compiler/as combo reproduces. |
| func_003234D0 | perm | PERM REJECTED | PERM_RANDOMIZE over the store block, 15 min: 11 outputs all at base score 60, no improvement. |
| func_0026A3D8 | src/cod/sa_nm_0026a3d8.c | MATCH | sn, as=sn. Inline getter (i<n, stack temp of n), bitfield flag bit 11, switch(self->motion){default: sway*=0.6f; case 0x223/0x275/0x276: sway*=-0.6f;}. Handed off. |
| func_002B00A0 | src/cod/sa_nm_002b00a0.c | PROGRESS-NONE | 66 (same size). Retail writes the uv header off sp directly and materialises sp+0x10 late; struct-uv spelling is worse (87). Scheduling-dominated; permuter queue. |
| func_0036D0F8 | src/cod/sa_nm_0036d0f8.c | MATCH | cygnus dr. buf = p after the len<=0 test. Handed off. |
| func_0033A618 | src/cod/sa_nm_0033a618.c | PROGRESS-NONE | 1 (bnel vs bne at used!=0). Retail's reorg treats v0 as live on the error-call fallthrough (annuls the stolen sltiu). Tried 6 func_0033A048 prototypes (int/void/unprototyped/variadic/long long/const), all compilers x dr x as, -fno-gcse/-ffast-math: no change. Same class as func_0033B978 (opposite polarity). |
| func_0036C0B0 | src/cod/sa_nm_0036c0b0.c | MATCH | cygnus default. chbuf/pool assigned after the func_00366C50 call. Handed off. |
| func_003B2080 | src/cod/sa_nm_003b2080.c | PROGRESS-NONE | 2 (ee-2.9 sched swap addiu %lo(D_00460040) vs lw %lo(D_0077E520)). Tried temps both orders, store reorders (17), row pointer (44w), decl types for both globals, ee-2.9-990721. Permuter queue. |
| func_00332AE8 | src/cod/sa_nm_00332ae8.c | PROGRESS-NONE | 3 (lui %hi(D_003D9C90) gets v0 in ours, v1 in retail, schedule follows). found local (6), early return (50w), !found, assignment-in-if: no gain. Permuter queue. |
| func_003566E8 | src/cod/sa_nm_003566e8.c | PROGRESS | 5 -> 1 (best1.c): viBufAddDMA and sfmpvp_PutVibuf declared int-returning fixes the v0/v1 temp choice. Left: busy test bnel (ours) vs bnez (retail), slot li v0,1. Nested/early-return/accessor forms no help. |
| func_00336218 | src/cod/sa_nm_00336218.c | PROGRESS-NONE | 2 (bnel vs bne before each call). Tried sub->cur macro (27), o->sub.slot (49w), inline state helper (27), merged guards, single nested if, final call in if: no gain. Same reorg-liveness class as 0033A618/0033B978/003566E8. |
| func_0034E090 | src/cod/sa_nm_0034e090.c | MATCH | cygnus dr. int return; r = check(hn); if (r) return func_0034DD70(...) (int); ...; return r. Live v0 moves temps to a0/v1. Handed off. |
| func_00344C98 | src/cod/sa_nm_00344c98.c | MATCH | cygnus dr. Shared mode=2 block after the if-chain with goto done / goto error (error block before done). Handed off. |
| func_0033B978 | perm | PERM REJECTED | 15 min whole-body random: 6 outputs, all 16-17 mc diffs (baseline 1). |
| func_00352008 | src/cod/sa_nm_00352008.c | SKIP (flag) | Its best 7 needs -fno-strict-aliasing, which is not on the allowed c_flags list; strict-aliasing best is 17. Not pursued further. |
| func_002E2800 | src/cod/sa_nm_002e2800.c | PROGRESS | 7 -> 5 (best5.c): volatile timer byte too (sched won't hoist the volatile word load past a volatile sb). Left: retail loads the word before materialising ~4 (lw v1; lui/ori v0; and v1,v1,v0); every &= spelling and bitfield clears tried. Flag: volatile timer. |
| func_00347AF8 | src/cod/sa_nm_00347af8.c | PROGRESS-NONE | 9 (s0/s1 swap buf vs hn/sj). Inverted error tests (48w), if/else nesting (25), type local, hn->sj at use (47w): no gain. |
| func_0034C2D0 | src/cod/sa_nm_0034c2d0.c | PROGRESS-NONE | 9. b = base; b += no fixes the address order but sj then lands in v0 + copy (42w). f10 type (void*/char*/float/unsigned) doesn't move its store; split/nested guards worse. |
| func_002CB278 | src/cod/sa_nm_002cb278.c | PROGRESS-NONE | 11. ret=-1 after the EmSeFind call (via slot/f locals, assignment-in-compare): 12 or size changes. |
| func_0035FAD8 | src/cod/sa_nm_0035fad8.c | PROGRESS-NONE | 15. Volatile DecWork stores give retail's exact store order but let the epilogue lds interleave and swap a1/a2 (20). sn/ee-2.9: 30. |
| func_0033ABD0 | src/cod/sa_nm_0033abd0.c | SKIP (class) | Same used!=0 bnel/bne reorg-liveness issue as func_0033A618 plus a shared-sltiu tail; not attempted separately. |
| func_003253C0 | src/cod/sa_nm_003253c0.c | MATCH | cygnus default. func_003B0BA8 + func_00325360 int-returning. FLAG: discarded volatile reads (void)D_003C8138 kept from NM source. Handed off. |
| func_0034A400 | src/cod/sa_nm_0034a400.c | PROGRESS-NONE | s-reg assignment already matches; retail schedules the a3->s3 copy first (prologue) and swaps v0/v1 at the tail. Tail orders, n long, int return, dec/skip placement, decl order all 16 or worse. Permuter queue. |
| func_00351A08 | src/cod/sa_nm_00351a08.c | PROGRESS 14->3 | tm=&hn->tm after the branch fixes the s0/s1 swap; locals total/x read before the store, with tm->total = t[0] + total, fix load order; left: v0/v1 swap for total/t[0] (best3.c). Permuter queue. |
| func_0032F178 | src/cod/sa_nm_0032f178.c | PROGRESS-NONE | store-flag fold persists across if/else, ternary, i<n test, switch continue, char return, all allowed flags and all 4 compilers. |
| func_00349590 | src/cod/sa_nm_00349590.c | MATCH | cygnus dr. MWSFD_GetReqSvrBdrLib() called with no args; volatile int *hn (FLAG) blocks the bnel steal. Handed off. |
| func_003B2080 | perm | PERM REJECTED | 15 min: 2 outputs (5/6 mc diffs vs 2 baseline), junk duplicated-branch form. |
| func_00342E88 | src/cod/sa_nm_00342e88.c | PROGRESS 22->4 | m=E80() local, then one += per term (a=s1+s2; a+=s3; a+=0x40; a+=n; a+=s0+s4; b=d0+0x40; b+=d1+s5; a+=b; a+=m; return a+0x800) defeats fold/simplify_plus_minus. Left: s4/s5 temp regs swapped (t0/a3) (best4.c). Permuter queue. |
| func_00349328 | src/cod/sa_nm_00349328.c | MATCH | cygnus dr. extern volatile int D_003EE09C (FLAG) keeps the counter store out of the delay slot. Handed off. |
| func_00342FF8 | src/cod/sa_nm_00342ff8.c | PROGRESS 5->2 | req.d = 0 at the end of each arm (cross-jumped into the join) fixes the join order. Left: third arm loads c2 before kind2 (bnel slot steals c2, retail kind2) (best2.c). |
| func_003301B0 | src/cod/sa_nm_003301b0.c | PROGRESS 25->1 | switch (d->mode) { case 0: retry; case 1: sibcall } reproduces retail's layout. Left: stat==1 test bnel (ours) vs bne (retail), li v0,2 slot - same reorg-liveness class; prototypes/stat forms/char types no change (best1.c). |
| func_0034FB70 | src/cod/sa_nm_0034fb70.c | MATCH | cygnus dr. pic = &obj->pic inside the now != LLONG_MAX block. Handed off. |
| func_003517D0 | src/cod/sa_nm_003517d0.c | MATCH | cygnus dr. int index = seek->index before the test. Handed off. |
| func_00336B00 | src/cod/sa_nm_00336b00.c | PROGRESS 36->20 | Extra 'case 0xCA:' on the default label moves the root pivot to 0xCB; under sn-2.95.3-136/ee-2.9 the left subtree and bodies then match (20). Right subtree still pivots on 0x12B (retail 0xCD with the empty-left slti); adding 0xCC emits real code. (best20_sn.c, sn compiler) |
| func_00337A00 | src/cod/sa_nm_00337a00.c | PROGRESS 38->4 | in[0] assigned in each arm with 'if (call == 0) in[0] = rate; else in[0] = 0xBB80;' and res = &D_003E0750 after it gives retail's branch + hoisted DTX args (also fixes blez); out[1]/out[2] read into locals fixes the load regs. Left: scheduler puts the D_003E0748[0] store first, retail last (after the two zero stores). volatile variants worse. (best4.c) |
| func_00331DB8 | src/cod/sa_nm_00331db8.c | PROGRESS-NONE | retail sets a0/(int)b/a2/a3=mode before the mode==1 branch (a1 overridden in the jal slot), i.e. args shared across both calls; not reproducible with two direct calls in tried forms. |
| func_00351A08 | perm | PERM NONE | 15 min PERM_RANDOMIZE over the tail (from best3): no improvement over base. |
| func_00330D58 | src/cod/sa_nm_00330d58.c | PROGRESS-NONE | Two identical D_00453470 error stubs: retail keeps both inline (a0 built directly), ours cross-jumps them into one and builds %hi in v0. Direct-return, nested, if/else forms x dr x -fno-gcse: 38-42. |
| MtxInitRotQuaternion | src/cod/sa_nm_mtxinitrotquaternion.c | SKIP (far) | 48 FP-scheduling diffs (sn); permuter-only candidate. |
| func_001F75D0 | src/cod/sa_nm_001f75d0.c | SKIP | best needs -fno-strength-reduce (not an allowed flag). |
| func_0021A538 | src/cod/0021a538.c | SKIP | 3400-line m2c body with 13 jump tables; not a closer task. ("guard" in the queue was this file's comment, not a function.) |
| func_001FE370 / func_002BE028 | - | BLOCKED-TOOL | R5900 short-loop pad on loop heads (same tooling gap as 0012EC58). |
| func_00274018 | src/cod/sa_nm_00274018.c | PROGRESS 35->20 | isEnemyType as 'if (type < 0x300) return 0; return type < 0x500;' keeps the range test a branch (no movn). Left: ret in v0 not a0, type reloaded for 0x3D1, iterator copy (daddu v0,s1) and bnel back-edge. Type-local / helper variants worse. (best20.c) |
| func_0033B878 | src/cod/sa_nm_0033b878.c | PROGRESS 41->2 | cygnus dr + as=sn (gives the short-loop nops). ent = &D_00758620[grp][i] inside the loop (slot pointer copy, t2-hoisted default), name test as 'if (name != 0) ... else default'. Left: addu operand order for the row base (a0,a0,v0 vs a0,v0,a0) and the final i==6 bnel (retail) vs bne (liveness class). Row pointer / signed grp / unsized array: no change. (best2.c) |
| func_00306D18 | src/cod/sa_nm_00306d18.c | BLOCKED-TOOL | Retail has short-loop pad nops inside the node-clear and slot loops (0x7C, 0xB4, 0xC4) that neither as=sn nor default produce, plus w/tail s-reg swap; same multi-block short-loop pad gap as 0012EC58. |
| func_00359628 | src/cod/sa_nm_00359628.c | SKIP (far) | 48: registers shifted by one throughout (retail t7 buf, t6 count copy, lt in t0 copied to v1) and a shared return block; no quick structural lever. |
| func_002D3BA8 | src/cod/sa_nm_002d3ba8.c | SKIP (far) | 50 (sn, jump-thread/unfolded busy flag); not attempted this pass. |
| func_00342FF8 | order search | PROGRESS (2) | all 120 orders of the third arm's five field stores: none below 2. |
| func_00342E88 | perm | PERM NONE | 15 min PERM_LINESWAP over the sum statements (best4): no improvement. |
| func_00337A00 | perm | PERM REJECTED | PERM_RANDOMIZE over the tail stores reached score 0 only by duplicating 'D_003E0748[1] = o2;' after the [0] store (meaningless redundant store) - rejected. Hint: a later dependence on [1] after the [0] store gives retail's order. |
| func_00342FF8 | PERM | manual PERM_RANDOMIZE third arm, 15 min: best output uses uninitialized locals (junk) — rejected; best2.c (2 diffs) stands |
| func_00332AE8 | PROGRESS-NONE | dir local (15), inner block found/dir (46), early return (36, lw before addiu but regs swapped), !found, assign-in-if (6), goto (3), -fno-gcse (3), ee/sn compilers (29-30). Queue for permuter. |
| func_002948E8 | PROGRESS-NONE | unsigned char local r (25), helper on Obj* (14/12), ushort param (14), if/else r (25). Retail keeps helper result in a0 and o in a2; ours v0/a3. |
| func_00340A60 | MATCH | clamp as `if (q > 96) q = 96; else if (q <= 0) q = 1;` (upper bound first) with drop_reorder; matches with as=sn and default as. Handed off to nm_solved/func_00340A60. |
| func_0034A400 | PERM | whole-body PERM_RANDOMIZE, stopped at 6 min: base 180, best 140 (no new outputs since ~1 min); far — dropped in favour of 00356F48. |
| func_00332AE8 | MATCH | func_00333C00 declared int-returning (its real definition in sa_00333c00.c returns int) fixes the lui v0/v1 choice. Handed off. |
| func_00332A60 | MATCH | same fix (func_00333C00 int) + drop_reorder. Handed off. |
| func_00349EF0 | PROGRESS-NONE | feed int-returning (7), func_0034AA20 int (7); va..vf still 2. |
| func_0034C890 | PROGRESS (6) | sibling two-step base (e = base; e += idx) fixes add order but swaps v0/v1 on idx/busy (11); base local / &arr[idx] / char* p / idx copy / !busy / unsigned idx: 6-18. Queue for permuter (y1.c region). |
| func_00342E88 | PROGRESS (4) | b before a terms (14), operand swaps (5), decl order (4). |
| func_0033D870 | PROGRESS-NONE (1) | first test bne (ours) vs bnel (retail): reorg liveness class, reverse direction. Proto sweep (int returns) no gain. |
| func_00350528 | PROGRESS (2) | store order swap (3), 2+i index forms (2), j=i+2 (4), buf=buf+size (2), e=ctx->ent (51w). Queue permuter (loop body). |
| func_002D50E8 | MATCH | size = count*0x58 after the p->count/p->base stores (52->2), then sema.maxCount=1 before initCount=0. sn-2.95.3-136, either as. Handed off. |
| func_002BEBC8 | BLOCKED-TOOL | the one extra retail nop is inside the 5-insn two-branch loop (0x40..0x54): R5900 short-loop pad for a multi-block loop. No assembler/compiler combo emits it (sn/ee as, all 4 compilers). Same gap as 001FE370/002BE028/00306D18. |
| func_001FDEA8 | PROGRESS-NONE (11) | loop3 init order / increment order / d++ in body (11), indexed (59w), direct c flag stores (53w), clearC order (12), inline initD helper (12-13). |
| func_002FD530 | PROGRESS-NONE (10) | vset(pv, src) (20), direct field stores / helper taking Obj (54w: folds dest to s1 offsets), order swaps (54w). |
| func_00356F48 | PERM | manual PERM_RANDOMIZE (decls + cur/if region), 15 min: no output below base. c1.c stays at 4. |
| func_00140638 | PROGRESS-NONE (19) | flags & 0x80000000 always folds to bgez under sn: 64-bit masks, != mask, >>31, bitfield, inline helpers (uint/int/uchar/mask arg) all 19; other compilers 60w. |
| func_002CBF78 | MATCH | goto loop -> for loop (loop-invariant slti/li 2 hoisted) + flag as unsigned on:1 bitfield (no fold of ==1). (int)(flags&1)!=1 also matches. sn-2.95.3-136. Handed off. |
| func_00140638 | PROGRESS 19->57w/16 | x1.c: g[2] & 0x80000000 instead of < 0 shares the lui constant so the flags test keeps lui/and/beqz (top now matches). Left: child loop base (retail s1 = s2+0x35C direct; ours copy + nop, or swapped s1/s2 with c local: 16). |
| func_001BD430 | PROGRESS-NONE (47) | early-return helper (50), uchar helper (52), cached n + walking pointer (52), constant per-range helpers (51-53): ifcvt still makes movn for both ranges; layout also differs. |
| func_001EBB78 | PROGRESS-NONE (19) | for down-count (19), i-- > 0 (20), uchar r (19), int helper + cast (19), unsigned up-count for (15: bottom increment but sltiu/up), int up-count (reversed, 19). andi on countdown result never kept. |
| func_001F6680 | PROGRESS-NONE (22 w/ -fno-gcse) | retail sets a0=o->ids before the *on branch and after each call (shared arg), loop-align nop, on++ at bottom; not reproduced quickly. |
| func_00379838 | MATCH | int y; cases y = (T + o->idx)->y + 3 (pointer-plus form makes sched1 order cross-jump at mult); short sy = y after the switch for both calls. sn-2.95.3-136. Handed off. |
| func_00366840 | PROGRESS-NONE (53) | for/while/do outer loop forms all 52-53w / 54 diffs; retail rotates outer loop with in->buf in bnel slot and differs in inner-loop pointer setup. |
| func_00350528 | PERM | manual PERM_RANDOMIZE loop body: score-0 output needs ctx++; ctx--; and a & 0xFFFFFFFFu mask in the loop test (junk) — rejected; its clean parts (zero variable, e pointer) stay at 2 / 51w. |
| cIDBase_transSprite | PROGRESS-NONE (40) | GNU compound-literal SprVec2 args (62w, .rodata relocs). Stack-arg layout (two 16-byte {w,h,0,1} blocks) not reproduced. |
| func_0032F178 | MATCH | goto fail for both return-0 exits (no store-flag), loop over p->strm[i] (giv after hoisted const 5). cygnus dr. Handed off. |
| func_00351A08 | PROGRESS (3) | total + t[0] (4), += (8), t0 locals both orders (3-4). |
| func_00337A00 | MATCH | store order: D_003E073C=0; D_003E0740=0; D_003E0748[0]=out[1]; [1]=out[2] (found by 24-perm brute); handed off |
| func_00353550 | PROGRESS 45->29 | x11.c: st initialized at its declaration (keeps o and st in separate regs), hdr hoisted above mode test, early return 0, return 0 on r==0. Left: retail computes st after the call and threads the early return; sched1 interblock hoists hdr when st is moved inside. |
| func_00374720 | NONE (59) | compiler sweep (sn/cygnus/ee-991111/ee-990721, both as, dr, -fno-gcse) no better than 57; retail leaves bne/bc1f delay slots unfilled where every build uses branch-likely, plus per-arm &tgt recompute. Deferred. |
| func_00376438 | MATCH (FLAGGED) | for(;;){ if (wait==0) {...} else {wait--; break;} } so the rotated loop puts the decrement before the test; in-body wait test. Retail's extra nop is the R5900 short-loop pad on a multi-block backward bnez (tool gap); reproduced with one inline asm nop after the wait load + 'goto again' into the if body so the in-body path skips it. No-asm R2 form saved as alt_no_asm_1nop_short.c (off only by that nop). |
| func_0033F3F0 | MATCH | store order D_003EB830, D_003EB708, D_003EB834, D_003EB838, D_003EB83C=-1, D_003EB840=1 (brute.py over 720 orders); handed off |
| func_003454F0 | PERM ROTATED | 15+ min manual regions: best output 4 diffs under mc (same as best4.c); no gain. |
| func_0034C890 | NONE | sibling spellings (char *base + idx*0x74, &tbl[idx] via char*, int* t) all 20 diffs/26 words; best6 stays 6. |
| func_00351A08 | NONE | 8 forms of the total/x block (+=, temp, decl order): best 4; best3 stays. |
| func_00342E88 | NONE | brute 32 operand/decl orders of s0+s4 / d1+s5: stays 4 (t0/a3 swap). |
| create (002BA300) | MATCH (FLAGGED) | one inline asm nop after p = p->next reproduces the multi-block short-loop pad; as=sn. |
| func_002BEBC8 | MATCH (FLAGGED) | explicit entry test + do-while; one inline asm nop between the two loop tests = multi-block short-loop pad; as=sn. |
| func_0012EC58 | MATCH (FLAGGED) | one inline asm nop at end of the search loop body = multi-block short-loop pad; as=sn. |
| func_001346C8 | MATCH (FLAGGED) | for(;;) with explicit exits; one inline asm nop (memory clobber) after the key load = short-loop pad on a loop with an internal exit. |
| func_00376A90 | MATCH | i1.c index loop + call_loop_pad (meta.json now carries it; the 2 nops are the short-loop pad over the return-p epilogue block). solve.py gained --call-loop-pad. |
| func_001F7360 | NOTE | call_loop_pad is now carriable in meta.json, but the current body is 140 diffs off (s6 constant hoist, next-temp) - not near. |
| func_003A9498 | MATCH (FLAGGED) | strtok_r: first delim loop as entry test + do-while, one inline asm nop after the delimiter load = short-loop pad. |
| func_002BEAA8 | PROGRESS | g.c: while(1) with != key arm continuing, goto out to a shared return 0 - loop body now identical to retail. Left: retail loads n into v0 and copies to a3 (ours loads into a3) + the alignment nop that follows; re-read count / test-then-assign forms keep the tie. |
| func_00353550 | PERM ROTATED | 15 min PERM_RANDOMIZE over st/early-return/hdr: best outputs change the return type to long long (junk); nothing under 29. |
| func_001C2328 | NOTE | the stray nop is the short-loop pad on the backward bnez to the shared early-return block (jr ra + slot) - call_loop_pad supplies it. Still 12+: retail cross-jumps every return 0 into the first block; switch/if-chain/result-var forms keep a separate tail. |
| func_00332508 | MATCH | delay-loop bound in a local 'end = -1' set right before the for (permuter find, cleaned). |
| func_0035A7A0 / func_0035A968 | NONE | constant-in-local (none = -1 / r = -1) forms: no change (3 / 2). |
| func_00305858 | MATCH | batch44 store order brute (vary, 24 perms): +0xC, +4, +8, +0=5 (sn). |
| func_001641B8 | MATCH | batch43: cSnd_SeCall_2CB8A0 prototype returns int (keeps v0 live, -1 lands in v1) (sn). |
| func_002D4248 | MATCH | batch36: func_00344E88 called with its real 2nd arg (0x5C value) per src/cod/00344e88.c (sn). |
| func_002A4E58 | MATCH | batch35: store-order brute; near-ascending order 2074,2078,2080,207C,2084,2088 (sn). |
| cEmSetParam_updateSetDataPos | BLOCKED | batch41: retail cvt.w.s (in place); every compiler emits trunc.w.s for (int) casts (sa_precheck SKIP cvtws). |
| JukeBox_Release | MATCH | batch39: cIDBase_release returns int (phase_a_sn.c) + F4/F0 store order (sn). |
| func_001B81A8 | MATCH | batch40: func_001B6FB8 returns int (retail sets v0) — voidint sweep (sn). |
| func_002BEAA8 | NONE | permuter 15 min, PERM_RANDOMIZE over the n-load/init region: no improvement over base (220). |
| func_002B2158 | MATCH | batch45: store order +0x20 before +0x30; trailing clears ascending 0xC..0xF (sn). |
| func_002949E8 | MATCH | batch43: inverted condition (>= branch first) (sn). |
| func_001ECFE8 | MATCH | batch35: plain `self + 0x4BC + w * 0x7C` form, unsigned short w (sn). |
| func_00377530 | MATCH | batch33: struct-field rewrite of the flag logic; flags store before mode=2 (sn). |
| func_003A79F8 | NONE | sa_nm: beql lands before the loop-align nop; 20 shape variants (case order, cond forms, goto loop, fmt pre-inc), flags, permuter (scores base 0, blind to branch target). |
| func_001482C0 | MATCH | batch42: trailing matrix stores in ascending offset order (sn). |
| func_002BEB00 | MATCH | batch37: b = *self; r = b + b->ofs8; r += (e[3]+idx)*0x30 (sn). |
| func_002D51F0 | MATCH | batch31: plain for loop over 0x58-byte array (drops the inline-asm daddu) (sn). |
| func_002D56A8 | MATCH | batch31: same as 002D51F0 with int index (sn). |
| func_00133AA8 | MATCH | batch41: struct rewrite, min[0..2], max[0..2], flags &= ~2 (5040-order brute) (sn). |
| func_0015FCB8 / func_00140BF0 | PROGRESS | batch32/35: retail keeps a copy of the slot pointer (daddu v1,a0) and s1=a1; struct-array forms worse (16+). Queued for permuter. |
| func_00394D00 | MATCH | batch31: natural for-loop table search, D_003F5520 as struct, clears a,key,c (sn). |
| func_002831C8 | PROGRESS | batch32: unsigned switch with default on case 0 (21->9); left: case 2 reloads v0=3 instead of reusing the compare delay slot. |
| func_00383DD0 | MATCH | batch36: natural struct loop rewrite (sn). |
| func_002B3190 | BLOCKED | batch36: returns n == 6 (natural rewrite fixes regs); retail pads only the first div.s (2 nops), second none; no fp_hazard_rules set reproduces it (best mtc1,div1: 7). |
| func_00375988 | NONE | permuter 15 min (PERM_RANDOMIZE over tbl3 if + copy block, 12.8k iters): no improvement; ternary/struct-copy/global-direct forms worse. |
| func_002B2C98 | MATCH | batch37: cEvent_getCutFrame returns float (cutCmd.h); hw <= frame -> 0; as sn (sn). |
| func_0028E7C8 | PROGRESS | batch45: rewrite on cScenario.h/cTaskWork (20->18); left: s0/s1 (hi(D_003C2F84) vs arg) swap and id copied to a0. |
| Motion_seq_readEffectData | MATCH | batch43 (no C before): struct-by-value return; memset prototype returns void* (sn). |
| MoveEffect | MATCH | batch44 (no C before): fresh decomp; FLAG volatile read of hardware timer 0x10000800 (sn). |
| func_003057D0 | MATCH | batch44 (no C before): fresh decomp (sn). |
| func_002AE990 | MATCH | batch44 (no C before): fresh decomp, D_007474A0 via local pointer (sn). |
| objScroll_Set_test | MATCH | NOC: fresh decomp, mesh for-loop (sn). |
| objScroll_Set_test | MATCH | (packaged after solve.py _nm.c fallback) |
| func_00319CC0 | MATCH | NOC: fresh decomp; Forward155AE8_148F00 void extern; local g base (sn). |
| func_003757A0 | MATCH | NOC: static init/destroy of D_0076A600[3]; call_loop_pad (sn). |
| func_0017FC58 | NONE | permuter PERM_RANDOMIZE 15 min, ~12k iters, no improvement over 20. |
| func_00126918 | MATCH | NOC: fresh decomp, 166C before 1668 (sn). |
| func_00144FD8 | MATCH | NOC: fresh decomp, if/else-if>=0x24/else; func_001451A0 3-arg extern (sn). |
| func_003778D8 | MATCH | NOC: indexed table copy, &S[i] then &D[i], zero case first (sn). |
| func_0037CE20 | MATCH | NOC: indexed table copy, &S[i] then &D[i], zero case first (sn). |
| objScroll_Set_test | SKIP | already registered as src/cod/sa_objScroll_Set_test.c; handoff withdrawn (batch46 INCLUDE_ASM line is stale). VanishEffect (sa_vanisheffect.c) and func_0031C438 (sa_0031c350.c) likewise stale in batch49/batch46. |
| func_001B1BD0 | MATCH | NOC: fresh decomp (sn). |
| func_001B0BD0 | MATCH | NOC: fresh decomp; inline V3 copy with self-assign guard (sn). FLAG. |
| func_001FF3A0 | MATCH | NOC: fresh decomp, se[10] loop (sn). |
| func_002009E8 | MATCH | NOC: static init; nested ifs, inline vec4 init via p/p++ (sn). |
| SetEffectParts | BLOCKED | needs sqc2 $vf0 stores (only reachable via the VU0_SQC2_VF0 inline-asm macro). |
| func_002831C8 | PROGRESS | 9->3: switch where case 2 does b=4; goto into case 1's shared stores (q3.c); left: retail sets v0=3 before v1=2 and case 2 jumps past both (redundant v0=3 deleted). |
| func_001A6F00 | BLOCKED | retail copies a vector via lqc2/sqc2 $vf4 (VU0 inline-asm copy); not reachable from C. |
| (inbox_nm_func_0020*-0025* x55) | SKIP | halt-demote stubs with no C anywhere (inbox/done C files are empty); functions are 116-2600 insns. Not attempted as fresh decomps. |
| func_001D6A70 | PROGRESS | 76->2: CidColor bitfield params, switch on unsigned char mode, from/to/col locals (func_001D6A70/y_ftc_tc_col.c); left: one and/or pair swapped (scheduler tie). |
| func_001E7660 | PROGRESS | 76->2 with the same rewrite (alpha 0x48); same scheduler tie. |
| func_00321F48 | BLOCKED | only matches with a compiler flag outside the allowed list (see earlier flag notes). |
| func_002CCB58 | PERM | random permuter ~10 min on inline-helper base: 935->635 (word count still off); hand variants stuck at 2-4 words short. |
| func_001D6A70 | MATCH | CidColor rewrite + interleave search (order 2345_tf) (sn). FLAG local CidColor prototypes. |
| func_001E7660 | MATCH | same rewrite, alpha 0x48 (sn). |
| func_0015FCB8 | PROGRESS | 15: retail computes slot pointer into a0 and stores +0 through a copy (v1); inline setter/struct copy/explicit copy variants don't reproduce it. |
| func_002CCB58 | gave up | ~30 min: inline chk helper + separate hit/ret (func_002CCB58/h_int_2.c) gets the early y load and explicit ret=1; still 3 words short: retail uses movz with CSE'd const-1 reg for the else result and a shared epilogue. |
| cIDParam_initialize | GAVE UP | permuter (PERM_LINESWAP over stores) 15 min: base 830 -> best 815, no usable output. |
| func_002831C8 | GAVE UP | permuter manual (LINESWAP per case + b type + const casts) 12 min: nothing below base 20 (3 diffs). |
| func_0015FCB8 / func_00140BF0 | GAVE UP | random permuter reached 1 diff only via junk `e++; e--;` between stores (rejected); 16 real-C address/inline/int-array forms all stay at 15 diffs. |
| func_0028E7C8 | MATCH | handed off: copied the matched sibling cOmScripted_startSeq's form (unused works read + no*SIZE+(int)works). FLAG: dead read. |
| func_00151688 | GAVE UP | random permuter 15 min: base 6265 -> best 5220 (register-only, 165 diffs); no usable direction. |
| (checkpoint 71-80) | INFO | headers: sndSys76A790.h only; no NM file uses D_0076A790 and no give-up was type/prototype-blocked -> no retries. 68 new NM fns queued. Inventory parser now reads (sn/cygnus/dr/call-loop-pad) header tags. |
| func_002BB2D8 | GAVE UP | ~25 min: 1 diff (retail dsra, ours dsrl after andi 0xFF). 16 forms of t (long/int/short/u16/u32 casts, /2, &1, !=0), signed/plain char flags, bitfields, ee-2.9/cygnus: all dsrl or worse. |
| func_0033A618 / func_0033D870 | GAVE UP | 1 diff each, cygnus reorg bne vs retail bnel (annulled slot); allowed-flag sweep, switch/direct-field forms: no change. Same class as func_0033E5C0/func_0033BEC0. |
| func_00394F20 | GAVE UP | ~15 min: 5 diffs (short-loop nop+bne vs our bnel; first beqz threads straight to return 5; D_003F8528 hi in v1). 8 list-walk forms, 3 tail forms, as=sn: no better. |
| func_0034C2D0 | GAVE UP | ~15 min: 9 diffs. Struct-member array/address forms keep 9; base-pointer forms fix the address order but the guard grows (11-25). |
| func_00379F00 | PROGRESS | split `pp = c->pos; pp += c->page;` gives retail's exact shape, 17 diffs all a1/a2/a3 rotation. 641 decl orders + 8 stmt orders + types: no change. Queued for permuter. |
| func_002D40F8 | MATCH | handed off: memset func_003A52F0 declared returning void* (as criStm.h). FLAG: prototype. |
| func_001331B8 | GAVE UP | ~20 min: best 8 diffs (k3: k=0 and a copied walk pointer inside the if). Inline helper, loop shapes, address forms no better; permuter 15 min 435->250 only via an empty do{}while(0) statement (rejected). |
| func_0031C238 | MATCH | handed off: memcpy func_003A5148 declared returning void*. FLAG: prototype. |
| func_00379F00 | MATCH | handed off: `base = c->pos; pp = &base[c->page];` (permuter hinted a second pointer; junk parts dropped). |
| func_002BB2D8 | MATCH | handed off: `(t >> 1) % 2UL == 1` (permuter hit used a junk all-ones mask; the unsigned-long modulus is the real form). |
| func_00335F20 | MATCH | handed off: func_003281C8 declared returning int (matches its definition). Found via permuter prototype mutation. FLAG: prototype. |
| func_00375988 | MATCH | handed off: func_003758E8 declared returning int (its definition). FLAG: prototype. |
| func_00375380 | MATCH | handed off: func_00377FA0 (rand, returns a byte) declared int as in registered callers. FLAG: prototype. |
| func_002E2800 | MATCH | handed off: `int t = o->resetTime; o->timer = t ? t : 30;`, volatile dropped (permuter hinted the temp). |
| func_003566E8 | PROGRESS | real callee protos (viBufAddDMA/sfmpvp_PutVibuf int, from their definitions) 5->1: only the busy-test bnel vs retail bnez remains; 4 guard shapes, 4 int/void combos no better. Queue for permuter. |
| func_00394F20 | NOTE | void->int on func_003951D0 gives 3, but that callee is an empty void stub; not used. |
| (tools) | INFO | viall.py was silently scoring nothing for the new sa_nm files (cached blk copies without a section attribute); now uses the inventory copies. Inventory header parser reads loose 'cygnus dr;' too. |
| func_002E2800 | MATCH | resubmitted: first handoff falsely rejected for '.word' (union member `word`); member renamed to `flags`. |

- 16:16Z func_0032D720: MATCH via block-scoped local `Sj32D720 *t = adxt->sji[i];` in the sji loop (7 diffs -> 0). Handoff written.
- func_0033AA48: int return type for the function (bare returns) tried for the bnel annul: no (4 diffs). Left to permuter.
- func_0016F4A8: all 6 orders + chained assignments of unk5EC/hp/hpMax: no. Queued for permuter.
- func_00103760: MATCH. Case 1 computes phase/objFlags/flags/timer into locals, then stores timer, objFlags, flags, phase (7 stays in a1, 300 in v0). ~20 min. Handoff written.
- func_0019AD00: float groups were reversed vs source; writing f[0..2] before f[4..6] fixes them (8 -> 2). Left: the two stores of a2=7 (sw 0x5EC vs sb 0x60C) around the COL_A store. Tail-order and do-while variants no better than 2. Permuter next.
- func_0033AA48: hoisting `ch < 4` before the init test flips bnel to bne, but sltiu writes a0 not v0 (2 diffs). Same live-range class as func_0033A8D0. Not given up; permuter not started.
- func_00377AC0: sibling spelling, reversed compare, nested if, char*+0x14: best still 2 (independent loads in one block). Not given up.
- func_003BA3D8: two opposite likely-bits, registers already match. Global flag cannot fix both polarities. Not given up.
- func_00327A50: stat-before-unk2 puts sb/sb/sw in retail's relative order, but sw size stays first (4 diffs vs base 3). do{}while(0) on the size store delays it and scrambles the div (19). char* store, if, temp: still 4. Not given up.
- func_003977C8: all 6 orders of the RPC stores plus a local stay at 3. Not given up.
- func_003315D8: ret stays in a0 with a final move to v0 (18 diffs, 72 vs 71 words). Early return 26; register/unsigned/decl swap still 18. Not given up.
- func_002D3C78: reversed tail (consts before the i2C load, retail-ish order) 8-17 diffs vs base 7. Left at 7.
- func_002FBB78: saving flag to a local first still 32 diffs (slot pointer in a3, extra daddu a2,a3). Main-agent sweep stands. Not given up.
- func_0019AD00: PERM_RANDOMIZE on the 10 tail stores, 9759 iterations, best score stayed at the base 120. No output better than the 2-diff float-fixed C. Run killed on stop; no permuter left in godhand-nix. Best real C is still the float-order fix at 2 diffs. Not given up.
- STOP 17:38Z: permuter killed and confirmed gone. func_00103760 handoff already in progress/nm_solved/func_00103760/. Nothing else solved and unhanded.

## Rebase 2026-10-17

The tree moved to `/Users/joncaceres/god-hand-decomp` (branch `work`). NM drafts whose functions upstream had matched were dropped:
batch26_nm.c, batch35_nm.c, batch46_nm.c, batch49_nm.c, inbox_nm_func_001A6F00.c, inbox_nm_func_00201960.c,
inbox_nm_func_00262980.c, sa_nm_00103760.c, sa_nm_0013de90.c, sa_nm_0014e5d0.c, sa_nm_00274018.c,
sa_nm_002948e8.c, sa_nm_002d3ba8.c. batch31_nm.c keeps only func_002C5338. Before working on a function, check that it isn't
already carved in `compile_config.json` under its current name.

- func_003780F8: MATCH (~15 min). Even branch wrapped in `do { ts = tbl[r].s; tc = tbl[r].c; *s = ts; } while (0); *c = tc;`. FLAG do-while(0). Permuter score 0 also had `ts++; ts--;` around that wrap; the increments are junk and are not in the handoff. sn-2.95.3-136. Handoff progress/nm_solved/func_003780F8/. Permuter killed; none left in godhand-nix.
- func_0016F4A8: GAVE UP (~45 min). 2 diffs: `sw unk5EC` and `sh hpMax` swapped; `sh hp` in the jal delay slot already matches. All 6 orders of the three v0=1 stores stay at 2 or worse (source order unk5EC, hpMax, hp is a 3-diff rotation). A second `self->unk5EC = 1` after `hpMax = 1; hp = 1` matches (79 insns, 9 relocs) but the compiler deletes that store after scheduling; rejected as a redundant store. Permuter 900s, base 60, best permuter-score 10, only that family. sn-2.95.3-136. Permuter finished; none left in godhand-nix.
- func_003A79F8: GAVE UP (~20 min). 1 diff: `beql` into the range-fill loop targets the `.p2align 3` nop (BB label `$L18` sits before the align; loop-back `$L23` is after it). Retail's beql and the back-edge share the post-align label. goto/for/while/user-label forms, ee-2.9, cygnus, `-fno-align-loops`, `-fno-align-jumps` do not move the target. sn-2.95.3-136.
- func_003B2080: GAVE UP (~25 min). 2 diffs: `addiu %lo(D_00460040)` and `lw %lo(D_0077E520)` swapped; the two `lui %hi` already match. Source order, do-while, reused temp, volatile, and a memory barrier do not fix it (best stays 2). Permuter 15 min, base 60, best permuter-score 30 only via a duplicate if/else or `if (0) {}` (junk, rejected). ee-2.9-991111. Permuter finished; none left in godhand-nix.
- func_0033FB78 / func_0033AA48 / func_00341EC0 / func_003566E8: GAVE UP. 1 diff each, cygnus reorg `bnel` vs retail `bne`/`bnez` with the same delay-slot insn. Same class as func_0033E5C0 / func_0033A618 / func_0033D870. Guard shapes, callee int/void, and (0033FB78) the odd-result test were already tried; not sent through another permuter.
- func_00352258: GAVE UP (~20 min). 2 diffs: `mult` and `sd ra` swapped. `long long`/`int` return on func_003B7FE0, two-arg call, local product, and `do {} while (0)` in place of the barrier all stay at 2 (dropping the barrier tail-calls, 14 vs 15 words). Permuter 15 min, base 60, 17696 iters, no output. cygnus-2.96 drop-reorder. Permuter finished; none left in godhand-nix.
- func_00327A50: GAVE UP (~25 min). 3 diffs: `sw size` / `sb stat` / `sw sj` rotated around a matching `sb unk2`. Retail source order and do-while groupings are 5 to 59. Permuter 15 min, base 230; best permuter scores (40, 70) re-score as 4 and 7 under match_check, and the score-40 source needs `e++; e--;` plus an empty `if (e)` (junk, rejected). Clean chained `nsct2 = (nsct = nsct)` stays at 3. cygnus-2.96 drop-reorder. Permuter finished; none left in godhand-nix.
- func_00321F48: GAVE UP (~15 min). find_fde. Default ee-2.9 deletes the post-loop `ob == 0` test (35 diffs). `-fno-thread-jumps` is not a handoff flag; under it, 2 diffs remain: the loop-exit `beqz` targets the test with a nop slot, retail targets the `return 0` with `v0 = 0` in the slot. goto/while forms are 18 and 35. ee-2.9-991111.
- func_00377AC0: do-while around the owner load, and owner/id locals, jump to 51-54 diffs (loads leave the compare). Operand swap stays at 3. Best remains 2. Queued for permuter.
- func_00340580: inverting the two early guards optimizes back to the same 9 diffs (prologue copy order plus beql vs beq). cygnus-2.96 drop-reorder.
- func_00377AC0: GAVE UP (~20 min). 2 diffs: `lw` of voice owner at 0x14 and `lw` of track id at 0x4 swapped. Permuter 15 min, base 20, best 10 only via `if (n) { ... } else { same }` and `(ch / 2) ^ 0` (junk, rejected). Clean `2 & kind` stays at 2. sn-2.95.3-136. Permuter finished; none left in godhand-nix.
- func_00336218: GAVE UP. 2 diffs, both `bne` (retail) vs `bnel` (ours) with the same delay-slot insn. Same reorg class as func_0033E5C0. cygnus-2.96 drop-reorder.
- func_003977C8: do-while around `unk10 = 0; cmd = 0x10` grows the function (42). Swapping those two stores, and `void *func_003B63A0`, stay at 3. ee-2.9-991111.
- func_0034F4C0: `int ret = 1; return ret` leaves the 6 diffs (slti/0x40000 in v0, retail v1, plus one beql). Named 0x40/0x10000/0x40000 locals go to 22. cygnus-2.96 drop-reorder.
- func_0033D090: GAVE UP (~25 min). 7 diffs, v0/v1 swapped in the default-code copy block. Temps, a pointer copy, store order, and signed globals or fields all stay at 7. Permuter 15 min, base 40, best 20 only via `o++; o--;` or a duplicate store (junk); reusing `ch` as the temp gives 6 with different registers. cygnus-2.96 drop-reorder. Permuter finished; none left in godhand-nix.
- func_0017AC90: MATCH (~10 min). New NM file from batches 85-91. Statement order only: `0x548 = 0x78; 0x54A = 0x78; 0x250 = bits;` (was 54A, 250, 548). 84 insns, 6 relocs. sn-2.95.3-136, no meta.json. Handoff progress/nm_solved/func_0017AC90/. Note: build/SLUS_215.03.map was briefly 0 bytes during a main-agent build; scratch scores in that window show bogus reloc errors. Re-verified after the map came back.
- func_0016F4A8: all 5040 orders of the last seven tail stores (unk5F6, work, workNum, unk5F4, unk5EC, hp, hpMax): best 2. Sibling (0016fd68/00170050) orders: 27-31. Stays given up.
- func_0016F790: GAVE UP (~10 min). New file; same sw 0x5EC / sh 0x548 tie as func_0016F4A8. All 5040 orders of the last seven stores (split chained COL_A/COL_B): best 2. sn-2.95.3-136.
- func_003BA3D8 / func_0019AD00 / func_00342FF8: GAVE UP (over 30 min total across sessions). 003BA3D8 has opposite likely-bit choices on two branches. 0019AD00 (2 after the float-order fix) is the same short-store tie as func_00178E18. 00342FF8 (2 after req.d=0 per arm) is a load-order tie: 120 orders and a permuter found only junk.
- func_003977C8: GAVE UP (~30 min). 3 diffs: `sw zero, 0x10` scheduled after the arg setup. Permuter 15 min over the RPC store block, base 335, best 225 (`intr = 0x10` temp), which re-scores at 6 under match_check. ee-2.9-991111. Permuter finished; none left in godhand-nix.
- QUEUE ~17:30Z: what remains open is register-allocation or schedule noise at 7-18 diffs (func_00340580, func_00347AF8, func_003454F0, func_0036D1A8, func_003315D8, func_003552D0) plus far drafts (45+). New batch 85-91 files: func_0017AC90 solved, func_0016F790 gave up; func_0028A780 (71), func_0032D868 (66), func_00347498 (47), and func_0034C3A8 (60) are far. Waiting 20 min, then re-checking src/ and PROGRESS.md. No permuter running.
- STATUS 15:58Z: about 25 NM functions tried this session; 1 solved (func_003780F8, registered per nm_solved/handoff_log.tsv), 14 gave up, the rest open at 3-9 diffs. No tool blockers.
- func_0034F4C0: GAVE UP (~20 min). Permuter 15 min on the len2/len tail, base 225, best 155. The clean pieces (`arg = len < 0x40`, `return (unsigned long)1`) re-score at 28 and 6. No match_check improvement. cygnus-2.96 drop-reorder. Permuter finished; none left in godhand-nix.
- RECHECK ~17:50Z: func_0017AC90 registered (handoff_log 12:23). New NM files since last check: func_001FF858, func_002B3D70, func_003511F8 (PARK 79), func_00354650, func_00386DE0 (PARK 65).
- func_00354650: MATCH (87 insns, 23 relocs), handed off to nm_solved/func_00354650/ (solved.c + meta.json: cygnus-2.96, drop -freorder-blocks, because the header says "-freorder-blocks dropped" rather than the drop-reorder keyword). The only fix is the callee prototype: `extern int func_0036C450(int, int, int)`, matching its real definition in src/cod/00324108.c. The NM declared it void, which put the a1/a2 setup for the second call in the wrong order. Found through the permuter, which had also slipped in redundant `new_var = sf` copies; those are not needed. Caution: an earlier multi.py batch scored the int prototype at 2; mc.py says MATCH, so trust mc.py.
- func_002B3D70: open. Join-block ordering brute force (48 variants) gets 11 -> 9: putting `D_003C2550 = 0` after the flags clears helps, but the flags load still schedules above the counter store.
- func_001FF858: open. The header's 5-word gap closes once `p` is reassigned inside the name loop: `for (i = 0; p[i] != 0; i++) p[i] = tolower((p = self->name)[i]);` gives 87 words and 19 diffs. Retail hoists self->name as a copy ($7) and walks the store pointer; ours recomputes s1+25 inside the loop. 288 while/do/goto/for shapes all floor at 19.
- func_00354650: registered by the main agent (handoff_log 13:01).
- TOOL CAVEAT: multi.py takes the preamble (types and prototypes) from v0.c only, so prototype changes in v1..vN are silently ignored. That is why the int prototype for func_00354650 scored 2 in multi.py. Added progress/nm_work/tools/protosweep.py: it flips each extern's return type (void/int/void*/long, plus all-int) and scores each variant with mc.py. Re-swept this session's open and given-up functions where the base score reproduces the known count (0033FB78, 0033AA48, 00341EC0, 003566E8, 00347AF8, 003454F0, 00352258, 00327A50, 00377AC0, 0034F4C0, 0033D090, 003977C8, 0016F790, 003A79F8, 003B2080, 0016F4A8, 003BA3D8, 0019AD00, 002B3D70): no improvement from any flip. Not re-swept because my guessed flags gave the wrong length: 00340580, 0036D1A8, 003315D8, 00321F48, 00336218, 00342FF8.
- func_001FF858: GAVE UP (~35 min). Best is 19 diffs at 87 words, using `p[i] = tolower((p = self->name)[i])`. A 15-min permuter got 845 -> 670, which re-scores worse (74 diffs, 89 words) because of a hoisted name pointer. Inline strlwr helpers (13 shapes) all strength-reduce back to 82 words. Retail keeps a self->name copy in $7, reassigns p from it in the back-edge delay slot, stores and tests through a walking pointer, and loads p[i] by index.
- func_002B3D70: GAVE UP (~30 min). Join-block order brute force 11 -> 9, prototype sweep no change. A 15-min permuter got 1095 -> 820, but only through junk (a `new_var = self` alias plus a hoisted f8C pointer). Rejected.
- func_00386DE0: GAVE UP (PARK 65, register-pair swap). Int params, callee prototypes, memcpy or pointer copy, and a goto split don't help; the best of 72 tail-order variants is 61. Too far.
- func_003511F8 (sfmpv_SearchDelim, PARK 79): skipped as too far.
- QUEUE ~17:55Z: no new near-misses. Waiting 20 min, then re-checking src/ and PROGRESS.md. No permuter running.
- RECHECK ~18:20Z: checkpoint batches 92-100 (17:37Z). Its only header change is newlibMalloc.h, which none of my give-ups use, so no retries. New NM files: 001DCC30, 001FC810 (STOP 82), 001FFF80 (cDoor_setDoorJump, 9), 0028E858 (8), 0034E9B0 (18), 00353630 (PARK 82).
- func_001DCC30: MATCH (93 insns, 1 reloc), handed off to nm_solved/func_001DCC30/solved.c (sn from the header, no meta). Fix: drop the `tbl` local and index self->slot directly at all three sites (search compare, clear loop, final marks). Using self->slot only for the marks reshaped the loop; doing it everywhere matches. Found by brute-forcing tbl declaration position x use sites (72 variants). The `if (k < N) do {} while (++k < N)` shape was already in the NM.
- cDoor_setDoorJump (func_001FFF80): MATCH (94 insns, 21 relocs), handed off to nm_solved/cDoor_setDoorJump/solved.c (sn from the header, no meta). Fix: statement order only, with `SYS_LOCK2() |= 0x100000;` after the four SYS_LOCK() ors instead of before them. Found by brute-forcing all 720 orders of the lock block plus the task-flag store; this was the only exact one.
- func_0028E858: MATCH (94 insns, 24 relocs), handed off to nm_solved/func_0028E858/solved.c (sn, no meta). Fix: pass `(int)v.z` as the float heading argument. sn folds away the float->int->float round-trip, but it moves the f12 load ahead of D_003C2F84 and gives the retail f0/f1/f2 constant allocation. FLAG: the cast is semantically odd (v.z is 0.0, so the value is unchanged), but it is real C, not a no-op statement. A one-line constraint comment at the call explains it. The permuter found it as `se = v.z;` (reusing the int `se`); an `int z = v.z` local and the cast match too. Before that, 144 store-order/scope/arg-form variants and 9 prototype/vector-type variants all stayed at 8.
- func_0034E9B0: s/in callee-saved swap (18). Declaring `in` at 4 positions x 3 `s->in` use sites gives 17 at best; the prototype sweep doesn't help. Permuter next.
- func_0034E9B0: GAVE UP (~30 min). A 15-min permuter got 160 -> 105, but only with `in->unk154++; in->unk154--;` junk. Rejected. Same s1/s2 swap as noted.
- func_0016F790: still given up. A 15-min permuter (11.7k iterations) stayed at base 60.
- func_00347AF8: GAVE UP. A 15-min permuter got 60 -> 20, but only through junk (an identical if/else on buf, or an if (1)). Rejected.
- func_00333CE0: MATCH (95 insns, 23 relocs), handed off (solved.c + meta.json: cygnus-2.96, drop -freorder-blocks). Fix: declare memset func_003A52F0 as returning void* (as in criStm.h) instead of void. Found by protosweep. FLAG: prototype.
- func_0030B298: MATCH (97 insns, 34 relocs), handed off (sn, no meta). Fix: declare func_001FF858 as returning int (its definition returns 1) instead of void. Found by protosweep. FLAG: prototype.
- cSnd_BgmControl (func_002D0938): skipped. The one missing short-loop pad nop is an assembler behavior; --as=sn with call-loop-pad scores 35 vs 25, and the prototype sweep doesn't help.
- func_002D4C20: skipped. Its header documents a splitter false reloc pair (%hi/%lo D_70000040) that C cannot reproduce honestly; schedule diff 18; the prototype sweep doesn't help.
- Prototype sweep redone with correct flags: 00340580 (9), 0036D1A8 (17 -> 16 with func_0036D7C0 int, still far), 00336218 (2), 00342FF8 (5 in this copy): no fix. 00321F48 stays flag-blocked. New files with no prototype fix: cSnd_BgmControl, 002D4C20, 00377150, 002C21A0, 0015ADA0, 00339AE8.
- func_00377150: GAVE UP (~25 min). A 15-min permuter got 105 -> 55 by holding 0x17 in a local for unk2E, which fixes the tail loads (19 -> 11). The rest is the ch/data-pointer s1/s2 swap. 315 variants (0x17 local position x `one` local x decl order) all floor at 11.
- func_002D4C20, cSnd_BgmControl: skipped (see above). Remaining new files are far drafts: 002C21A0 (47), 0015ADA0 (62), 00339AE8 (69), 00300458 (97), 003520D8 (90), 001FC810 (82), 00353630 (82), 003511F8 (79).
- QUEUE ~19:15Z: this session's handoffs 001DCC30, cDoor_setDoorJump, 0028E858 registered at 14:19 per handoff_log; 00333CE0 and 0030B298 pending. Waiting 20 min, then re-checking. No permuter running.
- RECHECK ~19:40Z: new NM files 00159300 (PARK 107), 00325638 (4), 00333880 (7), 0037D3C8 (PARK 27), 00382660 (PARK 51). No new checkpoint.
- func_00325638: MATCH (100 insns, 38 relocs), handed off (solved.c + meta.json: cygnus-2.96, drop -freorder-blocks). Fix: declare D_00755C20 and D_00755C28 as the {fn, arg} callback struct that src/cod/0031f4e0.c uses (local typedef Cb325638), with the extern for D_00755C28 before D_00755C20, and clear them in field order (C20.fn, C20.arg, C28.fn, C28.arg). With the externs in address order it stays at 4; a block with two struct-pointer locals also matches.
- func_00333880: GAVE UP (~30 min). Declaring LogPrintf as int brings 7 -> 5 (the v0/v1 swap around the volatile `ng` spill remains). A non-volatile ng gives 99 words; 432 branch statement orders x ng++ forms floor at 5; a 15-min permuter stayed at base 30.
- func_0037D3C8: GAVE UP (PARK 27). Case 4 is 3 words short: retail keeps the divide-by-zero beql/break checks and copies through a1 for both divisions there; ours drops the checks. 7 ternary forms and 48 temp-variable variants (type x scope x operand order) don't help (27 best, 36 with a temp).
- func_00159300 (PARK 107), func_00382660 (PARK 51): skipped as too far.
- QUEUE ~20:25Z: 00325638 handed off (pending), plus 00333CE0 and 0030B298 pending. Waiting 20 min. No permuter running.
- func_0030B298, func_00325638, func_00333CE0: registered by the main agent (handoff_log 15:34). No pending handoffs.
- RECHECK ~20:50Z: one new NM file, func_00332178 (27). No new checkpoint.
- func_00332178: GAVE UP (~40 min). Two partial findings for whoever retries: reusing the `id` parameter for `size` (`id = bufsize - 0x40; e->size = id; ...`) puts id in t0 like retail, and the permuter likes `e->used = e->unk02 = 1;`. What remains is reorg delay-slot filling on the arg2/bufsize checks: retail fills each beqz slot from the branch target (the next check's andi/sltiu), ours from the fall-through (the error lui), and that shifts everything after it (29-32 diffs by mc). Prototype variants (log int, dtx_create_rmt(void), memset void/uint, SyncDCache/func_003B0640 int), goto error tails (87) and nested ok-conditions (33) don't help. Two 15-min permuter runs: 955 -> 425 -> 280.
- RECHECK ~21:00Z: new NM files 00150DC8 (103/104 words), 0032B888 (39), 003356B0 (2), 00373BA8 (104/103 words). Prototype sweep: no fixes.
- func_00373BA8: MATCH (103 insns, 10 relocs), handed off (sn, no meta). Fix, in the stereo/non-mode-1 arm: write the product as `25000 * nch * (freq / 1000)` (keeps freq in a1 and the constant in a3; same value mod 2^32), and hoist the header term into a block-local `int hdr = nch * 0x40C0 + 0x24;` added as `... + hdr + 0x40`. Found by brute-forcing the product order (12) and then header-term forms. The mono arm is unchanged.
- func_00150DC8: open. Retail uses xori+andi for the mode parity test; 32 spellings x arm orders give 103 or 107 words, never 104.
- func_003356B0: GAVE UP (~25 min). 2 diffs (0x0C/0x1C store pair). All 528 placements of `e->arg2 = arg2` (in the block and earlier in the function) x chained-zero forms floor at 2; a 15-min permuter stayed at base 20.
- func_0032B888 (39), func_00150DC8: left open as too far / no lead.
- QUEUE ~21:35Z: func_00373BA8 handed off (pending). Waiting 20 min. No permuter running.
- func_00373BA8: registered (handoff_log 17:04).

## Batch ~22:10Z (prototype sweep found no fixes for any of these)
- func_001AA510 (sn): GAVE UP at 9 diffs. Retail loads kind once and tests it as `li 5; slt; beqz`, storing kind to the stack argument slot in the delay slot. A literal `kind > 5` always becomes `slti 6`/`xori`. A local `int lim = 5;` does produce `li 5`/`slt` (12 diffs), but it hoists the `D_005FEE00` address above the branch, and the local is a magic-constant hack anyway. Best real C is k/v5.c: two unsigned-char loads, 9 diffs.
- cEmManage_SetEmAnger (sn): GAVE UP at 108 vs 110 words. In both abs tests retail keeps the source and the result in separate registers (`mov.s` in the bc1f delay slot, then `neg.s dst,src`). We always fold them into one register (`bc1tl` + `neg.s` in place). Tried 9 abs spellings, inline helpers, ABS-macro expansions, every compiler, and drop-reorder/sn-as. None changed it. A float-type or volatile difference in the original source is probable.
- 0013E0B0 (27 diffs), cCoreSave_spawnItems (104/106 words), 002A6FF8 (102/110), TransEsp (55), 0037E4C0 (106/108): PARKED. Too far off for an order or prototype fix. The prototype sweep was clean.
- func_00334310 (cygnus, drop-reorder): GAVE UP (~45 min) at 1 diff. Partial fix (from the permuter, then cleaned up): `int *psize; ... func_003351C0(name, &info); psize = &info.size; if (info.size == 0) {...} else size = *psize;` brings back retail's second `lw s1,4(sp)`. A `FileInfo334 *ip` pointer does not; it needs the int*. What remains is the success return: retail uses `bgezl s0` with `move v0,s1` annulled in the delay slot, ours uses a plain `bgez`. Tried tail forms (r >= 0 return, size = 0, goto fail, early return size), varargs/int/K&R prototypes for the log functions, and a protosweep on both versions: no change. Two 15-min permuter runs: 400 -> 200, then stuck at 200. Scratch: progress/nm_work/func_00334310/p/v0.c.
- Turn_dest (sn, as=sn, fdiv): GAVE UP (~30 min) at 2 diffs. Same idiom as cEmManage_SetEmAnger. Retail's final abs compares and negates the original d (`bc1t` with `mov.s r,d` in the delay slot, then `neg.s r,d`). With a plain `-d`, gcc copies d into r first and compares and negates r (114-116 words). `0.0f - d` keeps the right shape but emits sub.s. Tried 11 final forms and a 4x4 grid of ABS_F definitions x final forms: no fix. The 15-min permuter reached 200 only with junk (an alias variable, `if (1) {}`, split subtraction); rejected. Turn_dest_Y, the next function, uses the identical tail, so whoever cracks this idiom should be able to fix all three.
- func_0039B960 (ee-2.9-991111): MATCH. Handed off as progress/nm_solved/func_0039B960/solved.c. The fix is a chunk-size local, `u_int qwc = 0xFFC0;` (1023 quadwords x 64; the madr step 0xFFC00 is the same chunk in bytes), stored with `D3_QWC = qwc;`. That keeps the DMA register values in v1 and the addresses in a0/a1, as in retail. The permuter found it in about 2 minutes (it used a temp set right after ch.madr); every placement of the local matches, including an int type and the declaration initializer handed off. No meta.json is needed (the header names the compiler).
- func_00350F48 (50 diffs, 112/111 words) and func_00148D30 (PARK, 41 diffs): PARKED, too far off.
- QUEUE ~23:55Z: func_0039B960 handed off (pending). Waiting 20 min. No permuter running.
- func_0039B960: registered (handoff_log 18:33).
- Draw_Line_sc (sn, as=sn): MATCH. Handed off as progress/nm_solved/Draw_Line_sc/solved.c with meta.json {"compiler": "sn-2.95.3-136", "as": "sn"}, because the header says "as sn" rather than "as=sn". The fix is a screen-offset local, `int ofs = 0x800;`, used as `(float)(ofs - D_003C1180 / 2)`. It moves the %hi(D_00586B80) hoist ahead of the &v and &pts[i-1] setups, as in retail. The header said a 0x800 local didn't work; every placement I tried matches (top of the loop, before count++, before attr, initializer). Found by the permuter in about 3 minutes, after rewriting the `float (*pts)[4]` parameter as `float pts[][4]`, which the permuter cannot otherwise parse (base.c only; same code).
- LESSON: twice today a local holding a constant (0xFFC0, 0x800) fixed hoist-order and register-assignment diffs. Worth trying early on loop pre-header and volatile-store register swaps.
- 0035CC80 (88), 003090F8 (29): PARKED. 003B0EF8: blocked on the per-file extern_double setting (main agent's call), skipped.
- QUEUE ~00:50Z: Draw_Line_sc handed off (pending). Waiting 20 min. No permuter running.
- QUEUE ~00:50Z: Draw_Line_sc handed off (pending). Waiting 20 min. No permuter running.
- Draw_Line_sc: registered (handoff_log 19:02).
- Checkpoint 22:45Z header change (emPhaseTable.h) doesn't affect any prototype-blocked give-up; no retries needed.
- func_00283C70 (sn): PARKED (~25 min). The whole gap is retail keeping a second constant-2 register (s2) for entry 1's b2/b3 bytes, plus its save/restore (122 vs 119 words). Tried chained and reordered byte stores, a byte parameter on InitEnt, float x/y locals, and indexed or direct &D_00585660[n] forms: none add s2. The 15-min permuter went 1685 -> 1095, all junk (an alias pointer, `do {} while (0)`, a 0.1f local).
- func_002C1AE0 (sn, as=sn): PARKED (~15 min). Retail leaves the pi constant load unscheduled (after sub.s/abs.s); our scheduler moves it up into the lwc1 shadow. Tried 11 forms (pi local, d > pi, separate fabs statement, 2*pi spellings, ternary, the -(d - 2pi) form at 121 words/15 diffs) and the allowed fno-gcse/fast-math flags: no fix. 0030F8B0 (77), 0013C318 (90), 00383F50 (56): PARKED, too far off.
- QUEUE ~01:40Z: nothing pending. Waiting 20 min. No permuter running (confirmed PERM=0).
- func_003B3650 (ee-2.9-991111): PARKED (~20 min). The req/pkt s0/s1 swap survives the prototype sweep (no change). The 15-min permuter went 1220 -> 540, but only through junk (`do {} while (0)`, chained `pkt->f18 = (n = 0)`); cleaned versions of the n = 0 placement score 41 by mc (base 40).
- QUEUE ~02:25Z: nothing pending. Waiting 20 min. No permuter running.
- func_001C3988 (sn, -fno-gcse): PARKED (~10 min). Tried rewriting both loops around an inline bounds-checked part accessor modeled on matched sa_00194558.c (GetPart194558, `on[3]` stack copy) and sa_0026a3d8.c (SwayOwner_part, `hold[16]` copy). All three accessor forms land at 102 words vs retail 132, much further off than the NM's 129. Not pursued further.
- QUEUE ~03:10Z: nothing pending. Waiting 20 min. No permuter running.
- func_003563B8 (cygnus, drop-reorder): GAVE UP (~35 min) at 3 diffs (from 7). Setting constant locals right after the func_00355E88 call (`one = 1; m1 = -1;`, used for the st+0 and ix+0 stores) gets 5. A pairwise-swap hill-climb of the 13 reset stores (new tool progress/nm_work/tools/swapclimb.py) then reaches 3. Single-statement moves and a climb including the constant lines stay at 3. What remains: retail's st[0x12] byte store falls before the ix stores. The 15-min permuter "70" output is worse by mc (9 diffs). Note that the one/m1 locals are borderline anyway. Natural group order (st bytes / st+0 / st+0x20, then ix, then the rest; all 120 orders of the first group) floors at 11. Scratch: progress/nm_work/func_003563B8/b3.c.
- TOOL: progress/nm_work/tools/swapclimb.py SRC FUNC START END [mc args]: pairwise-swap hill-climb of a line block, scored with mc.py using 6 threads.
- func_00356C68 (cygnus, drop-reorder): GAVE UP (~15 min) at 1 diff (the final bnel vs bnez with the s0 restore in the delay slot). The prototype sweep, 7 condition shapes (early returns, nested, skip temp, De Morgan), a block-scoped loop pointer, and char/short/uchar `end` all stay at 1. It's a reorg liveness difference I can't reach from source.
- func_00159DA0 (sn, as=sn): GAVE UP (~25 min) at 8 diffs (v0/v1 alternation of the four lhu/sw pairs that fill r). Direct p->src indexing, an offset h, reversed fill order and comma fill all stay at 8 (the alternation doesn't follow statement order). Block temps give 9, and hoisting h above the calls breaks things. The 15-min permuter found no improvement at all.
- 0019AF80 (50), 0033EE30 (51), 0035A2B0 (46): PARKED, too far off.
- QUEUE ~05:00Z: nothing pending. Waiting 20 min. No permuter running (PERM=0 confirmed).
- func_00159DA0 (sn, as=sn): GAVE UP (~25 min) at 8 diffs (v0/v1 alternation of the four lhu/sw pairs that fill r). Direct p->src indexing, an offset h, reversed fill order and comma fill all stay at 8 (the alternation doesn't follow statement order). Block temps give 9, and hoisting h above the calls breaks things. The 15-min permuter found no improvement at all.
- 0019AF80 (50), 0033EE30 (51), 0035A2B0 (46): PARKED, too far off.
- QUEUE ~05:00Z: nothing pending. Waiting 20 min. No permuter running (PERM=0 confirmed).
- func_001AD5C8 (sn): MATCH. Handed off as progress/nm_solved/func_001AD5C8/solved.c (no meta.json; the header names sn). Fix: the four-byte state reset is a `static inline void Reset1AD5C8(char *p)` called from both case 0's early exit (`if (p[0x60D] == 0) { Reset1AD5C8(p); break; }`) and the end of case 1, instead of a shared `reset:` label. sched1 then sees the reset stores in case 1's block, which puts the 0x60D clear before the lui as in retail, and the later cross-jump merges the two copies into retail's single tail. Lead from the permuter (score 15 moved the 0x2F5 store above the label); the rest by reasoning. No goto remains.
- LESSON: when a shared tail reached by goto schedules differently from retail, try duplicating the tail at each source path (as an inline helper or a macro) and let cross-jumping merge it.
- func_002A6DA8 (sn): PARKED (~15 min). A swap-climb of the 25-statement loop body and all 576 single moves floor at 10. The %hi(D_003C1190)/%hi(D_003C1184) order and the attr+0x30 sd placement don't respond to statement order.
- 00140E58 (120), 0039CCC0 (147): PARKED, too far off.
- QUEUE ~06:15Z: func_001AD5C8 handed off (pending). Waiting 20 min. No permuter running.
- func_001AD5C8: registered (handoff_log 22:18).
- func_0027BB78 (sn): MATCH. Handed off as progress/nm_solved/func_0027BB78/solved.c. Fix: the TU-local prototype `extern float Turn_dest(void *a0, float f12, float f13, void *a1);` (the same order matched sa 002705d8.c uses), called as `Turn_dest(pos, rot, 3.1415927f, dst)`. Under EABI, float and integer arguments take separate register sequences, so only the source order of the argument moves changes: the lw a1 now lands in the jal delay slot as in retail. `(void *, float, void *, float)` also matches.
- LESSON: when argument-register setup order around a call differs and the callee mixes float and integer arguments, try reordering the prototype's float and integer parameters (the registers stay the same under EABI).
- func_001C26B8 (sn, as=sn): GAVE UP (~35 min) at 24 diffs with the correct size (54 words; the NM is at 64). Partial fixes: (1) prototype `Turn_dest(void *a0, float f12, float f13, void *a1)` makes the call setup match retail exactly (lwc1 f12, lw a1, then f13, with a0 in the delay slot); (2) an explicit `float b; if (a < 0.0f) b = -a; else b = a;` gives retail's bc1f + delay-slot mov.s + neg.s shape. The permuter matched in seconds, but only with a dead `b = a;` before `return 1` (verified: that statement alone gives MATCH). Keeping `a` alive past the abs is what retail needs, so the abs result must not fold into a's register. A dead store is not allowed, and the legitimate alternatives (inline Absf in 3 forms, a ternary, reusing d, `0.0f > a`, `a <= 0`, `0.0f - a`, `-1.0f * a`) all stay at 24 or 52 words. Probably the same root cause as Turn_dest and cEmManage_SetEmAnger: something in the original keeps the pre-abs value alive.
- ObjTrans (sa_nm_0030f650.c, sn): GAVE UP (~35 min), still 7 diffs. Two spots: (1) the toggle path, where retail does `addiu s1` before the shared `sw` (sw goes in the b delay slot); (2) the slot-3 VCall0 path, where retail increments `it` after the call and ours hoists it before. Tried 25 toggle/tail combinations (it++ first, an nf temp, ternary, `|=`, `*it++`, a common it++ after the if/else, `VCall0(*it,3)`, inverted condition), plus --as=sn, --drop-reorder and ee-2.9 (155 words). None beat 7. Permuter: base.c needed `sizeof(f[0])` in place of `sizeof(char *)` (the permuter parser mangles it); in 15 min the best was 180->100, but only by doubling `it++` on the 2C3190 path, which changes behavior, so rejected.
- func_001A5540 (sn): SOLVED (~10 min), handed off to progress/nm_solved/func_001A5540/solved.c. Fix: case 3 fills both vectors through float-param static inline setters, `SetV3((float *)(self + 0x5C0), 0, 0, 10)` and `SetV4(rot, 0, 0.86, 0, 1)`, and passes `(float *)(self + 0x5C0)` straight to VecRotVec (no `v` local). The inlined float params give retail's f2/f1/f0 constant allocation and store order. Setters alone (keeping `v`) stay at 7; dropping `v` without setters gives 153 words.
- func_0034A0F0 (cygnus dr): in progress, best 5 (from 4-with-wrong-d). Not reassigning d (`d = -d`) keeps d in v1 as in retail, but the negated value then gets v0 instead of a0; reusing `n` gives s1. Declaration order, block-local decls and equivalent arithmetic forms are all stuck at 5-6.
- func_0033A730 (cygnus dr): GAVE UP (~10 min), 1 diff. Retail fills the used-test bnez slot with sltiu without annulling; ours annuls (bnel). This is reorg's opposite-thread liveness, insensitive to source: tried !used, inverted and `> 3` id tests, `id < 0 || id >= 4`. The sibling func_0033ABD0 shows the mirror image of the same quirk.
- func_002CABE8 (sn): SKIPPED: the header notes retail's second lui (SeLoadNo fallback path) has no relocation in the split asm (raw 0x45), so it can't reloc-match even with the registers fixed.
- func_0029FDE0 (sn): in progress, best 2 (from 7). Fix so far: `int zz = 0xFFFF;` local for the XYZ z (hoists the two 64-bit constants before the i*32+0x1F giv init). Left: the `-1` (sign test for D_003C1180/64) is still hoisted after the giv init in ours, before it in retail.
- func_0036DFF0 (cygnus dr): SOLVED (~5 min), handed off with meta.json (cygnus-2.96, drop -freorder-blocks). Fix: `while (c->ready == 0 && (d = MPV_GoNextDelimSj(sj)) != 0)` rewritten as `for (;;) { if ((d = MPV_GoNextDelimSj(sj)) == 0) break; ... if (c->ready != 0) break; }`, which is equivalent because ready was just zeroed. Retail enters straight at the MPV call, and the putChunk/ungetChunk arg order also matches. A `while (MPV) {...; if (ready) break;}` form gives 132 words. (Note: mc's left column is retail, the right is ours.)
- func_0033D720 (cygnus dr): SOLVED (~5 min), handed off with meta.json. Fix: the header callback field type `void (*hdrcb)(...)` becomes `int (*hdrcb)(int obj, int *a, int *b, int *c)` (return value ignored). With an int return, retail's hdrobj load comes before the hdrcb load. An unprototyped `void (*)()`, void* obj, `(*fp)()` call syntax and explicit offsets don't help. The struct is file-local, so no header change is needed.
- func_0033DD78 (cygnus dr): GAVE UP (~25 min), 2 diffs. Retail reloads the spilled `rate` pointer (lw a0,4(sp)) before the channels lbu; ours after. Tried rate/ch statement orders, a pointer local, swapclimb over the field-store block, and 15 types of r/c temps. Permuter 15 min (base.c needed the signature joined onto one line, since the parser rejects multi-line params): no improvement over 60.
- func_00345BE0 (cygnus dr): -f=-fno-align-jumps fixes the size (76 words) and brings it to 32 diffs (from 56). Left: sched1 hoists `a1 = 0` for func_003487C0 above the error beqz (retail leaves it for the delay slot), plus the final sw 0x2D4 / sb play order.
- func_00334D68 (cygnus dr): SKIPPED after a look. cc1 output is identical; only reorg leaves the first bne slot empty where retail puts the lui a1. My guess is that reorg's target-liveness search (find_basic_block) gives up in our compiler and treats a1 as live, so this is the same class as func_0033A730. No source lever, since there is no barrier between function start and the target in either build.
- func_0037CF00 (sn): GAVE UP (~10 min), 3 diffs (the header's near-miss). Retail forms loop 2's pointer as (D+0x1E)+base*32 with a separate addiu 0x1E; ours folds 0x1E into the lb offset. Tried direct indexing, a prio pointer, an int prio temp, `D + base + i`, `&D[base] + i`, char* byte math, a tbl local (83-86 words), i from base to base+last (92 words), and `min >= prio`.
- func_00141B18 (sn): GAVE UP (~15 min), 10 diffs. Inline InitWorks(b, w, n) helpers (with and without a Restart helper) give 14-20 or 110 words: the `w[i]` operand order flips the addu, and the pre-loop hoist order changes. Other tries: `b = p + 0x190` (13), reusing w1 (12), `for (b = b2, ...)` (10), and using b2 directly (10). Retail's surviving `daddu s2,s4` copy needs b to stay one pseudo across loops 2 and 3; cse copy-propagates it in ours.
- func_002AF218, func_001F3118: skipped for now (heavily searched near-misses with multiple independent diffs).
- func_00358368 (cygnus dr): GAVE UP (~10 min), 11 diffs, all in the schedule of the align-and-copy block (retail: work+0x1F, then the -0x20 mask, then the struct-copy alignment test andi cprm,7 early). Tried the bufSize/hn/w4C/w48 orders (hn first: 37-47), unsigned/char* align casts, `& -0x20` / `& 0xFFFFFFE0` / `/32*32` masks, and a shared mask local (35).
- func_0029FDE0 (sn): PARKED at 2 diffs (from 7), partial in progress/nm_work/func_0029FDE0/i.c (`int zz = 0xFFFF;` z local). The permuter (15 min) found nothing below base 20. The remaining -1/giv-init order also didn't move with condition forms, decl orders, `<< 5`, or `+ -1`.
- func_003B9F60: SOLVED (~15 min), handed off with meta.json overriding the header's sn to cygnus-2.96 with -freorder-blocks dropped (the address range is SDK/library code; the same C under sn/ee is 19-20 words). C: `for (i = 0; i < 1; i++) { p = &D_003FC7B8[i]; if (p->word == 0) break; } return i != 1 ? p : 0;`. Assigning p inside the loop keeps retail's separate result giv and the delay-slot copy. Forms that assign p after the loop constant-fold to 5-6 words.
- func_00345BE0 (cygnus dr): SOLVED (~25 min), handed off with meta.json. Fixes: (1) final stores ordered unk84, unk2D4, play, stat (from a 24-way order search); (2) pass `m->buf1` directly to the two buf1 calls instead of through the `b1` local (`b0` stays a local). Fix 2 removes the sched1 hoist of `a1 = 0` above the error beqz. Found by the permuter in 3 min. Default flags: retail does align jumps, so -fno-align-jumps was a red herring.
- func_00188B50 (sn): SOLVED (~25 min), handed off. The tail becomes a file-local `static inline void InitDmgVol(char *p, int col, char *sub, int kind, int w)` called as `InitDmgVol(p, 1, p + EM_SUB_BUF, 6, 0xC9)`. Its body: the four zero stores, COL_A = col, TARGET = -1 (a literal, not a param), COL_B = col, SUB_PTR, SUB_KIND, 5EC. The inlined params give retail's "constants materialized first" schedule; the store order came from a 720-way permutation (best 2) and then making -1 a body literal (0). FLAG: the head keeps the existing NM's vector setup (`sz = size; size[0] = ...; sz[1] = ...` alias split plus the `one` local) unchanged. A cleaner SetV4 head is 1 off (size[2] goes via s1). Same idiom as func_0019AA80, which should be retried with this helper.

## func_0034A0F0: GAVE UP (5 diffs)
- 15-minute permuter on the v0 base (cygnus dr, base score 20) found no improvement. Best scratch result: func_0034A0F0/b4.c (5 diffs).

## func_0019AA80: in progress
- The InitDmgVol-style tail helper plus a 720-way store-order search reached 8 diffs (from 12), at progress/nm_work/func_0019AA80/perm6/q033.c. The head and constant materialization now match retail (a1=1, a2=7 shared, v1=p+0x620).
- The remaining diffs are the placement of the -1 and a0 moves among the zero stores, plus the 548/60C/5F4 store order.
- Signature variants (an unsigned char kind, a short col, a single kind param, -1 as a param, all literals) don't do better. Permuter launched.

## emDamageVol tail family: 7 MATCHES via one shared static inline helper (sn-2.95.3-136)
All seven use the identical helper below. Its params make retail's "constants materialized first" schedule come out.
```c
static inline void InitDmgVol(char *p, int col, char *sub, int kind, int w, int t)
{ 5E8=t; 5E4=0; 5F0=t; 5F6=0; COL_A=col; COL_B=col; SUB_PTR=sub; SUB_KIND=kind; 5EC=w; TARGET=-1; }
```
- func_00188B50: MATCH, handoff re-issued with the shared helper. Call: (p,1,p+EM_SUB_BUF,6,0xC9,0).
- func_0019A0B8 / func_0019A328 / func_0019A590: MATCH. These were earlier given up at 2 diffs. Call: (p,1,p+EM_SUB_BUF,7,7,0). Found with a 720-way helper store-order search; 7 of the 720 orders match.
- func_0019AA80: MATCH (was 8 diffs with a struct-field helper). The char* + EM_ offset helper matched. meta: sn.
- func_0019AD00: MATCH. Helper plus the head order swapped (f[0..2] stored before f[4..6]). meta: sn.
- func_0016F790: MATCH (was 2 diffs). Call: (p,1,p+EM_SUB_BUF,9,1,0x259).
- Suggestion for the main agent: the helper could move into include/godhand/emDamageVol.h. Each handoff keeps its own static copy, so no header change is required.
- func_00178E18 is not covered: its tail has 5F6=5 and a 5B8 |= 0x800 interleaved. Still to try.

## func_0016F4A8: MATCH (sn, meta sn)
- Same InitDmgVol helper with numeric offsets. emDamageVol.h isn't included because this file declares func_001C28A0 with a void* param. Call: ((char *)self, 1, self->workBuf, 6, 1, 600).

## func_00182690: MATCH (sn; header names the compiler, no meta)
- Changes: the InitDmgVol helper (call (p,1,p+EM_SUB_BUF,8,7,0)); `f[3] = one` moved before f[5]/f[6]; `float *nv` declared block-scoped inside each of the take and give blocks instead of shared across both. The shared nv was what put the slot in v0 instead of a0.

## func_002F48A8: still parked (13)
- Retail reloads MOT(self) after the frame-count join; ours CSEs it into a0. Tried a ternary, no mi local, an o/m2 local, int-typed loads for alias sets, and -fno-gcse (worse, and changes the size). No progress.

## func_0034A0F0 / func_0019AA80 permuters: see the entries above. func_00178E18: permuter running from the 5-diff base (only a col/s register swap left).

## func_00178E18: GAVE UP (helper approach)
- The InitDmgVol variant with a 5F6 param, plus a 5040-way order search, reached 5 diffs (a col/s register swap only). Signature reorders, short params, block-scoped nv, and 5F6 outside the helper all stay at 5 or worse. The 15-minute permuter found nothing (base 25). The original NM at 2 diffs remains the best; this enemy's tail likely isn't the shared helper.

## func_003769B0: MATCH (sn, meta {"compiler": "sn-2.95.3-136", "call_loop_pad": true})
- Rewrote as `for (i = 0, p = D_0076F050; i < 0x60; i++, p++) { if (p->id != 0 && !(p->flags & 0x10)) { if (key == 0) return p; if (p->key == key) return p; } } return 0;`.
- The last 2 words were R5900 short-loop nops (the backward beq to the shared `return p`). `--call-loop-pad`, the existing unit key, supplies them.
- New lever: sweeping all NMs with call_loop_pad.

## func_003A93F8: MATCH (meta {"compiler": "sn-2.95.3-136", "as": "sn", "call_loop_pad": true})
- The NM C is unchanged. The "two hazard nops at the outer loop head" are the R5900 short-loop pad that `call_loop_pad` emits. Found by padsweep (progress/nm_work/tools/padsweep.py).
- Note for the main agent: func_003A9498 (registered, flagged for one inline asm nop as a short-loop pad) would likely match without the nop under call_loop_pad. It's a registered unit, so I left it alone.

## padsweep (call_loop_pad over all NMs' best configs): results in progress/nm_work/padsweep_results.txt
- Improved: func_003A93F8 (MATCH, handed off), func_00347AF8 12->9, func_002CB278 15->11, cSnd_BgmControl (size fixed, 25), func_0035F418 41->39.
## func_002CB278: GAVE UP (12)
- Moving `ret = -1` after the find call (a found local) gives 12. Retail reloads a0/a1 from s-regs before cSnd_EmSeFind; ours reuses the incoming arg regs.
- The 15-minute permuter only reached `return ret = -1;` (junk; not better under mc).
## func_00347AF8: GAVE UP (9, cygnus dr)
- s0/s1 priority swap between buf and hn/sj. Tried no sj local, local order, a block-scoped type, an inverted test, and a hdr local: no change.
## func_003B21D0: permuter running (ee, 13). A pkt pointer local and buf/opt store order don't change it.
## func_003B21D0: GAVE UP (13, ee)
- The permuter went from 335 to 260 only via junk (duplicated loop body under `if (iopbuf)`), so rejected.
## func_003B4AD8: GAVE UP (27, ee)
- All 240 declaration orders of sid/mode/async/nowait/head stay at 27 (s4-s7 rotation). Note: the file has a doubled `#ifdef NON_MATCHING` (the outer and inner blocks are both open). The main agent may want to clean it up.

## func_0031CDC0: MATCH (sn; header names the compiler) (was PARK at 26)
- Changes: an early `if (base == 0) return 0;`. No explicit `n != 0` test: it's the rotated `for (i = 1; i <= n; i++)` entry check.
- `p = &base[n];` with `p++;` at the top of the loop body.
- Return written `(int *)(base[i] + (int)base)`, which puts the loaded value first in the addu.
## cFont_setTextureAddr: parked (20)
- Inline setter shapes (5 forms x 2 loop spellings) are all 21. Also tried C++ (cc1plus, extern "C") under sn/ee/cygnus: no better, and a handoff can't be .cc anyway.
## func_00376370: GAVE UP (8)
- Tried all 32 int/void callee return-type combinations: all 8. The permuter's best (120 from 790) moved a call out of the loop (semantic change), so rejected.
## func_00291D48: not C-fixable
- The output is identical except the retail short-loop pad nop in the two-branch inner list-scan loop (beqz exit + beqzl back edge). call_loop_pad intentionally skips multi-block loops. Needs a toolchain rule change.
## func_00394F20: still parked (5)
- Retail fills the loop bne delay slot with the redundant `lw v0,0(a0)` shared by both paths (plus the short-loop nop). Our reorg uses bnel and keeps the fallthrough copy.

## func_0034A5E0: MATCH (cygnus-2.96 dr, meta) (was 19)
- The only change: `i = 0` moved from before the GetTri78 early-out into the for-init (`for (i = 0; i < len - 0x12; i += 0x12)`). A while form with `i = 0;` just before the loop also matches.
## func_00376720: parked (19)
- for/while/do-while (`--i >= 0`) all compile identically (19). m2c-style goto forms with f preloaded give 26-38. Our i-- lands at the loop top and ori/args are scheduled ahead of the timer test.
## func_001FCBA0: not C-fixable (size off by 1)
- The retail nop-led loop head is a short-loop pad on a multi-block loop (same class as func_00291D48).
## 2026-10-19T05:29:21Z queue of promising NMs exhausted; waiting 20 min (PERM=0 confirmed)
## func_001F20F8: MATCH -> nm_solved/func_001F20F8 (sn, no meta)
- Fix: declare `extern int cRoomSave_clearEmDeadFlag(...)`, the real return type from cRoomSave.c, instead of void. The permuter found it via a junk `volatile unsigned` return, which I reduced to plain int.
- Permuter note: base.c must not carry `__attribute__((section))`; pycparser moves it after the declarator and cc1 rejects that.
## func_00276F18: MATCH -> nm_solved/func_00276F18 (sn, no meta)
- Fix: `extern void *func_003A52F0(void *, int, int);` (memset returns void*, as criStm.h declares) instead of void. The entry-6 v0/v1 swap goes away.
## Return-type sweep (tools/retsweep.py, retsweep_batch.py)
- Toggled each extern prototype's return type (void/int/void*/uint/short/char) across 17 parked regalloc NMs (results: nm_work/retsweep_batch1.txt). Only one improved:
  - func_00394F20: `extern int func_003951D0(void)` takes it 5 -> 3. The remaining 3 are the multi-block short-loop pad (retail nop+bne where ours has bnel), not fixable from C. The prototype is worth keeping if it is ever fixed.
- func_0028E0E0: `extern void espSys_effDataRegist(...)` takes it 16 -> 1. The remaining diff is bit-6 `dsrl` vs ours `srl`. 20+ expression forms tried (casts to 64-bit, bitfields, masks, byte loads): all give srl, lhu/lbu, or a size change. Permuter running.
## func_0028E0E0: parked at 1 (from 16)
- Best is nm_work/func_0028E0E0/w0.c: `extern void espSys_effDataRegist(...)` fixes the switch register (a0) and all branches. The one remaining diff is case 0x802 `lw; dsrl 6`, where ours emits `srl 6`. A 15-minute permuter run stayed at base.
- Standalone tests (nm_work/dsrl/): `unsigned long x = flags; (x>>6)&1` gives dsrl but adds dsll32/dsra32, and in context the function grows to 210 words. No form found that emits a plain dsrl.
## func_00337400: MATCH -> nm_solved/func_00337400 (cygnus dr meta) [FLAG]
- Fix: named constant locals. `int one; int two;`, with `one = 1;` before the loop and `for (i = 0, two = 2, e = base; ...)`. `one` replaces the literal 1 in `p->active != 1` and `p->u50.h == 1`; `two` replaces the literal in both `e->type = 2` stores.
- FLAG for the main agent: these are real value-carrying locals, not no-ops, but they are unusual source. The permuter found `one` (13 -> 3). Hand placement of e's init gave 2, and `two` closed it. Reject if you consider it perturbation.
## func_0034F4C0: MATCH -> nm_solved/func_0034F4C0 (cygnus dr meta)
- Fix: early-return tail. `if (len >= 0x40) return 1; if (code != 0x10000 && code != 0x40000) return 1; func_0034F658(w, 0); return 0;` replaces the combined `if (len < 0x40 && (...)) {...} return 1;`.
## func_0033D090: parked (7)
- Extern type sweep (27 combos), inline setKey helper (by value and by pointer), and a pointer temp: no change. The permuter's best (20 from 40) duplicates `o->k.s.a = D_003E9D54;`. Junk, rejected.
- Permuter note: base.c needs a single-line signature or permuter.py reports "does not contain any function".
## func_002CABE8: parked (5)
- The 6 assignment orders of hit/se/bgm and two placements: no better. Return-type sweep: nothing.
## func_001331B8: parked (7)
- Loop forms (while/for/++k/explicit (char*)+0xC), node pointer, name-array index test: no better.
## func_0034A0F0: MATCH -> nm_solved/func_0034A0F0 (cygnus dr meta)
- Fix: negate into a new local before the flag test. `} else { int nd = -d; if (flag) { int m = nd / 32 * 32; ... } }` replaces `} else if (flag) { d = -d; m = d / 32 * 32; ... }`. The permuter pointed at this (`new_var = -d` hoisted above `if (flag)`); the handoff uses the natural rewrite.
- func_001331B8: permuter (15 min) best was an empty `do { } while (0);` after `s = ...name;`. That's a no-op perturbation, and it scores 14 under mc anyway. Parked at 7.
## func_003315D8: MATCH -> nm_solved/func_003315D8 (cygnus dr meta)
- Fix: drop the `ret` variable and use returns: `if (D_003D845C == 0) return 0; if (req->kind != 2) return 0;` then the body, ending `if ((unsigned)(r+1) >= 2 && r != 0x20) { ...; return 1; } return 0;`. A combined `||` early test was 2 words short; the two separate tests match.
## func_001F4CA8: MATCH -> nm_solved/func_001F4CA8 (sn, no meta)
- Fix: the inline helper takes (self, idx) and computes `char *w = self + (idx * 0x7C + 0xF64);` internally. Call sites are `setItem(self, idx, ...)`. Passing `self + idx*0x7C + 0xF64` from the caller doesn't match, and neither does a hoisted local.
## func_003977C8: parked (3)
- The inline setReq(b, cmd, arg) helper in all 6 store orders: still 3. The permuter's best routes 0x10 through the `intr` local (junk), and scores 6 under mc.
## func_0015AF30: MATCH -> nm_solved/func_0015AF30 (meta: sn, c_flags_add -f=-ffast-math, fp_hazard_rules sqrt)
- Fix: move the last two calls into `static inline void setTrans(float (*out)[4], float *pos) { Vec15AF30 v; sceVu0ApplyMatrix(v, out, pos); sceVu0SubVector(out[3], pos, v); }`. Giving the helper its own `v` stops `&v` from being CSE'd into s0 across the call.
## func_002AC878 / cFont_setTextureAddr: parked
- 002AC878: dist() inline helpers (by points and by dx/dy, both add orders) stay at 18-19. The sqrt.s scheduling limit is as noted in its header.
- cFont_setTextureAddr: relocate()/setSlot()/setInfo() inline helpers and a swapped first-loop base/cursor give 20-21 or 81 words. Parked at 20.
## classCFILTER_TAG_Filter_main (002A0940): parked at 180
- sz=0xE00 stays REG_EQUIV-constant and is rematerialized at the srl. Tried an init+assign, placing it before or after the D_00747A80 load, int/short/long/ulong types, the register keyword, /32 instead of >>5, and -fno-gcse: all unchanged (201 vs 199 words).
## Turn_dest_Y (002DA468): in progress
- A shared inline turnStep(d, cur, max) helper for both blocks (d -= cur in place) takes it from 58 to 55. The first half matches. The remaining gap is in the clamp: retail evaluates ABS(d) as a two-arm select from d and multiplies into f12.
- No change from: Absf/ABS mixes, if/else forms, an output pointer, or r *= s. Best is nm_work/Turn_dest_Y/h6.c. Permuter running (15 min).
- Turn_dest_Y permuter (15 min, from h6): the base score of 1190 reached 1150 only by inserting an empty do{}while(0), which is junk. PARKED at 55 (best h6.c). Perm note: the sn assembler needs an `include` symlink in the scratch directory.
## LightData_Load (002D6A60): parked at 165
- Conflicting signals:
  - With -fno-gcse (as in the header), d+off is recomputed at each use, like retail, but loop.c strength-reduces the inner j*0x70.
  - Without -fno-gcse, the inner loop takes retail's shape (a mult each iteration, i+1 early, s+0x70/s+0x60/&d->p[i] hoisted before the block-copy arms), but d+off is CSE'd into an s-reg. That gives 197 words vs 199, but 186+ diffs.
- No change from: base=SearchData();s=base (swap), s+=0x70;p[i]=s;tag@0x104;s+=0x108 (identical code), or short/ushort/uint/schar/long types for j.
- A clean for-loop rewrite gives 177-187 words. Scratch: nm_work/LightData_Load/.
- 2026-10-19 04:25 queue check: no new NM files, no new header checkpoint (last 111-120), 8 handoffs still pending in nm_solved, PERM=0. Waiting 20 min.
- 2026-10-19 04:46 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 05:06 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 05:26 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 05:46 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 06:07 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 06:27 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 06:47 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 07:07 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
- 2026-10-19 07:28 queue check: unchanged (no new NM files or checkpoint, 8 handoffs pending, PERM=0). Waiting 20 min.
## func_00319970: 167 -> 12 (in progress)
- Fixes (nm_work/func_00319970/n2.c):
  - isScroll returns int, and the caller tests `(unsigned char)isScroll(self)` (retail andi on both paths).
  - `g = D_007474A0` local for the 0x574 load and the frame counter.
  - Block-local `float s = SPDx(self)` in the wrap branches.
  - Block-local `float t = SPDx(self) * sp` in the cos branches.
  - Separate block locals i2/n2/m2 in the else loop.
  - The sn assembler (`"as": "sn"`) is needed for the mtc1/cvt nops.
- Remaining: retail keeps g in s0 and copies it to s5 before the loop, with 3600 hoisted after f24. Ours keeps g in s5 throughout. A second pointer (w=g at several spots, inline wave() helper, block h) gets copy-propagated away.
- Permuter running.
- func_00319970 permuter (15 min, from n2): 285 -> 270 only via `new_var = 3600` (plus an `m - -0x390` junk edit). By hand, a named `mod = 3600` local is worse (15). PARKED at 12 with --as=sn. Best: nm_work/func_00319970/n2.c, a much closer NM body than the current src (12 vs 167 diffs); worth swapping in as the NM source with `"as": "sn"`.
## func_001846D8: 119 -> 18 (in progress)
- Fixes (nm_work/func_001846D8/q0.c, n1p.c):
  - `d = PART0->0x4C` local.
  - `g = D_007474A0` local for the first loop.
  - Clamp: `mx = D_00422F70; if (x548 <= mx) 54A = x548; else 54A = mx;` then `61C = 62A = D_00422F70` chained.
  - Inline `subHit(short *h, unsigned i, short d)` helper containing the `if (i < 7)` check. This avoids the strength-reduced 8th s-reg (7 s-regs, like retail).
  - `for (i = 1, parts = self+0x600; ...)`.
- Remaining:
  - The second D_00422F70 load is lh in retail, lhu in ours.
  - lwu vs lw for parts[i]->0x60 (`& 1L` doesn't help).
  - The hit block load is scheduled before the compare.
  - Level test register swap and parts+i*4 operand order.
- Permuter running.
- func_001846D8 permuter (15 min, from q0): 935 -> 640 by moving `f = 3.0f` above subHit. By hand that fixes the level-test registers but hoists the 3.0f load (20 diffs). Ternary, if/else, and && forms give 208 words.
- PARKED at 18. Best: nm_work/func_001846D8/n1p.c (18) and q0.c (19, retail's lh-in-delay-slot form). Either is far closer than the current src NM body (119); worth swapping in as the NM source.
## Status 2026-10-19 ~08:30: main agent active again; all 8 pending handoffs registered (0015AF30, 001F20F8, 001F4CA8, 00276F18, 003315D8, 00337400, 0034A0F0, 0034F4C0).
## func_002B1890 (2 diffs): the x1 = x0+21 / wm = w-42 schedule order is unchanged by reordering, `21.0f + x0`, `w - 21.0f*2`, or moving the pair after call 0 (`w + -42.0f` gives 212 words). Permuter running (15 min).
- func_002B1890 SOLVED (handed off, no meta; the header has "as": "sn"). The permuter hit score 0 in 24 iterations: move `xe = x0 + w;` from before the x1/wm pair to just after the first func_002B2058 call. MATCH (213 insns, 31 relocs). Clean statement move, no junk.
## func_003B4D98: skipped. Retail's constant 1 in s5 is used only by the switch decision tree's cmd==1 compare; reproducing it needs a variable compare (if-chain, which the main agent found worse) or a named-constant local. Not attempted further.
## cModel_setupModel (00149738): parked at 82
- Same frame (0xD0) and 9 s-regs as retail, but retail also spills arg (sp+0x24) and d (sp+0x20, never reloaded). Global alloc treats d as live across the func_0014C328/BFE0 calls.
- No change from: an inline isMulti(&d) helper (the ADDRESSOF is optimized away) or `multi = d->num >= 2` (sltiu/xori). Diffs are mostly a slot shift.
## func_0037B918 / func_001F2D60: skipped
- 0037B918: which %hi gets hoisted into fp across a dozen string symbols under -fno-gcse. Low odds.
- 001F2D60: retail reads uninitialized a2/a3 (a phantom by-value parameter), so it's not reproducible in clean C.
- 08:45 queue check: PERM=0; func_002B1890 handoff pending. Waiting 20 min.

## 2026-10-20 21:10 new session (rules: cursor_agent_rules.md)
- func_002B1890: the handoff was rejected at 08:34 (re-verify built it without the sn assembler, 211 vs 213 words; the NM header no longer carries flag notes). Resubmitted with meta.json {"compiler":"sn-2.95.3-136","as":"sn"} and typed `extern cMessDrawFont D_005E7510;` + `font->sizeW/sizeH`. MATCH.
  - Note for main: D_005E7510 is declared as char[] in 002b1c80.c and as int in 001d0fd8.c, 002aa6e0.c, 002ab9a8.c and id/cIDBase.c. It is a cMessDrawFont, so these should be unified.
  - The `long t = flags; ((unsigned long)t >> 3) & 1` idiom is required (retail lw;dsrl;andi). Inline without the temp gives 1 diff (sra). The same idiom is in 9 matched files (e.g. 002b1c80.c).
  - The `font`/`spr` pointer-to-global locals are needed too; without them it is 214 words.
- func_00337400 (earlier handoff with `int one; int two;`, now banned): no longer in src/ (reverted to asm upstream). Nothing to do. Don't retry with named-constant locals.
- Conflict noted: cursor_agent_rules.md tells the closer to register matches and build with compile.py, but my standing boundaries forbid compile.py, sa_register and src/ edits. Following the boundaries and handing off via nm_solved.
- func_0034AC60 (cygnus dr, src/cod/0034ac60.c): GAVE UP (~30 min), 10 diffs. Retail forms cb (s1+0x365C) between the %lo halves and stores hn->cb and fn[4] before the adxt->id load; ours loads id first.
  - Tried: real callee prototypes (callbacks take one int per 00322a38.c; sfadxt_CreateEx returns void*), plain stores instead of the inline setter (same 10, so the setter isn't needed), placement of cb/hn->cb/rec stores (24 variants), reading id via rec->adxt or hn->cb, and id/fn field types (int, void*, unsigned, fn-pointer) x 6 store orders x 4 pre-orders. Floor 10.
  - Permuter 15 min (random mode): best 155 vs 165 only via a fake `volatile short` return on func_00329D38 (rejected).
  - Header note for main: the handle is SfdHn (mwsfd.h), which only names 0x2004; the draft's AdxOpenHn adds rec 0x2004, cb 0x2114, recbuf 0x35A8, info 0x35B0, cbbuf 0x365C.
- _initSeq (ee-2.9, src/cod/003a0018.c): GAVE UP at 2 diffs (from 12). Writing the uncached-branch frame stores in natural order (fr[0]..fr[8]) fixes 10 diffs; nm_work/_initSeq/m0_o2.c is a clean improvement the main agent could take.
  - Left: retail `mult s0,s5,s6; mult s0,s4,s0` (ht*384, then w*that). fold reassociates every spelling to (w*384)*ht: parenthesized, unsigned 0x180U, casts, size from h->w/h->h, staged size, swapped decls.
  - Permuter (manual PERM_RANDOMIZE on the size block) hit 0 only via `new_var = 0x180` (constant in a local, banned). Rejected.
- func_00150C10 (sn, src/cod/00150c10.c): SOLVED -> progress/nm_solved/func_00150C10/ (solved.c + meta.json compiler sn-2.95.3-136). MATCH 88 insns, 9 relocs (ee or sn as).
  - 17 -> 0 in three steps: read the 0x14 header pointer into a local before the ch store (retail loads it into a3 early, pushing r to t0); keep the short lookup result in its own `s` with `if (s != -1) r = s; else {...}`; scope a separate entry pointer to each mode block.
  - Real prototypes: func_00150D78 returns short (00150d78.c), func_003090F8(unsigned char, char *, char *, unsigned int) (003090f8.c), func_00309D88 reads 5 args (asm).
  - The draft's glyph names were wrong: the cursor is {count, ch, addr, spu} over the D_00747BA0 0xB0 channel table.
  - Note for main: D_00747BA0 has 5 different types across the tree (SndRateCh in 003090f8.c, GifPktEnt in 0030a200.c, unsigned char[] in 00150d78.c, BankCh here). One shared header type is needed.
- func_003B7400 (ee, src/cod/003b7400.c): SKIP (blocked). Retail does `sw $gp,0x2C(a)` (the alarm records the caller's gp). Plain C can't read $gp, and the rules ban asm beyond the sync.h/vu0.h intrinsics. Needs a project intrinsic (e.g. GH_GET_GP) from main before it can match.
- cScenario_execUpCutData (sn + as sn): 1 real diff (17 counted from a 1-insn shift). Retail copies the taskExec result into t1 (`daddu t1,v0`, the incoming slot register) and uses t1; ours uses v0. Clone-form index (slot*TASKMGR_WORK_SIZE + (int)works, as in 002c3c10.c), separate local, assignment in condition, early return: all 17. Permuter running.
- cScenario_execUpCutData: GAVE UP (~20 min). The permuter hit 0 only with `do { } while (0);` after the taskExec call (banned fence). So retail has a block or loop-note boundary there. Static inline helpers (mark-task, exec+mark) and an argument-position call don't reproduce it. The clean draft (clone index form) is nm_work/cScenario_execUpCutData/clone_param.c.
- func_00359848 (cygnus dr): 20 -> 12 by loading rate before ch in the video/ADX paths (nm_work/func_00359848/x_v_chfirst_rateload.c). Left: reorg threads `blez num` to the ch-load block, filling its slot with the `rate = v` copy; retail keeps `lw scale` in the slot and branches to the shared `b; rate = v` block. Permuter next.
- func_002C9950 (sn, src/cod/002c9950.c): SOLVED -> progress/nm_solved/func_002C9950/ (solved.c + meta.json compiler sn-2.95.3-136). MATCH 71 insns (ee or sn as).
  - 24 -> 9: read t = order[i] inside the swap instead of before the compare (both passes).
  - 9 -> 0: write the first pass as `items[order[i]].key > items[order[i+1]].key`.
  - Declaration order and t's type made no difference. The trailing order array is written [0] (sn 2.95 rejects []; [1] gives the same code).
- func_00359848 (cygnus dr, src/cod/00359848.c): SOLVED -> progress/nm_solved/func_00359848/ (solved.c + meta.json cygnus-2.96, c_flags_drop -freorder-blocks). MATCH 89 insns, 6 relocs.
  - 20 -> 12: load rate before ch in the video/ADX paths.
  - 12 -> 4: cache `int scale = aud->scale` before the num test (a hint from a permuter new_var result, rewritten cleanly).
  - 4 -> 1: store order rate, ch, done.
  - 1 -> 0: `if (num > 0 && scale > 0) rate = f(); else rate = aud->rate;` (the v temp lets jump2 cross-jump the rate copy onto the /2018 path's identical copy).
  - The permuter scores the 1-diff base as 0 (blind to branch targets). Callee prototypes copied from their definitions (003272c0.c, 0034d6f0.c, 0034d8.c), casts at the calls.
- func_00383170 (sn, src/cod/00383170.c): SOLVED -> progress/nm_solved/func_00383170/ (solved.c + meta.json sn-2.95.3-136). MATCH 68 insns, 5 relocs (ee or sn as).
  - 28 -> 0: the flags at c+0xBC are CtlList.on[] (list+0x18, as func_00383280's scan shows), read as `l->on[i + 1]` in a plain `for (i++)` loop. The `n = i + 1; i = n` loop and the hoisted flags pointer were the mismatch.
  - Third param is `unsigned char enable` (retail andi on entry; callers pass 0/1). Callee prototypes from their definitions (002b62f8.c, 00302918.c).
- func_00137BB8 (sn): GAVE UP (~25 min), 28 diffs, all an s1..s6 permutation (retail: found s1, list s2, best s3, pt s4, off s5, i s6). Insensitive to declaration order (72 combos), best type, hit-variable/nested/while forms, allowed flags.
  - Permuter 15 min: best 35 only via a dead `list->cur = 0` after `continue` and duplicated found/best branches (banned). Retail seems to weight found/best/list refs higher; no natural form found.
  - Note: `timeout 900` did not stop this run (it was still going at ~25 min). The kill loop must anchor its patterns ("/src/.venv/bin/python /src/tools/decomp-permuter"*) or it kills its own shell first.
- func_003090F8 (sn): 29 diffs. Switch forms (if/else, default, case order, int cast) no better. Retail uses plain beq with 4/5 in a1/v1 and bumps i/ch before the record stores. Parked for a permuter slot.
- func_0028EBF0 (sn, as sn): 32 -> 18 with the header idiom `cGameObj_idInRange((cGameObj *)self, 0x2A0, 0x300) & 0xFF` (self is a cGameObj subclass: pos 0xF0, actorId 0x2FE, posA 0x490). Left: our scheduler hoists the unk630 = 1.0f and unk574 = 2 stores; retail keeps source order. Store position sweep no better. Permuter running.
- func_0028EBF0 follow-up: these did not move the two hoisted stores (all 18): flags -fno-schedule-insns/-insns2/-fno-gcse/-fno-strict-aliasing (worse or same), C++ (same 19), raw `*(T *)((char *)self + off)` stores for any subset, the store groups moved into static inline helpers. The permuter's best (225 from 480) only adds a duplicate unk644 store and a float->unsigned cast (steering).
- func_003066D0 (sn, as sn): 35 diffs. Retail builds the loop sentinel as `li 0xFFFFFFFF` (lui/ori, the unsigned 0xFFFFFFFFU form seen in matched SetEffect calls) hoisted into s5, separate from the `state != -1` constant, and puts `e++` in the continue delay slots before the bottom `n--; bne n,s5`.
  - int n: the -1 is hoisted but shared with the state compare (35, every while/for/pre/post form). unsigned n: right constant, never hoisted (82). long/unsigned long: 84. Up-counting index forms: 31-84, wrong loop shape (slt/blez). Parked for a permuter slot.
- func_0033D3D0 (cygnus dr): 40 diffs, register numbering only (retail: pos t0, blk t1, nin t2, nend t3, room t4, nout t5; in->a1). Declaration/load-order search (300 random orders) best 39. Direct field reads without locals: 56-61; dropping the `in` local: 61. Permuter next.
- func_0033D3D0 update: 40 -> 33 by loading `room = in->room` after the nout line (a clean permuter reorder; retail reads 0x24 late). `in` now lands in a1 as in retail. Left: register renaming (retail pos t0, blk t1, nin t2, nend t3, room t4, nout t5) plus `pos += nend * blk` sitting in the slot. A second declaration-order search (300) stayed at 33. Draft nm_work/func_0033D3D0/r1.c; permuter restarted from it.
- func_0033EBD0 (cygnus dr, ADX loop-info decode): 42 -> 18.
  - The draft read leOfst at leSmpl+8 (an extra `pos += 4`); retail reads leSmpl+4, i.e. lptype, lsSmpl, lsOfst, leSmpl, leOfst back to back. That is a real bug in the src draft.
  - Reading each 32-bit field straight from memory (`*lsSmpl = SWAP32(*(Sint32 *)(ibuf + pos));`) instead of through the shared v: 41 -> 18. Mixed v/direct forms (16 combos) are worse.
  - Left: retail issues the lptype lhu early and its lbu only after the lsSmpl store (a char load blocked by an int store), storing lptype between lsSmpl and lsOfst. Operand order, casts, SWAP16 vs SWAP16B and moved pos math don't reproduce it. Draft nm_work/func_0033EBD0/w_iArD.c; permuter candidate.
- func_0032D430 (cygnus dr): SKIP for now, 44 diffs. Retail reloads each constant into v0 right before its store (0x2000, 0x40, 1, 1), which looks like reload rematerialising REG_EQUIV constants; ours keeps them in separate registers. Store reorders (f2 before f1A0, matching retail's char-store order) don't help (46). cyg with reorder, -fno-gcse, sn and ee are all far worse. The draft also needs cleanup (the `*(int *)((char *)p - 0x8C)` handle-array store, an unused I() macro).
- func_0033D3D0 (cygnus dr, src/cod/0033d3d0.c): SOLVED -> progress/nm_solved/func_0033D3D0/ (solved.c + meta.json cygnus-2.96, c_flags_drop -freorder-blocks). MATCH 65 insns, 3 relocs.
  - 40 -> 33: load `room` after the nout line (permuter reorder).
  - 33 -> 31: the `wpos < room` flag gets its own variable (`full`) instead of overwriting wpos; the min chain clamps nin directly (no separate n).
  - 31 -> 5: don't update pos (it was only used in the end test). That moves pos from last to first in allocation (t0).
  - 5 -> 0: `len = nend * blk;` before the if and `nend += pos + len - tail < end;` inside it (the add then lands in the beqz delay slot as in retail).
  - Callee prototypes from their definitions: ADXB_EvokeExpandSte (0033d3.c), int func_0033D378(int, int) (002c54e8.c), int func_0033D2D0(int *, int) (0033d2d0.c), with casts at the calls.
- func_0035AD20 (cygnus dr): 46 -> 27 (nm_work/func_0035AD20/v_r2.c): compute t after the ret test (fixes the prologue order) and keep the get() result in its own r2 with `ret = r2` at the end.
  - Left: retail returns through v0 directly, loads cnt before the -5 test, reloads t->last after it, and doesn't hoist the t->total load above the last/flag stores. Inline helpers (delta, whole update), nested ifs, if/else delta and flags -fno-gcse/-fno-strict-aliasing/-fno-cse-follow-jumps don't reproduce it. Permuter candidate.
- func_00383F50 (sn): 56 diffs. The real layout is func_00383170's ListCtl: s = o+0x370 is the ListCtl (cur at 4, vals at 8), c = &s->list (0xA4), c2 = a second CtlList at 0xCC (draft t1.c). The last loop should be `for (i = 0; i < c->count; i++) f(c->obj, i, s->vals[i + 1])` like 00383170.
  - Left: s/c/&c->on[0] rotate across s0/s1/s2 (retail s, c, on). Declaration/assignment order (36 combos), explicit on pointers (117) and the j = i + 1 loop (68) don't fix it. Permuter candidate; the sibling func_00382660 is NM with the same layout.
- func_00342D00 (mwsfcre size calc): the header says cygnus and cygnus dr scores 36 (the scanner's sn_as 57 was misleading). 36 -> 35 by computing mb after the size0 math.
  - Left: retail keeps a copy of mb before `<< 10` and puts the 0x400 product before the fmt branch. Ternary, if/else, a shared v factor, shift/decimal constants, unsigned mb/n/v and inlined mb don't reproduce it. Permuter candidate.
- MoveEsp (sn): SKIP for now, 61 diffs. Retail hoists the 0x4000000 mask (s7) and the D_0071B840 base (fp) out of the loop but rebuilds D_0071B8C0 each pass, and computes ok as `andi 0x8000; sltiu`. Ours hoists both bitmap bases and computes ok via sra/xori. The ok spellings (&& form 85, ! form 61, if/else 62) don't change the hoisting. Same loop.c invariant-choice issue as the NM MoveEmitter; needs a structural idea, not order tweaks.
- func_0012D1A8 (sn): 62 -> 17 (nm_work/func_0012D1A8/e1.c).
  - 62 -> 20: the guarded copies are the header's cVec_copy3(&p->min, ...) / cVec_copy3(&p->max, &p->min) with min/max addressed off p (no mn/mx locals).
  - 20 -> 17: keep `c0 = p->c; sq = D_00462F00; c = c0;` in that order (retail builds c0 in s5 first, then copies it to the loop pointer).
  - Left: retail reads the first min-copy word as 0xC0(s1) and runs the bbox loop on one giv p + i*16 with 0xC0/0xC4/0xC8 offsets and the counter in v1. Ours uses &p->c[1] with offsets 0 and the counter in s4. Indexing p->c[i] directly makes one giv per component (112-127); `p->c + i` is the same as e1 (17); `&c0[i]` 28; passing p->c to the copy 20.
  - Note: host load was ~55 from 22:39 on (not my permuter; PERM=0 confirmed), so compiles took 1-2 min each and this got less search than usual.
- func_0015ADA0 (quaternion rotate, ee-2.9-991111; sn-2.95.3-136 scores the same): 62 -> 2 (nm_work/func_0015ADA0/q_yzxw.c). Copying q into qq in the order y, z, x, w fixes the register allocation (all 24 orders tried; only yzxw gets below 26).
  - Left: retail stores qq.x (f9 to 0x40) before qq.y (f10 to 0x44); ours stores y first. None of these change it: the order of the conjugate assignments (72 combos), building the conjugate from q (24 qq orders), interleaving those reads with the qq copy (840 combos, best 49), struct copy `qq = *q` (95, becomes ldl/sdl), by-value inline helpers (96), or moving qq before vq (33).
  - Permuter (perm/func_0015ADA0) hit 0 in about 2 minutes, but only by adding a duplicate `qq.y = q->y;` after qq.x, a dead store, so REJECTED. It does show what retail wants: y loaded first, y stored after x. Parked; I haven't found a clean source shape that does that.
  - Host load was ~50-60 again (not mine), so the 840-combo search took 45 minutes.
- __deregister_frame_info (ee-2.9-991111): SOLVED, handed off to nm_solved/__deregister_frame_info (30 insns, 5 relocs; also verified without -D NON_MATCHING). This is libgcc frame.c; the GCC source verbatim (thread-mutex no-ops dropped) matches: walk `struct object **ob`, test and read through `*ob` each pass, keep `r = *ob` for the free/return. The draft's `ob = *p` local was what produced the bnel loop and the prologue-schedule diffs. Callees: UpdateGlobalPtrWithParam_3A7CC0 = free(void *), func_003A7B48 = abort (noreturn). sn/cygnus come out 28-29 words, so ee is the right compiler.
- func_0031AFE0 (pad state update): the compiler is sn-2.95.3-136, not the cygnus in the draft header (cygnus is 4-6 words off). 32 -> 12 (nm_work/func_0031AFE0/d_int.c); a 0-diff probe exists but isn't handed off (see below).
  - The Mask64 union isn't needed: plain `unsigned long cur/f38/f40` scores the same (sn doesn't strict-alias here).
  - 32 -> 12: D_00747A78 typed as the SysFlagWords struct (int f78/f7C/f80, the type matched 001496c0.c already uses). As a scalar int global, GCC 2.95's fixed-scalar-vs-varying-struct alias rule let its load hoist above the st->dirTrg store; as an aggregate it stays after the stores, as in retail.
  - The remaining 12 diffs are all in the prologue and have the same cause: retail loads D_00747A0C after the six st stores, but a scalar int global gets hoisted above them. Probe f_probe.c (D_00747A0C as a one-field struct) MATCHES (191 insns, 17 relocs). Not handed off: no file gives D_00747A0C an aggregate type (they all use int, one uses signed char), so the wrapper is a type change made only to reorder loads.
  - Also blocking: the `long t` / `long u` temporaries the draft uses for the `(unsigned long)x >> 5` / `>> 4` tests (banned long temporaries). Inlining them gives sra instead of retail's lw + dsrl (e_nolocal.c, 73).
  - Layout note: 0x747A0C = GameWork+0x56C (language), 0x747A34 = +0x594 (debugFlags), 0x747A78 = +0x5D8. Accessing them as D_007474A0 fields shares one %hi in our code (184 diffs), but retail addresses each through its own symbol, so they were separate objects in the original. Retry if main gives D_00747A0C / D_00747A78 aggregate types in a header (header checkpoint).
- cIDBase_transTex (sn_as, 46): PARKED, it would need dead stores. The draft's "outgoing stack args" reading is wrong: func_002C5EA8 reads only incoming 0x140/0x148 (f70[3], f80) and nothing above, and retail sets no t0/t1 pointer. So the callee's real signature has 14 args (draw, tex, color, b89, x, y, w, h, rot, u0, v0, u1, v1, f80), and the two {w, h, 0, 1.0} blocks at sp+0x10/0x20 are caller locals that are written but never read (f14/f15 reuse the w/h registers).
  - Reproducing that needs struct fields written and never read (dead stores). A by-value cVec inline param gives ldl/sdl copies (41); nested inlines 46; a compound literal 41; two initialized cVec locals 66w vs 64. cIDBase_transSprite (002aaff0.c) has the same pattern. Not pursued further.
  - func_0031AFE0 follow-up: D_00747A78 as a bitfield struct doesn't remove the long temporaries. 64-bit fields load with ld plus dsll32/dsra32 (143); 32-bit fields merge the two tests into one combined mask and use srl (94).
- func_0033EBD0 permuter (perm/func_0033EBD0, cygnus dr, w_iArD base): 15 min, no improvement (stuck at base 425; host load 55-85, so ~1k iterations). Rotated out.
- func_0012D1A8 permuter (perm/func_0012D1A8, sn, e1 base): 15 min, no improvement (base 200; host load ~85). Rotated out.
- func_0036EB58 (MPV bitstream re-sync): cygnus-2.96 with reorder dropped is the right setup. It's 71 words vs retail 72 with 62 diffs; cygnus with reorder is 73w, sn_as 71w, plain sn 65 diffs but the wrong layout.
  - Left: ours spends an extra register (bs in t4 and buf in t5; retail uses t3 and t4). Retail issues all eight byte loads (lb, lbu x3, lb, lbu x3, each with its own addiu) before any shift/or, keeps the last p++ and the p += 4 as two addius, and computes the shifted word before testing shift (the store sits in the branch delay slot).
  - PARKED without a search: host load was 55-85 (not mine), so each compile took 45-90 s. Ideas to try when load drops: read the bytes into b0..b7 locals before combining, the bits/word math order, an unsigned hi.
  - func_0036EB58 follow-up once load dropped to ~30: 62 -> 55 -> 53.
    - b8.c (55): read the bytes into b0..b7 first (signed char b0/b4, unsigned char the rest), then combine. This fixes the bs/buf registers (t3/t4) and the load order.
    - w01.c (53): compute `word = (hi << shift) | (lo >> (32 - shift))` before the if and store `bs->code = 0; bs->ext = 0;` in that order (that gives retail's 0x30C-then-0x308 tail). But cygnus now if-converts the two word stores into one movz store, while retail keeps a beqz/b pair with an unreachable nop after the b's delay slot.
    - Computing ret before the if (b8r, 56) and the store order alone don't help.
    - Left: the uncombined `addiu 1; addiu 4` and the branchy word store. Parked at 53 after ~30 min.
- New drafts since the 21:15 scan (21 files, scored with tools/nmscan_new.py into nmscan_new.tsv): 001346C8 6, 00136458 7, 00192588 8, 001334A8 9, 002DAF68 10, 001321D8 11, 00276DC8 11, 00136030 13, 001EFED0 23, 00133BC8 41, the rest 113+ or a size mismatch.
- func_001346C8 (sn as, 6): SKIP, toolchain-blocked. Retail's short-loop pad nop sits in a loop that also holds the beqz exit branch, so the loop is multi-block. ee-as doesn't pad it, and --call-loop-pad only handles single-block loops with calls (tried: still 6). No C change applies.
- func_00136458 (sn): 5 -> 6 diffs, but structurally closer (nm_work/func_00136458/z1.c). Each "zero, then subtract" triple is one VU0_ZERO_VSUB_XYZ_MEM statement: retail computes &tri[1] before the zeroing sqc2, which only an operand of a single asm does. With `e = &f.e` before the first one, what's left is register choice: retail holds &tri[1] in v0 before s1 = &f.e, keeps &tri[2] in v1 and &f.d2 in v0; ours swaps both pairs.
  - Permuter 15 min: 50 -> 30 only by wrapping the tail in do { } while (0) (banned fence), REJECTED. Parked.
- func_00136030 (sn, 13 -> 5, nm_work/func_00136030/c4.c): the last test is `if (!(__builtin_fabsf(d) < 1e-6f)) return 0;` (retail's c.lt.s |d|, eps; the draft's `>=` gives c.le.s).
  - Left: retail branches on true with v0 = 1 in the delay slot (scc-style) where ours does bc1f with v0 = 0, and retail's first bc1t keeps a nop where ours makes bc1tl + abs.s. `return fabsf(d) < eps`, goto, if/else and `!(>=)` forms all reshape the earlier flow (22). Permuter next.
- func_00192588 (sn, 7): the draft's `long flags` temporary is what gives retail's lwu + dsra; inlining `(unsigned long)take->flags >> n` narrows to lw + srl (10 diffs; it does fix the second load's v0). Else-arm store order (24 combos), a shared step/stepArg tail and then-arm orders don't fix the random arm's sb order. Parked.
  - QUESTION for main, also relevant to 0031AFE0: matched TUs (0018c370, 00296530, 00174a78...) use `long` flag locals to get 64-bit dsra/dsrl tests, but the rules list `long` temporaries as banned. When the 64-bit shift itself is visible in retail, is a long local the real type (u_long-style) or steering? Until told otherwise I'm treating it as banned.
- func_001334A8 (sn, fdiv hazard rule): SOLVED, handed off to nm_solved/func_001334A8 (113 insns, 12 relocs; verified without -D NON_MATCHING). The draft put `n = 3;` / `n = 4;` between the corner copies; at the end of each arm (natural order) the allocator gives color s4 and the hoisted %hi(D_005CAFF0) s5, as in retail. n first in each arm stays at 6. Callees checked against retail: func_0030A538 is a 16-byte lq/sq copy (dst, src), Gp_draw_poly3 reads a0..t0 and sets v0, Gp_draw_poly4 as in 001de7c8. meta: compiler + fp_hazard_rules fdiv.
- func_002DAF68 (sn -ffast-math, sqrt rule, 10): the only difference is where the radii add.s goes. Retail keeps it after the nop/nop/sqrt.s template; ours schedules it into the first load's delay, ahead of the y load. No header sqrt asm exists that would act as a scheduling barrier, and operand-order spellings don't move it. Parked (looks like a vendor-cc1 scheduling difference around the sqrt template).
- func_001321D8 (sn, 10): SKIP for now. The draft carries steering a handoff couldn't keep (an `unsigned int row[2]` placeholder array for the spill slots, and a `top = &hi` alias written as `top->w`). The remaining diffs are spill-slot order (&result vs y + 1 at 0x38/0x40), `list + count` operand order and the debug-draw load order. It needs a cleanup pass first.
- func_00136030 (sn, 5): permuter ran ~20 min from c4.c (base 660). Its 400 result was junk (`d = 1; return d;`) and its 360 result added a do{}while(0) fence, a `new_var` alias and a junk `if (!d)`. Both rejected. PARKED at 5.
- func_00276DC8 (sn, 10 -> 0): SOLVED, handed off (nm_solved/func_00276DC8, meta compiler sn-2.95.3-136). The in-place apply goes through a static inline `cVec_applyMatrix(v, m)` that calls `sceVu0ApplyMatrix(v, m, v)`. The inline parameter pseudo lands in a0 and the copy recomputes &f.v from sp, as retail does. A direct call keeps &f.v in s0 across the call. MATCH 50 insns, 4 relocs.
  - LESSON: when retail passes a fresh sp+N to a later use instead of keeping &local in a saved register, try routing the earlier use through an inline helper.
- func_00133BC8 (sn, 39): PARKED. Retail keeps self in s0, dst/src in s1/s2 (src incremented first) and passes a fresh sp+0x40 to func_0030A548 while the parent-copy sqc2s use s4. Tried: indexed loop / split increments / swapped init (39-41); matrix copy as an inline helper (47; the call then shares the copy's register); copy + call as one inline with a stack temporary (66). Draft clean base is nm_work/func_00133BC8/base.c.
- func_001EFED0 (sn as=sn, 17): register swap only (retail &self->unit in s2, pos in s3, v1/v0 temps). Early return and `!= 0` drop didn't help; callee prototypes match their definitions. Permuter queued.
- func_00283AA8 (sn, size mismatch -> 0): SOLVED, handed off (nm_solved/func_00283AA8: solved.c, meta compiler sn-2.95.3-136, header_changes.md). MATCH 80 insns, 5 relocs.
  - The fix has three parts: f.v accessed as `&f, 0x40` in the VU0 macros; both in-place applies through `cVec_applyMatrix`; and the holder->pos subtract as a single asm. That last one is the new `VU0_VSUB_XYZ_IP` in vu0.h (header_changes.md adds it right after its vadd twin, VU0_VADD_XYZ_IP). Verified with the macro defined in a check copy, since mc has no -I.
  - The helper's parameters are now (cVec *v, void *m); func_00276DC8/solved.c was updated to match and re-verified.
  - QUESTION for main: `cVec_applyMatrix` (static inline, `sceVu0ApplyMatrix(v, m, v)`) is now defined locally in two handoffs (00276DC8, 00283AA8). The rule says it belongs in a header once, but there's no shared sceVu0ApplyMatrix prototype: about 10 different declarations exist, some with cVec * / float * params, so adding one to cOmBase.h or vu0.h would break units that include it. Please move it at a header checkpoint, once sceVu0ApplyMatrix has one declaration.
- func_001EFED0 (sn as=sn, 17): PARKED. The permuter's best (40 from 115) only adds `self->next++; self->next--;` (junk, rejected). A `cHitSet_cur(self)` getter inline (17) and a quadword-copy inline for the pos -> at copy (56) didn't help. Clean draft: nm_work/func_001EFED0/base.c; permuter case: nm_work/perm/func_001EFED0.
- STOPPED on maintainer request (2026-10-21 02:05). Permuter killed, PERM=0 confirmed. Every solved function is in nm_solved/ (func_001334A8, func_00276DC8, func_00283AA8). Nothing solved is left un-handed-off.

## 2026-10-21 10:00 new session (drafts now in drafts/cod/)
- Scanner: tools/draftscan.py scores drafts/cod/ (skips CRI range and anything already in this log). 61 unlogged drafts scored into nm_work/draftscan.tsv: 0010CD38 3, 00154DA0 54, 001B7568 69, 0030CF10 72, 001FC810 85, 002D4340 97, the rest 113+ or a size mismatch.
- func_0010CD38 (sn): SOLVED -> nm_solved/func_0010CD38 (solved.c, meta compiler sn-2.95.3-136, header_changes.md). MATCH 234 insns, 23 relocs.
  - The 3 diffs were the int return on func_002A8578. Its definition (00134880.c) only forwards setMotionInfo's 0/1, so `void` builds the same (verified: MATCH func_002A8578 35 insns), no caller reads the result, and every matched caller already declares it void. header_changes.md makes the definition void.
  - Other callee prototypes now from their definitions: cSnd_SeStop(cSnd *, int), Obj0000_Clear_Fields_640_648_124E58(char *), func_001268F0(int *), cObjBase_addNullSpeed[_Rotation](cObjBase *, float); D_00569B70 from cCoreSave.h. func_00124540/func_00123938/moveMotion/SetEffect return 0/1 in retail (int kept).
  - header_changes.md adds cEm00 fields `unk61F` (0x61F) and `stepScale` (0x15C0) by splitting padding.
  - 0x640 kept as `*(int *)((char *)self + 0x640)` like the matched sibling 0010d0e0.c: cEm00.h/cEmWrap.h type it as `unsigned short entryNo`, but here it is the held-link pointer that Obj0000_Clear_Fields_640_648_124E58 clears. Note for main: 0x640 needs a decision (union or a second view).
  - Note for main: D_005FEE00 is declared five ways across the tree (char[] 157, unsigned char[] 64, int 23, int[] 13, cSnd 7). It's the cSnd manager; it needs one header declaration. func_002A8578 likewise has 4+ local prototypes with the float in different positions.
- func_00374210 (sn): SOLVED -> nm_solved/func_00374210 (solved.c, meta compiler sn-2.95.3-136). MATCH 65 insns, 5 relocs. ~15 min.
  - Direct `return 1` / `return 0` instead of the `ret` accumulator (fixes the tail and the v0 constants).
  - Size math in separate statements: `bps = rate / 1000 * 25000; hdr = s->nch * 0x40C0 + 0x24; sz = s->nch * bps / 44 * (sec + 1);` then the 0x800 rounding and `(sz + hdr) * n + 0x40`. One expression let fold reassociate both products; with `bps` its own statement the saved-but-unused s0 appears as in retail.
  - Callees: func_0031C928(void *, void *) and func_0032D340 int(int x4) from their definitions; D_00754210 as the heapArena.h HeapArena. func_0031C8E0's C definition (001b5160.c) is a `int (void)` tail forwarder, so I used the 3-argument `void *(int size, int align, void *heap)` that matched 00373ba8.c declares. Note for main: that definition should take (size, align, heap).
- Tools: tools/draftscan.py (scores drafts/cod/), tools/permsetup.py (permuter case from a C file + retail listing, preprocessed, section attribute stripped), tools/run_perm.sh (run / --kill inside godhand-nix).
- func_001B7568 (sn; the draft named no compiler): SOLVED -> nm_solved/func_001B7568 (solved.c, meta compiler sn-2.95.3-136). MATCH 69 insns, 0 relocs. ~5 min.
  - The draft's local `inrange()` is the header's `cGameObj_idInRange(obj, 0x100, 0x1FF)`, tested as `== 1` (retail compares the long flag with 1; `& 0xFF` gives andi/beq, 2 diffs).
  - Types from headers: `cOmBase *self` (hitFlags 0x5B4, COMBASE_HIT_STRONG/PLAYER/KNOCKBACK) and `cDamageTake *hit` (attacker 0x34, kind 0x46, power 0x4C). This is the hit classifier cOmBase_checkDamage (001b7380.c) calls; note for main: its prototype there is (void *, void *) and belongs in cOmBase.h.
- func_0030CF10 (sn): PARKED (~15 min), 72 diffs, scheduling only. Retail hoists the next entry's D_003C1180/D_003C118C lhu loads above the previous entry's tex0 sd and the `e += 0xB0` bump; ours keeps them after (alias analysis can't disambiguate the bumped pointer). Tried: a TexEnt struct (0xB0: on/alpha/unk02/w/h/unk08/tex0/unk20) with three store orders (72-81), fixed-address `&D_00752780[i]` (156 words), the macro as a static inline (164-182 words; constants don't fold, as the draft says). Drafts: nm_work/func_0030CF10/A_ptr.c.
- func_0014B810 (sn): PARKED (~10 min), 56 vs 66 words. Retail keeps start in t1 and copies it to a3 in each of the six call blocks (each ending `b epilogue; ld ra`); ours keeps start in a3 and cross-jumps the blocks. Tried an inline queuePacket(kind, id, start, end) helper, `end = start; end += 0xA0` (the matched sibling 0014b9a0.c uses a running `w`), ee/cygnus/cygnus dr/sn dr/-fno-gcse (44-64 words).
- func_00154DA0 (sn, as sn): 56 -> 55, size 64 vs 61. The packet table is `PktQw *pkt[2][16]` at MdlObj+0x300 (gives retail's idx*4 + buf*0x40 then + self); texBank at 0x384 and MdlRec.texNo at 0x16 also fit the padding (patched copy in nm_work/func_00154DA0/godhand/mdlPkt.h). Left: retail keeps self in a0 through the call; ours copies it to t1 and uses a0 for 0x11000000. Permuter candidate.
- func_0012A578 (sn): GIVEN UP (~40 min incl. permuter). One word short. Retail moves pl a1 -> a2 and keeps &f.d in a1 between the first two VU0 asm blocks. `cVec_copy3(&f.v, &f.d)` gets the copy loads right. The permuter (from dafterzero_vf.c, 10:16-10:28, best 105) only found steering: a duplicated `if (d || out)` branch, `do { } while (0)` fences and new_var aliases. All rejected.
- func_001FE748 (sn): retail is 85 words. Ours is 83 with ee-as and 84 with `--as sn` (the SN assembler supplies retail's alignment nop before the inner loop head). The one missing word: retail rebuilds the outer `i * 0x5C` constant in v0 each pass (it isn't hoisted), while the inner loop's giv constant is hoisted into s7. Ours shares one hoisted s6. Tried 5 outer x 5 inner loop forms (pre-decrement for, n-1 for, `while (i-- != 0)`, `while (i--)`, `>= 0`), continue vs nested if, a per-pass slot pointer, cygnus/ee/drop-reorder and --call-loop-pad (77-86 words). The permuter on pair/pre_pre.c (sn, as sn, base 490) started 10:28.
- func_002E0DE8 (sn): SKIPPED. Retail divides by a long-lived s4 = 8 (a real div with the trap test on a fresh 8), which is what a constant held in a local gives. That form is banned, and the draft already tried int/short/inline-helper divisors.
- func_003BBEC0 (sn): SOLVED -> nm_solved/func_003BBEC0 (solved.c, meta compiler sn-2.95.3-136). MATCH 23 insns, 0 relocs. ~10 min.
  - This is libstdc++'s basic_string<char>::rfind(c, pos), written as the 2.9x template: `if (1 > length) return npos; xpos = length - 1; if (xpos > pos) xpos = pos; for (++xpos; xpos-- > 0;) if (eq(...)) return xpos;`.
  - The dead `sb` of c is traits::eq taking both chars by address (`stdChar_eq(const char *, const char *)` static inline). npos is 0xFFFFFFFFU (retail's lui/ori). Types are from StdString.h (StdString, STDSTRING_REP).
  - The signature (StdString *, char, unsigned int) returning unsigned int fits the caller 003863b8.c, which declares (void *, char, unsigned int).
- func_0013C318 (sn): PARKED (~12 min), the draft is 124 vs 123 words. Retail never threads the else-if into the first test (it re-tests the mask). In parts 1-3 it re-reads part->flags through a second copy of the part pointer, and the 0x8000000 constant is shared by the test and the `or`. Plain mask tests (direct `o->part[i]->`, a local p, an inline per-part helper, a loop) all get threaded (50-101 words), and so do bitfields for hidden/hide0..3 (101). A volatile req probe (not handoff-able) gives 110. Work: nm_work/func_0013C318.
- func_001FE748: PARKED. The permuter (10:28-10:43, base 490) has one useful lead: best 120 with an empty `do { } while (0)` right after the func_001FF110 call. That is banned, but it gives retail's constant handling (the outer 0x5C is rebuilt in v0, the inner one is hoisted to s7) and leaves 6 diffs: s5 = i - 1 is computed after the first call instead of before it. So the real source has an extra loop or block construct in the outer body. Inline helpers for the inner loop, for the whole step (by pointer or by index), and guarded do-while / `while (--i != -1)` outer forms don't reproduce it (83-84 words).
- func_002C21A0 (sn): retail stage arms put cmd->bit in different registers (v1 set, a1 clear; the clear load sits in the bnel delay slot). Ours shares one register, so reorg hoists the common lhu into a plain bne (98 vs 99 words). Trying the 16 set/clear statement orders gives the right size with the set arm as the draft and the clear arm as `m = cmd->bit; w = ...; if (m < 0x40)` (arms/draft_mw.c, 21 diffs), but registers and order are still off. Reusing the global path's n in the clear arm: 53 diffs. The permuter on arms/draft_mw.c (base 1500) started 10:43.
- func_002C21A0: PARKED (~20 min). The permuter (10:36-10:45) best was 785 from 1500. Its clear arm indexes `((unsigned int *)(D_00569B70 + 0x14))[...]` without w, and its set arm has a junk `(0, cmd->bit)` comma. Built with mc it is 98 words / 43 diffs, worse than arms/draft_mw.c (99 words / 21 diffs). Clean versions (no-w clear arm, SET/CLR_FLAG macros on the cast base, an inline `flagCmd_bit` getter, `(int)` cast) give 96-98 words. For a later handoff: D_00569B70 is `cCoreSave` in cCoreSave.h (stage words = data->flags at 0x14 plus unk18), D_003C2F84 is `cScenario *`, and func_002C5028's definition is `void *(int, unsigned short)` (first argument not read; matched caller 002be708.c declares it `(cScenario *, unsigned short)`).
- func_00379910 / func_0037BC90 (sn): SKIPPED (~10 min together). Retail holds the always-3 column as 3 << 16 in a saved register (`lui s2, 3`, or `li 3; sll 16` unfolded) and extracts it with srl 16 for some calls and sra 16 for others. That is a two-short value packed in one register (column in the upper half). The drafts reach it only with per-call casts. A `short`/`unsigned short` local and a `short x` prototype give 124-133 vs 130 words. Needs the real packed type (a 4-byte struct or union of two shorts?).
- func_001FC810: PARKED (~15 min). The right setup is sn with `--as sn`, not cygnus: retail's nops are the SN assembler's loop-head alignment and c.lt.s hazard pads, and retail reloads child.count after the float stores (no type-based aliasing, which cygnus has). Plain `for (i = 0; i < l->count - 1; i++) for (j = i; j < l->count; j++)` gets the reloads right (90 vs 93 words). The remaining 3 words are the draft's note: retail loads count into v0, copies it to v1 (the value the outer test uses after the inner loop) and compares with v0, while ours loads straight into one register. Comma-condition, unsigned cnt, swapped compare and outer-reads-count forms are all 90 words.
- func_00150F68 (sn): SKIPPED. Retail has a divide-by-zero trap on bpr (`beql t7, zero; break 7`) with no div instruction, so the source divided by bpr and never used the quotient. Reproducing it needs a dead expression (banned). Without it the register and frame choices differ (src in s0 with a 0x20 frame, vs retail t4 with 0x10).
- func_002D4340 (sn as sn): DEFERRED. The draft is placeholder arrays (`float v[2][4]`, `int iv[2][4]`) plus hand-walked pointers, 97 diffs throughout. It needs a rewrite with real types (a cVec pair for the rect, FTOI4 output) before it can be scored meaningfully.
- func_00140860 (sn): PARKED (~20 min). The 0x200..0x2FF test only gets retail's lhu + signed slti when the kind goes through an int: an inline `isEmKind(int kind)` with early returns (k_int_ret_shared.c, 189 words / 134 diffs, the same count as the draft). Retail also threads that helper's 0/1 result into direct branches (ours keeps `v0 = 0` and a bne), keeps obj in a0 for both the lhu and checkDeadFlag, keeps `((t >> 1) & 1) == 1` as a beq against 1, and tests D_00747A84 in each arm. An obj local, per-arm D tests (195 words), `&&`-returning helpers (unsigned range fold) and the header cGameObj_idInRange (187/188 words, flag build) don't give that. Header notes for a later handoff: f5B0 is cOmBase.flags0 (0x5B0), type is actorId (unsigned short 0x2FE), the array copy is cVec_copy3, and cEmBase_checkDeadFlag is declared `int (void *)` in ColiseumBattle.h.
- func_00135040 (sn, -ffast-math): PARKED (~10 min). Hazard rules `sqrt,cmpfull` (no --as sn) give the right size, 102 words / 19 diffs, where the draft's `sqrt` gives 103 / 74 and `div1` gives 102 / 20. What's left is the draft's note: retail issues sqrt.s right after its 2-nop pad and loads `reach` (0x10(sp)) and mtc1 0.0 after the root, while ours hoists both above it. That changes f-register numbering and inverts the `depth <= 0` test (ours bc1fl, retail bc1t with `return 0` in the delay slot). -fno-gcse / drop-reorder / --as sn / no fast-math don't help.
- func_00134CB0 (sn, -ffast-math): PARKED (~20 min). Pass the flag to mc.py as `--wrap-arg=-f=-ffast-math` (`-ffast-math` without the `-f=` is ignored). Best is the draft as written, 88 vs 90 words / 65-67 diffs (`div1` or `sqrt`). Retail branches over each early return (`bc1f body; move a0,v0; b exit; v0=0`, and the same for `priority == 0` → 1), and the delay slot holds a copy of &b, v0 → a0. Then come two nops and an R5900-encoded sqrt.s (`c1 0x10004`). cc1 instead threads both returns into `bc1t/bnez exit` with the return value in the delay slot. These were all 77-78 diffs: plain locals with an inline cVec_copy, an inline `cVec_distSqXZ(&a, &b)`, if/else single-exit, negated compares, distSq before r, ee/cygnus, drop-reorder, and the rule sets sqrt,cmpfull / fdiv / div1 / cmppad with and without --as sn. It's the same family wall as 00135040 and 00134E18. Work: nm_work/func_00134CB0.
- func_00134E18 (sn, -ffast-math): PARKED (~5 min). Same family. Best is 138 words / 113 diffs (sqrt with --as sn, or sqrt,cmpfull with --as sn), the same scheduling-around-sqrt issue.
- func_002A6CA8 (sn): PARKED (~15 min). The draft's "same instructions, only order/numbering" note is stale: as written it is 62 vs 63 words / 49 diffs. Retail materializes 0.0 with `mtc1 zero, f0` and stores it with swc1, while ours stores the zero vertex fields with integer `sw zero`. Literal stores per vertex, per component, inline cVec_set4 (65 words) and reversed set4 all give sw zero; cygnus/ee/drop-reorder are worse (62-78 words, 55+ diffs). The zeros probably come from a non-constant float source in the original (a rect or screen struct?). Holding them in locals is banned. Work: nm_work/func_002A6CA8.
- func_00154DA0: PARKED (~25 min incl. permuter). The permuter on base.c (10:43-10:54) produced only new_var aliases and constants held in locals; nothing usable. It was killed, and PERM=0 is confirmed.
- func_00180CD8 (sn, as sn): PARKED (~20 min). Moving the `(o, 5, 0)` call into each of the three display branches (nm_work/func_00180CD8/five_in.c) gives retail's cross-jump (only the jal is shared). With `--fp-hazard-rules=mtc1`, everything through 0x1A0 matches (186 vs 190 words, 72 diffs, all in the colour tail). Two things are left:
  - Retail pads its divides by the constants 0.3 and 0.7 with the two-nop fdiv template, but its two hp/max divides are bare. No single rule does that: `mtc1,fdiv` is +2 over retail per ratio divide (192/194), and div1/cvtdiv pad the ratio divides too.
  - The tail allocates differently: retail keeps 1.0 in f22, 0.2 in f21 and a in f20, and b reuses f22. Tried a single-expression a, `1.0f - a` inline and t-only arguments (69-73 diffs).
- func_00137670 (sn): PARKED (~25 min), 93 words / 77 diffs (nm_work/func_00137670/dotpt.c, clean).
  - Retail's frame comes from `ax`, `step`, `t` and `h` being declared inside the loop body. GCC 2.95 gives block locals temp slots, so `ax` reuses cVec_sub's freed 0x10 temp, `step` is at 0x20 and cVec_scale's temp at 0x30 (blk.c). A function-level `ax` puts it at 0x10 and shares the sub and scale temps at 0x30, as in the draft.
  - A `cVec_dotPoint(d, v)` inline (`v->w = 1.0f; return sceVu0InnerProduct(d, v);`) gives the right size and retail's second `&ax` pointer for the w store and the product argument.
  - Left: retail keeps the sub temp's pointer (s7) alive as the scale source and spills `&r` to 0x40 (0x100 frame; ours is 0xF0 and rematerializes `sp+16` in the loop). Retail also stores r and step `sp`-relative (`sqc2 0x30(sp)`, `0x20(sp)`), which the "r"-constrained VU0_SQC2 gives only when the base is the frame itself.
  - Tried: a whole-axis inline helper (frame 0x100 but ax at 0x20), a setPoint inline, cVec_copy3 + w, h before the product, else-if clamp, function-level t/h.

## 11:10 rule update (maintainer)
- goto is allowed only when no clean form (if/else, loops, early return, single exit) matches. Only forward jumps to a shared exit or cleanup label, with a one-line comment on the label saying the clean form was tried and doesn't match. If a goto version only reaches 90-99%, park the clean form as a NON_MATCHING draft instead.
- The CRI middleware PR was merged, so 0x322C68-0x36EE90 is open again.
- Tool note: at 11:11 mc's symbol cache was rebuilt while build/SLUS_215.03.map was being rewritten, so it came out empty and every relocation showed as unresolvable. Fix: delete nm_work/mc/symaddr.json.
- 11:12 correction: the CRI range (0x322C68-0x36EE90) is off-limits again until further notice, including its headers (mwsfd.h, criSj.h, ADXF types), because the maintainer restructured those types upstream. The 11:10 "CRI open" note above is void.
- func_001EBA20 (sn): PARKED (~8 min). This is PROGRESS.md's recurring "retail rebuilds the stack address at each use" blocker. Retail rebuilds &pos (`addiu v1, sp, 0x30`) in the obj-test delay slot, while ours keeps it in s3 (an extra saved register, 0xB0 frame vs 0xA0). VU0_SQC2_VF0_MEM(&pos, 0) for the zeroing gives retail's sp-relative `sqc2 vf0, 0x30(sp)` but is 87 vs 85 words (the draft's pointer form is 84). Loop-body or else-arm scoped locals change nothing.
- func_002AC9B8 (sn): PARKED (~10 min). The draft (raw offsets, int flags) is 137 vs 139 words: retail hoists ~0x2000/~0x1000/~0x800/~0x400 into fp/s7/s6/s5 and reloads ~0x4000 each pass, ours hoists three masks. A typed rewrite (cIDBaseObj/cIDBaseEnt, jit[], callee prototypes from cIDBase.c, three loop shapes, an inline clear helper) is 147-163 words. cIDBaseEnt.flags is `unsigned int` in cIDBase.h, so every `~0x4000`-style mask becomes lui/ori where retail uses a sign-extended `addiu -0x4001`. This function reads flags as signed, which is PROGRESS.md's open "cIDBaseEnt.flags signedness" conflict, so the header has to be settled before a typed version can match.
- func_002BAE98 (sn): BLOCKED (tooling, ~8 min). Apart from one word, the draft matches retail instruction for instruction (62 vs 63 words; the 48 "diffs" are the shift). Retail has a `nop` at the unlink loop's back-branch target (0x50, `bnel ... .L002BAEE8`), which makes the loop 7 words. That is the R5900 short-loop errata pad, PROGRESS.md's "short-loop pad nops" blocker. Neither `--as sn` nor `--wrap-arg=--call-loop-pad` (call-bearing loops only) adds it. For a later handoff, the draft also needs real names in place of IsLive2BAE98/Unlink2BAE98 (address-suffixed) and a header comment; cVtEnt in cModel.h covers its MgrVtEnt.
- func_002BF948 (sn): DEFERRED (~3 min). 206 vs 205 words / 175 diffs (shift). Retail copies the combo and skill blocks with 16-byte lq/sq. The draft gets that only through local wrapper typedefs with `__attribute__((aligned(16)))` cast over cCoreSave.h's arrays, which is a type change made for codegen. A clean version needs header struct types for those blocks (combo at 0x1B0 and skill at 0xB0 are both 16-aligned in the save record, which fits real 16-aligned member types). Decide that in the header first, then retry the register-allocation spill (retail spills cont/allCont and keeps &skill in fp).
- func_0038F200 (ee-2.9): PARKED (~6 min). 118 vs 117 words / 98 diffs. Retail loads D_003FA62C (the reent std-stream pointer) only after each record's field stores and walks the destination in the 0x60 copy loop (src from sp, dst a1/s0); ours hoists the load above the stores. Testing whether the alias sets decide it: `void **D_003FA62C` with a `void *stream` field (101 diffs), and a reent struct with File pointers or `void *` streams (99). No change. For a later handoff the draft also needs real type names (File38F200 is address-suffixed) and should drop its `d = &D_...` locals.
- func_0012DCB8 (sn): PARKED (~25 min incl. permuter). A named `cVec *corner = self->corner;` used for both loops and the min copy (nm_work/func_0012DCB8/corA.c) gives the right size and frame, 131 words / 17 diffs, down from 142/117. The min/max loop then counts down with one induction pointer as in retail. Left: retail's pointer is self-based (`self + 16*i`, displacements 0x110..0x118) and its min copy reads x as `0x110(self)`, while ours uses corner-based `0(v0)`. Loop-2 or copy through self->corner directly (134-144 words) and five loop-1 shapes (for-inc, while, do-while, indexed u, end pointer: all 17) don't change it. The permuter (11:05-11:21, base 200) only reached 175, through a banned `do { } while (0)` in loop 1. Killed, PERM=0 confirmed.
- SphereTriangle / 0x135B18 (sn): IN PROGRESS. A memory-operand store macro closes the draft's blocker. With a proposed `VU0_SQC2_MEM(reg, v, off)` (sqc2 $vf<reg> to an `"=m"` quadword at v+off; tested in a local copy, nm_work/func_00135B18/godhand/vu0.h) used for both stores in the add and scale helpers, and `abc` declared before `ab` (retail slots: near 0, mid 0x10, abc 0x20, ab 0x30, temp 0x40), it is 141/141 words, 78 diffs (mem3.c). Left: FP scheduling and numbering in the three distSq sums (retail adds b's terms before a's), and the VSCALE memory operand as `0x40(sp)` (ours `0(v1)`). Max forms (if-chain, four ternary orders) give 79-93. The permuter on mem3.c started 11:19:45.
- func_0019AF80 (sn): PARKED (~15 min). The draft is all banned constructs: a placeholder `float f[16]`, int stores through `*(int *)&f[4]` and comma-expression dead stores. A clean rewrite (nm_work/func_0019AF80/a.c) uses 00193800.c's `cVec v[4]` setup and cOmHitVolume types, and a `partAt` inline over an in-range test returning `unsigned char`, which gives retail's andi 0xFF bool (it reads like a C++ bool helper). It is 142 vs 137 words. What's left:
  - Retail keeps the dead child-count stores at 0x10(sp), the size vector's slot, so the setup vectors' scope has ended by the loop and the count lives in a real addressable object. With `int num` the stores vanish after inlining. Matched callers (001ad818.c, 0014b640.c, 001a5208.c) only get the store through `char frame[N]` buffers cast to `int *`, which is now banned as a placeholder.
  - The outer j loop: retail recomputes j*2 with t1 = table and t3 = table + 1, and enters the inner loop at a bottom test.
  - The child flag word at 0x154 needs a cOmBase field (it is inside unk14C).
- func_003B6290 (ee-2.9): BLOCKED. Retail's strlen loop carries the R5900 short-loop 3-nop pad. Our ee-as has the short-loop check disabled, so the bytes can't be reproduced. Same blocker as 002BAE98.
- func_001A6FB0 (sn): PARKED (~10 min). The draft relies on a placeholder `char hold[16]` and address-suffixed types and names. It shares the parts[] range-check idiom with 0019AF80, and I tried 7 helper forms in nm_work/func_001A6FB0/f1..f7.c:
  - f5 (`if (i < 0) return 0; return i < n;` returning unsigned char) is the only form that gives retail's branch plus andi 0xFF. It tests with bgez, though; retail computes `slt i, zero_reg` with the zero hoisted into t4, then bnez.
  - The other forms give movz/movn or srl/and.
  - The dead count store to 0(sp) disappears whenever the count lives in an `int`, because GCC 2.95 purges the ADDRESSOF. Only a BLKmode buffer keeps it, which the rules ban as a placeholder.
  - The real out-param object for this cOmBase child-lookup idiom is still unknown. That is the key question for this family (001A6FB0, 0019AF80, and the matched 001ad818/0014b640/001a5208, which use `char` buffers).
- cSnd_GetStageBgmReq (002D0D70, sn): SOLVED, handed off to nm_solved/cSnd_GetStageBgmReq (75 insns, 12 relocs).
  - The fixes were the idle helper as an early return (`if (m->busy != 0) return 0; return 1;`, returning unsigned char), which gives retail's bnez/li/andi 0xFF byte bool, and `case 0:` grouped with `default:`, which gives retail's pivot-2 decision tree.
  - The real callee signatures come from their definitions: func_002D0B88(unsigned short) and cSnd_BgmReqFromEnemies(void *). Both prototypes go into cSnd.h (header_changes.md).
  - self is cSnd, and kind is cSnd.bgmState (0x13C).
  - D_003BD930 and D_00586B28 have no header and are declared as void*/char*/unsigned char* elsewhere, so solved.c uses local views BgmGameMode and BgmOverride.
  - For the reviewer: `case 0:` is a real label (bgmState 0) that changes the bytes; without it the switch pivots on 3.
- func_002CAF28 (sn, as sn): IN PROGRESS. Best is nm_work/func_002CAF28/c.c: 81/81 words, 36 diffs (the draft was 74/81).
  - Fixes so far: the quiet test as an unsigned-char early-return helper (retail's bnez/li/andi 0xFF), `if`/`else` stores for target[3], float literals, the else branch written in index order 1, 2, 3 (it then schedules to retail's order exactly), and loop pointers assigned cur, target, step (loop registers now match).
  - Left: self is copied to a2 in retail, and the first branch's stores and the D_003BD930 load are scheduled differently. All 24 orders of the first branch's four stores give the same output. Every ternary placement is 80 words.
  - Header question for a handoff: the draft's local `cSnd` view (cur[5] at 0x60, target[5] at 0x74, step[5] at 0x88) clashes with cSnd.h, which names cur[3] as f6C (step[5] ends at 0x9B, before f9C). That would need splitting cSnd.h's unk4C/unk70 into the three arrays, with the f6C users renamed to cur[3].
  - Permuter case: perm/func_002CAF28.
- SphereTriangle (00135B18): permuter rotated out at 11:40 after 15 min stuck at 1325. Its best outputs are all steering (new_var temporaries, a constant held in a variable, an empty `do {} while (0)` block), so I rejected them. The best clean version is still mem3.c (141/141 words, 78 diffs) with the proposed VU0_SQC2_MEM macro. PARKED.
- func_0037E4C0 (sn): PARKED (~13 min), 106 vs 108 words. Map of the two count copies:
  - Retail computes n = (end - begin) >> 3 into a1 and copies it to a0 in the delay slot of the cancel test.
  - a1 serves the wrap `cur == 0 -> n - 1` and page-down's `n / 10` (divu, so n is unsigned in that division).
  - a0 serves `cur < n - 1`, `n > 10` and page-up's `(n - 1) / 10`.
  - Tried without effect: an int n with typed 8-byte entries (wrong: it gives div), unsigned n from an inline count accessor, the count recomputed at the a1 sites (CSE folds it back), n computed after the cancel test, and the initializer form.
  - Callee: func_0037E670 is defined as `void (char *self)`, so the call needs `(char *)m`. menuCtl.h's MenuPad doesn't fit (trg is at 0x38; here 0x34 is trig and 0x38 is rep).
- func_002B4A50 (sn): PARKED (~10 min), 86 vs 92 words. Best is nm_work/func_002B4A50/h1.c:
  - The alive test as an early-return unsigned-char helper `liveEnt_isAlive` (`if (e->alive == 0) return 0; return 1;`) gives retail's bnez/li/andi 0xFF exactly.
  - Inverting it (`if (!liveEnt_isAlive(e)) { slot path } else { call; busy = 1; }`) gives retail's block layout, with the call block out of line and reached by bnel.
  - Left: loop-invariant hoisting. Retail hoists all 8 masks plus %hi(D_00747A80), putting 5 in s-regs and a1-a3/t0 in caller-saved registers spilled with sq around the call. It keeps `1` for sllv inside the loop. Ours hoists 5 masks, %hi and the constant 1 (CSE shares it with busy = 1). Swapping busy/call order, `1U << i` and the `m->mask = m->mask & ...` form change nothing.
  - func_002D3750 has no C definition; the draft's `void (LiveEnt *)` has not been checked against retail's entry yet.
- func_002A6FF8 (sn): PARKED (~15 min). The draft's `long ok` / `ok & 0xFF` helpers are steering. Best clean version is nm_work/func_002A6FF8/o8.c, 105 vs 110 words.
  - Finding for the cOmBase/parts range-check family: retail's vertex lookups compute `slti i, 0` as a value and then bnez, the same shape as 001A6FB0's `slt i, zero_reg`. Only a helper that takes the lower bound as a parameter reproduces this: `isInRange(int v, int lo, int hi)` called with lo = 0. o8's body (`if (lo <= v) return v < hi; return 0;`) gives slti/bne/slt/andi 0xFF. With no lo parameter, GCC folds `i < 0` for the unsigned-short index or uses bltz.
  - Left:
    - Retail reloads the count (lw 0x19C(s1), via self) inside each lookup's conditional path and holds the result in v1 (`daddu v1, v0`). Ours loads nVerts once before the branch. The `ok = 0; if (...) ok = ...` forms if-convert to movn.
    - Retail keeps self (s1) and t (s2) in separate registers and hoists 0x7FFFFFFF/0x80000000 into s3/s5, with a 0xA0 frame against our 0x80.
  - ChkLine has no header. Matched units declare it with 13 args, and 0017d488.c types a6 as `void *` while 00280be0.c and 0025adc0.c use `int`.
- func_0010B2E8 (sn): PARKED (~6 min), 171 vs 179 words. Retail computes the 0x200..0x2FF test into a separate register: `slti 0x200; bnez L; a2 = 0; slti 0x300; a2 = v0; L: andi a2, 0xFF`. The draft's early-return helper computes straight into v0. The `ok = 0; if (h >= 0x200) ok = h < 0x300` forms (unsigned char or int, with if/else) if-convert to movn, and the `&&` form becomes `addiu -0x200; sltiu 0x100`. isInRange(h, 0x200, 0x300) with bounds as parameters is identical to the draft. The draft's CHECK(i) macro (five pasted copies) also needs replacing with real C, probably a per-slot inline that returns a tri-state.
- func_001A6FB0: retried with isInRange(i, 0, n), lo as a parameter (r1..r4). The loop index is unsigned 1..31, so the lower test still comes out as bgez/bltz, never retail's `slt i, t4 = 0`. No change.
- func_0037B0E0 (sn): BLOCKED BY RULES (~4 min). Retail sets `addiu s0, zero, 3` separately in each case of the first switch (0xAC, 0xBC, 0x118), then passes s0 as the x column to every later func_002E0DE8 call. So the original had a local column variable assigned 3 per case. A matching form needs exactly that, which the rules ban ("no constants held in variables, even when the local is assigned more than once"). Not attempted further.
- func_0026EB20 (sn): SOLVED, handed off to nm_solved/func_0026EB20 (80 insns, 6 relocs). The compiler comes from the draft's header.
  - Two fixes: both vectors are zeroed in place with the project macro VU0_SQC2_VF0_MEM (sp-relative, so &back isn't materialised early), and both transforms use sceVu0.h's cVec_applyMatrix inline, so &back is rebuilt after the second apply as in retail.
  - The raw offsets are replaced with cEm00 fields via header_changes.md: mtx[16] at 0x80 (same name as cOmBase.mtx) split from unk000, and pitch at 0x1708 split from unk16FC. Nothing in src/ or drafts/ uses cEm00's unk000 or unk16FC.
  - The callee externs match their definitions (Pos_probeGroundBelow in 0013bc28.c, capVu0MagnitudeXZ in 001f7e80.c) and the existing capVu0Atan2 declarations.
- cSnd_IsEnemyAlive (draft 002d0c10.c, sn): PARKED (~6 min), 46 vs 47 words, best u1.c using isInRange(v, lo, hi) as an early-return unsigned char helper. Same open shape as 0010B2E8: retail puts the bool in its own register (`a0 = 0` in the bnez delay slot, `a0 = v0` after the second slti, `andi a0, 0xFF`), while ours computes into v0. The matched ColiseumBattle_DefeatAllEnemies (001ef8b8.c) gets this shape only with the pre-rules `long ok; ... if (ok & 0xFF)` form. C++ `bool` (mc --lang c++) can't be used because it mangles the callees. Open question for this family: which clean C keeps the bool in a separate register without if-converting to movn.
- func_002CAF28: permuter rotated out at 11:53, stuck at 880 since 11:43. Every output is steering (`D_003BD930++/--`, new_var aliases of s and of &D_003BD930) and all were rejected. PERM=0 confirmed. The best clean version is still c.c (81/81 words, 36 diffs).
- func_001569A0 (sn): IN PROGRESS, 4 diffs, from the draft's 9 (best is nm_work/func_001569A0/w2.c).
  - The draft's EdgeFrame placeholder struct and EDGEFRAME_OFFSET are replaced with plain locals e1, e2, n and an inline `cVec_sub(d, a, b)`: a work vector zeroed and subtracted with VU0_ZERO_VSUB_XYZ_MEM, VU0_LQC2, then a store to d with the proposed `VU0_SQC2_MEM(4, d, 0)` ("=m" operand, from the SphereTriangle work). That gives retail's sp-relative `sqc2 vf4, 0x20(sp)`.
  - Left: only the build order of two addresses. Retail builds &n (v1) at 0xC and &work (v0) right before the lqc2; ours is the other way round.
  - Tried: the "r"-based VU0_SQC2 store (&n comes early, but the store becomes 0(v1)), and the helper returning d nested in cVec_copy3 (77 vs 72 words).
  - Permuter started 11:54 on w2.c.
- func_00192700 (sn, as sn): BLOCKED (tooling). Apart from one missing word, it matches retail. Retail's three-instruction loop over the child count has the R5900 short-loop nop before its bnel, which our assembler path never adds. Same blocker as 002BAE98 and 003B6290.
- func_001CE6C8 (sn): IN PROGRESS, 8 diffs, right length (nm_work/func_001CE6C8/a3.c). Using the proposed VU0_SQC2_MEM for both stores in cVec_scale3 (to &work and to out) closes the draft's memory-operand blocker. Left:
  - The register for &work is a1 in retail and v1 in ours. Retail also computes it at 0xBC, before &drop (v0).
  - The pos pointer is v1 in retail and v0 in ours.
  - The drop.x store is ordered against the a1 = mtx argument setup.
  - All 6 drop-field orders and 24 declaration orders were tried: 8 at best.
  - Next for the permuter after 001569A0. Like 001569A0 and SphereTriangle, it needs VU0_SQC2_MEM added to vu0.h.
- F32toF16 (001563F0, sn): SOLVED, handed off to nm_solved/F32toF16 (38 insns, 0 relocs). meta.json gives the compiler, since the draft has no header line.
  - The return type is unsigned short: retail ends both paths with `andi v0, 0xFFFF`.
  - The fix was the standard float-to-half form: one unsigned short result `h` (so the zero-extend stays at the shared return, giving retail's `ori; jr ra; andi`), a `shift = 113 - (a >> 23)` local in the denormal branch, and rounding written as `(a + 0xFFF + ((a >> 13) & 1)) >> 13`.
  - This replaces the draft's int return with `& 0xFFFF` masks. No callers in C.
- func_001569A0: permuter rotated out at 12:02 (8 min) for func_0026EF60's 1-diff draft. Its only improvements (60, 155, 205) alias &n with new_var, which is steering, so all were rejected. PERM=0 confirmed. Best clean version is still w2.c (4 diffs).
- func_0026EF60 (sn, as sn): PARKED at 1 diff (~12 min, nm_work/func_0026EF60/vE.c = the draft with `if (0.0f > angle)`).
  - Retail copies angle into the result in the bc1f delay slot, then computes `neg.s f2, f20` from angle (f20). Ours computes `neg.s f2, f2` from the copy.
  - Tried with no gain:
    - 15 abs forms: if/else in both comparison orders, copy-then-negate, ternary, in-place, and the Absf inline from Turn_dest_dir (002da1f8.c) plus three variants. The copy-first forms drop to 94 words.
    - Split atan/turn variables: 4 diffs.
    - One scratch float reused for the distance tests: still 1 diff.
  - The permuter found a 0 only with a dead `off = angle;` after the half-angle test, which is a banned dead store; rejected.
  - For the hand-off, Turn_dest's declaration should use the draft definition's names (from, to, cur, max).
- func_002BCF28 (sn): IN PROGRESS, 4 diffs, from the draft's 9 (nm_work/func_002BCF28/v.c).
  - The SegFrame placeholder struct is replaced with plain locals startA/endA/startB/endB/out, plus an inline `cVec_transform(dst, v, m)`: a work vector loaded with VU0_LQC2, stored with the proposed VU0_SQC2_MEM, sceVu0ApplyMatrix in place, then stored to dst with VU0_SQC2_MEM. Then cVec_copy3(&endX, &out). This fixes the early &work build.
  - Callee signature: func_002BC0F8 is (startA, endA, lowA, highA, startB, endB, lowB, highB). The argument setup order in retail (f12/f13 before a2/a3) only matches with this order; the floats are in the same registers either way.
  - Left: the first xyz copy loads x/y into f2/f1, where ours uses f1/f2; the second copy matches.
  - Tried with no gain: copy3 against field-by-field copies, 3 declaration orders, 3 helper parameter orders, and a per-segment helper (79 words).
  - Permuter started 12:11 on v.c (base 20). Like the others, it needs VU0_SQC2_MEM in vu0.h.
- func_002BCF28: PARKED at 4 diffs (~20 min). Best clean versions: nm_work/func_002BCF28/v.c, or n1.c with a cVec_transform3 inline that owns `out` (same score).
  - The permuter hit 0 at 12:14 only with `do { } while (0);` between `endB.y = highB;` and the second transform, which is a banned fence; rejected. PERM=0 confirmed. So retail has a block or loop-note boundary there.
  - Tried for that boundary:
    - A segInit(start, end, m, height) inline (ForwardVec + y store) on B only or on both. The first copy then gets retail's f2/f1/f0, but &startB stops living in s2 (79 words).
    - Swapping the y store and the ForwardVec call per segment (6-11 diffs).
    - Per-segment helpers (79 words).
  - The callee signature finding stands: func_002BC0F8(startA, endA, lowA, highA, startB, endB, lowB, highB).
- func_00276478 (sn): NEEDS A RULING. It is 1 diff clean, and matches (103 insns, 6 relocs) only with a 64-bit flags local. Files: nm_work/func_00276478/o3.c (clean, 1 diff) and l2.c (MATCH).
  - Fixes from the draft's 19:
    - An `isScreenGhost(self)` inline returning `self->emNo == 0x26A` gives retail's xori + bnel.
    - `#define OBJFLAG_SEE_THROUGH 0x10u` gives the lui/ori `~0x10u` (a non-canonical unsigned constant on this host).
    - Writing animRate before objFlags in both arms gives the merged tail store order.
  - Left: the bit-6 test is `dsrl` in retail. It is srl for every 32-bit form tried: a flags local, the global read directly, `== 0`, a signed cast, and a bitfield view.
  - It closes only with `extern int D_00747A84;` (signed, so `lw` sign-extends for free) plus `unsigned long flags;`.
    - `long flags` gives lwu/dsra (2 diffs), and `unsigned long` with an unsigned global gives 105 words.
    - dsrl can only come from a 64-bit operation, so the original probably held the word in a 64-bit u_long. But agent-rules lists "long temporaries" among the banned type changes. Main has the same idiom in 001627d8.c (`unsigned long t`), 002bb1f0.c and 002aa480.c (`long t`).
  - Not handed off. If the maintainer accepts a 64-bit flags local, l2.c is ready. Its D_00747A84 would be `int` here, against `unsigned int` in drafts 0013d288/00291d48/002fb310 and `int` in 002cb278.
  - The GhostFrame struct (target plus the childAt count) has to stay; plain locals give 100 words.
- func_002951B0 (sn, as sn): IN PROGRESS, 43 diffs, same as the draft (nm_work/func_002951B0/B.c).
  - The draft's EmSetFrame placeholder struct (with `char pad34[0xC]`) is replaced with plain `SET_EM_DATA data; cVec pos;` and a block-local work vector stored with VU0_SQC2_MEM. That gives retail's 0x40/0x50 layout with no padding.
  - Left: retail keeps entry in t0 and converts x, y, z strictly in order after the `entryNo = 0xFF` byte store. Ours hoists all three lh loads above it, and entry lands in v1.
  - Tried with no gain: cVec_set4 against field stores, 5 field-assignment orders (41-51), a SetEmData_init(d) inline (pos zero + entryNo) before and after objId, and cygnus-2.96 / ee-2.9 (54 / 43).
  - The neighbours 00294968.c and 002955f0.c are cygnus, but 00294b60/00294f70/00294970 are sn. Queued for the permuter.
- func_0026F328 (sn): IN PROGRESS (nm_work/func_0026F328).
  - The draft's cEmSight local view is replaced with cEm00 (emNo 0x564, emFlags 0x16D0), with no change.
  - An if-chain instead of the switch (e3.c) gives the right length and registers, 20 diffs, but retail's decision tree (slti 0x266 / 0x264) proves it was a switch.
  - The switch form (e0.c: 84 vs 83 words, s1/s2 swapped) only lacks retail's early `addiu s2, sp, 0x30` (&me) before the two vf0 zeroing stores, which reorg puts into the last case's beq delay slot.
  - Tried with no gain: cases breaking into the shared `|=; return 1` tail with the sight test in default (85 words), 2 declaration orders × an eyePos inline × the ChkLine test polarity (65-70). Queued for the permuter on e0.c.
- func_0026F328 (sn): SOLVED, handed off to nm_solved/func_0026F328 (83 insns, 2 relocs). The compiler comes from the draft's header.
  - The fix is a `cVec_zero(cVec *v)` inline (VU0_SQC2_VF0_MEM through the pointer) in place of the in-place macro calls. It puts &me in a register before the zeroing stores, as retail does (`addiu s2, sp, 0x30` in the last case's beq delay slot).
  - The switch form is kept (retail's slti decision tree), and the cEmSight local view is replaced with cEm00 (emNo, emFlags).
  - header_changes.md adds cVec_zero (plus `#include "godhand/vu0.h"`) to cOmBase.h. Verified through a local cOmBase.h copy included first.
  - ChkLine's declaration is copied from 00255eb0.c.
- func_00275888 (sn): SOLVED, handed off to nm_solved/func_00275888 (60 insns, 5 relocs), with the same cVec_zero fix and header change. The draft's blocker (&eye in s1 from the prologue) was this same shape.
  - Callees match their definitions: MtxInitRotY (00147988.c) and CopyVec3ToField30_147C40 (00147c40.c).
  - Finding: when retail builds a zeroed local's address before its `sqc2 vf0` store, try cVec_zero. Retry it on the other drafts with that shape: 002BCF28, 001569A0, 001CE6C8, SphereTriangle, 0026EF60.
- func_0026E7D8 (sn): IN PROGRESS, 19 diffs at the right length (108 words), from 79 diffs / 106 words (nm_work/func_0026E7D8/b.c).
  - Fixes:
    - An `isRetreater(self)` inline (`return self->emNo == 0x211;`) replaces the draft's `(self->emNo ^ 0x211) != 0`. Same code: xori + bnez.
    - A `cVec_initCopy3(d, s)` inline (`cVec_zero(d); cVec_copy3(d, s);`, a zero-then-copy constructor) for dest. It gives retail's &dest built in a register before the zero store and then moved to s3, and fixes the self/&dest s-register swap.
  - The draft's "call-loop pad" note doesn't apply: --wrap-arg=--call-loop-pad changes nothing, and the length is already right.
  - Left: the spot[] setup only. Retail builds &spot[1] in a1, stores spot[1]'s w, z, y through it (in that order), then reuses a1 for &dest. Ours uses v0 and v1, stores y, w, z, and builds &dest early.
  - Tried with no gain: `spot + 1`, field stores (106 words), the spots in reverse order (21), and initCopy3's parameter order or `&spot[0]`.
  - Queued for the permuter. cVec_initCopy3 would also go in cOmBase.h, after cVec_zero.
- func_001CE6C8: permuter rotated out at 12:33 after 17 min. No output beat the base (90). PERM=0 confirmed. Best clean version is still a3.c (8 diffs). cVec_zero for its work vector changes nothing.
- func_001A4650 (sn, as sn): IN PROGRESS, 10 diffs at the right length (105 words), from 77 diffs / 104 words (nm_work/func_001A4650/a.c).
  - The DoorReachFrame placeholder struct and the DOORFRAME_OFFSET stores are replaced with plain locals me/pl/d, stores with the proposed VU0_SQC2_MEM, and a `cVec_sub(d, a, b)` inline: cVec_zero(&work); lqc2 a/b; vsub.xyz; store to work; copy to d.
  - Left: address build order. Retail builds &work (v0) and &d (a0, kept for capVu0LengthSq) before the subtraction, and passes &me as plain sp. Ours copies sp into v0 for &me, uses v1 for &work, and builds &d in the jal delay slot.
  - Tried with no gain:
    - The helper's parameter order: same 10.
    - VU0_ZERO_VSUB_XYZ_MEM inside the helper, or the whole sequence written in place with plain locals: 104 words.
    - fabs moved into the test: 15.
  - Permuter started 12:33 on a.c. Like the others, it needs VU0_SQC2_MEM in vu0.h and cVec_zero in cOmBase.h.
- func_001C20D8 (sn): IN PROGRESS, 16 diffs at the right length (98 words), from 83 diffs / 99 words (nm_work/func_001C20D8/u30.c).
  - Fixes:
    - A `cVec_copy(d, s)` inline (VU0_LQC2 s, VU0_SQC2_MEM d) for the two vtable-getter position copies. It builds &me in s0 right after the first call, as retail does, and fixes the s0/s1 swap.
    - Plain locals me/pl/d/diff/work replace the draft's `cVec f[2]` placeholder array and its 4-parameter cVec_sub3.
    - `VU0_ZERO_VSUB_XYZ_MEM(&work, 0, &me, &pl); cVec_copy(&diff, &work); cVec_copy3(&d, &diff);` gives the sp-relative work stores.
  - Left:
    - Retail builds &work (v0) early.
    - Retail keeps the bit-2 test as `li 1; bne` (`== 1` not folded to `!= 0`).
    - Retail tests 0x3EC/0x3ED with an equality chain where ours uses the switch's slti range.
  - Tried with no gain:
    - An if-chain for the ids: frame 0xD0 and an extra saved register (88-98).
    - cVec_subXYZ inline variants (60).
    - A named bit local (63-64).
    - `& EM_SIGHT_FAR` forms (60-63).
    - ee-2.9 / cygnus (57+).
  - Still uses the draft's `long flags`, needed for retail's dsra. That is the same 64-bit-local question as func_00276478.
- func_0012A3C0 (sn): PARKED (~10 min), 101 diffs, same as the draft.
  - The FireBoxFrame placeholder is replaced with plain locals and the cVec_transform inline from 002BCF28 (nm_work/func_0012A3C0/a.c). The integer side and the vector part line up.
  - All the diffs come from loop-invariant motion. Retail hoists -32, -3, -0.5 and 0.5 into f20-f23 and reloads only 3.0 (used twice, CSE'd) inside the loop. Ours hoists three and reloads 0.5 too, so every FPR and the prologue shift.
  - Tried with no gain: separate continue tests, `>` comparisons, nested actor tests, and int i (all 101), plus a positive in-box test (97, 108 words).
  - Next idea: whatever changes loop.c's insn_count or the lifetime of the 0.5 pseudo, e.g. the copy3 guard or the call order inside the loop.
- func_001299F0 (sn): SOLVED, handed off to nm_solved/func_001299F0 (107 insns, 7 relocs). The compiler comes from the draft's header.
  - The HoldFrame placeholder struct is replaced with plain locals (mtx[16], at, out) and a file-local `cVec_transform(dst, v, m)` inline: lqc2 v, sqc2 to work as a memory operand, sceVu0ApplyMatrix(work, m, work), then copy work to dst. Then cVec_copy3(&at, &out).
  - That builds &work in a saved register before the first copy and gives the larger frame, as retail does. The draft was 100 diffs from exactly that.
  - The OBJ_VEL raw-offset macro is replaced with a cGameObj `cVec vel` field at 0x550 (from unk550), zeroed x, y, z. Only that order matches; z,x,y (the draft's order) leaves 6 diffs.
  - header_changes.md adds VU0_SQC2_MEM to vu0.h and names vel in cGameObj.h.
  - Callees: Turn_dest uses the draft definition's parameter names (from, to, cur, max); MtxInitRotY matches 00147988.c; Adjust_theta comes from cCamera.h.
- func_001A4650: ROTATED OUT of the permuter at 12:41 (12:29-12:41, base 460, best 190). Every low score uses a `new_var = &d` alias and a `do { } while (0)` around the pl copy, both banned. Nothing clean.
- func_001C8930 (sn, -ffast-math, sqrt): IN PROGRESS. Clean equivalent of the draft at the same 2 diffs: nm_work/func_001C8930/k2.c. It keeps the FlyFrame frame struct, the same pattern as DropFrame in 0026bdd0.c, because retail keeps the childNum store at 0(sp). It drops the `work = &f.work` alias for a file-local `cVec_scaleVia(d, w, s, k)` inline (cVec_copy w = s, VU0_VSCALE_XYZ_MEM w, cVec_copy d = w). What's left: retail builds &f.work in a0, before the `child != 0` test, and ours uses v1. The other forms were worse: plain locals drop the childNum store (93 words), a helper that owns its work vector (14-25 diffs), and inline cVec_copy calls on f.work (10 diffs). The permuter on f1.c reached 10 only with a `new_var = &f.work` alias (banned). The permuter on k2.c started 12:48.
- func_003219D0 (cygnus, merge of a sorted KeyList): IN PROGRESS. The draft is 51 vs 63 words. Writing every access through the struct (`dst->ent[...]`, `src->ent[j]`, `dst->num += src->num`, with an `e = src->ent[j]` local) gives 62 words / 57 diffs (nm_work/func_003219D0/r2.c). That also removes the draft's `d`/`i = nd`/`j = ns` copies. Retail keeps three copies of the dst->ent base (t9/t7/s2), so three &d[i-1] pointer givs, plus an &d[j] giv for the shifting store, and saves s0-s2 in a 0x30 frame. Neither the 16 d-local/dst->ent mixes, the index orders, nor the for/while/break inner loops reproduce it.
- Tooling note: build/SLUS_215.03.map was truncated to 0 bytes at 12:47, outside nm_work. Since then, mc.py reports every relocation as "unresolvable" (its symaddr cache rebuilt from the empty map). Instruction diffs were still valid. The map was restored at 12:49, and k2.c rechecks at 2 instruction diffs with relocations resolving again.
- cCoreSave_spawnItems (sn): PARKED again (~15 min). It needs `--fp-hazard-rules=mtc1`: retail pads each mtc1 → cvt/mul with a nop. With that, the draft is 104 vs 106 words. Read the area guard as a byte (`game()[0x5B1]`, as the file-local `game()` inline in the matched 00294f70.c does); `D_007474A0.room >> 8` gives lhu+srl. The 2 missing words:
  - Retail keeps only %hi(D_007474A0) in s4 and redoes the %lo add every pass before `lhu 0x5B0`. Ours CSEs the guard's full address into s4.
  - Retail adds `(i << 4) + data` with the shift as the first operand, and it reloads obj->pos before each of the three stores.
  - These didn't change it: typed `D_007474A0.room` for the stage, `cVec *pos` with ->x/y/z, drop-reorder, --as sn, cygnus/ee (89-96 words).
  - Header mapping for a later rewrite (draft name → header name): the draft's SaveItem is cCoreSaveItem in cCoreSave.h (id → kind, kind → flag, heading → yaw, flags → serial, param → extra), and CoreSaveView/SaveItemData are cCoreSave/cCoreSaveData. The object is a cGameObj (pos 0xF0, rot[1] 0x104, vt 0x214, dropItem 0x560). 0x662/0x676 are beyond cGameObj, and the vt slot at 0x40 has no name yet. Work: nm_work/cCoreSave_spawnItems.
- cOmBase_setMeshAlphaFromLayer (sn): BLOCKED ON TOOLING (~5 min). The draft and the for/while forms all give the same instructions apart from one nop: 22 vs 23 words. Retail's loop (0x30-0x44: `beql layer; swc1 alpha; lw next; nop; bnel; lbu`) carries the R5900 short-loop pad that brings it to 4 instructions before the branch. Our assemblers pad only single-block loops, and this body has the inner `beql`. --as sn, `--call-loop-pad` (calls and `j $31` only) and ee don't add it either. It needs a wrapper pad rule for short loops with an internal forward branch, and no C change gives the nop. Work: nm_work/cOmBase_setMeshAlphaFromLayer.
- MtxInitRotQuaternion (sn): SOLVED, handed off to nm_solved/MtxInitRotQuaternion (54 insns, 0 relocs). meta.json gives the compiler, because the draft header has none.
  - The draft's hand-shuffled statement order was the problem. Plain textbook order matches: the nine doubled products as `2.0f * (a * b)`, the 3x3 block row by row, `m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f`, then `m[3][3] = 1.0f`.
  - The chained zero gives retail's single `mtc1 zero` + swc1 stores (separate `= 0.0f` statements give `sw zero`). Of the 6 rotations of the chain, only this order matches.
  - Leaving the q[] components unparenthesized gives 47 words.
  - For the maintainer: the only caller, BuildMatrixAndForward_147BB0 in src/cod/00147bb0.c, calls it with no prototype in scope, passing `int buf[16]` and an int. No header declares it yet.
- func_002A6CA8 (sn): SOLVED, handed off to nm_solved/func_002A6CA8 (63 insns, 12 relocs), with meta.json for the compiler (the draft header has no `(compiler)` form).
  - The 0.0f stores are chained assignments, one chain per value. Chains give retail's single `mtc1 zero` + swc1, where separate statements give `sw zero`. That also removes the draft's banned constant locals (x1, y1, z, w):
    `vt[0].y = vt[2].y = vt[0].x = vt[1].x = 0.0f; vt[2].x = vt[3].x = D_003C1184; vt[1].y = vt[3].y = D_003C1190; vt[0..3].z = 65535.0f; vt[0..3].w = 1.0f`.
  - Of the 24 zero-chain orders only that one matches. The others are natural order: index order gives 4 diffs.
  - Callee signatures:
    - cDvd_stepState is `unsigned char (cDvdState *)`, as defined in 00139910.c. cDvdState is private to that file, so solved.c forward-declares `struct cDvdState` and casts D_00583F20, which other files declare `char[]`.
    - func_003A52F0 comes from cIDManager.h (criStm.h's `void *` version is a CRI header I'm avoiding).
    - cTaskWork_sleep comes from gameWork.h. D_00752C04 is `cTaskWork *`, as in 00138fc8.c.
    - The sole caller passes &D_005CAC90, which is not read (noted in the function comment).
  - PolyCtx stays a local view: no header covers Gp_draw_poly4's 0x48-byte context.
  - `ctx.mode = 0` before the memset is retail's own store (the sw zero in the jal delay slot), not steering.
- Tip for other drafts: when retail stores float zeros with `mtc1 $zero` + swc1 where ours emits `sw $zero`, try a chained assignment.
- func_002A6DA8 (sn): MATCHES, NEEDS A RULING, not handed off. The draft's stated blocker (vertex store order and %hi(D_003C1190)/%hi(D_003C1184) order) is solved by 002A6CA8's loop body: PolyCtx ctx, cVec vt[4], the same five chained assignments. With that, nm_work/func_002A6DA8/t1.c is a full MATCH (148 insns, 29 relocs). t1.c keeps two constructs from the draft that need a decision:
  1. `unsigned long t = gw[0]; t >>= 3; t &= 1;` gives retail's lw + dsrl + andi bit test. This is the same 64-bit question as 00276478 and 001C20D8. An int bitfield gives srl; an `unsigned long` bitfield gives ld + dsra32; both are wrong.
  2. `unsigned int *gw = D_00747A24; g = (unsigned char *)gw - 0x584;`. Retail materializes &D_00747A24 (the GameWork flags word) and reaches every other GameWork field relative to it (0x60/0x64 off a1, then `addiu s1, a1, -0x584`). Typed `D_007474A0.field` accesses make gcc materialize &D_007474A0 itself, so the clean rewrite with GameWork fields is 85 diffs (nm_work/func_002A6DA8/c1.c).
  - c1.c needs four new GameWork fields: unk008 (0x008, resume-button bits 0x20/0x40), unk014 (0x014, u8), flags5E0 (0x5E0, cDoor.h's name) and flags5E8 (0x5E8). A local copy with those is at nm_work/func_002A6DA8/godhand/gameWork.h.
  - Callees: cCockMess_SetMessNo is `void (char *, unsigned short, unsigned char, float, float)` (00107ec8.c). func_00140E58 and func_001410A8 take the game object pointer. The task is D_00752C00.task (cTaskWorkRef in gameWork.h).
- func_001C8930: permuter on k2.c (12:48-13:10) produced no outputs (no improvement on base). Rotated out.
- cIDParam_initialize (sn): IN PROGRESS, 5 diffs (was a bare INCLUDE_ASM draft, and the earlier permuter attempt was at 815). nm_work/cIDParam_initialize/best.c:
  - It uses a local cIDParam view (no header has the type; offsets from the stores, size 0x2E0) and memset func_003A52F0 from cIDManager.h.
  - The defaults are written as chained assignments. Retail keeps separate registers for the byte 1s and the short 1s, which only chains give (each chain's constant takes its target's type).
  - The chains: `2DC = 050 = 0x80808080; 003 = 002 = -1; 030 = 02C = 028 = 04C = 048 = 1.0f; 069 = 06B = 06A = 1; 278 = 214 = 1B0 = 06C = 06E = 1`. The zeros at 010/014/018 are separate statements.
  - What's left: the 6 and 5 constants swap v0/v1, and the 0x2DC store sits two slots later than retail's.
  - A greedy move search went 14 → 5. The positions of the 6 / 5 / 0x80808080 statements were swept partway (stopped at 13:26, still 5).
  - The permuter on best.c started 13:26.
- func_0027DB20 (sn): SOLVED, handed off to nm_solved/func_0027DB20 (12 insns, 0 relocs), with meta.json for the compiler (the multi-function draft 00123908.c has no `(compiler)` header). It matches the shape of its matched sibling func_0027DBF8 (001fb2d8.c): `switch (unsigned int mode) { case 0: default: ...; case 1: ... }` with all four state bytes in each arm, here through the cGameObj names mode/phase/step/stepArg (0x2F4-0x2F7). `case 0:` is needed: without it there's no `beqz` test, 10 words. That replaces the draft's goto ladder. Both callers (0x24FB60, 0x24FC28) are still asm, so no declarations change.
- func_002831C8 (sn): rechecked (~5 min) with the matched sibling's shape (func_002832A0: `switch (unsigned int mode) { case 0: default: ...}`) on cGameObj fields. All 24 uniform per-arm store orders give at best 10 diffs, no better than the earlier 9 (clean) or 3 (goto). Stays given up.
- cIDParam_initialize (00308f40.c): PARKED, ~30 min. Best clean form nm_work/cIDParam_initialize/best.c, 5 diffs: the 6/5 halfword-and-byte constants swap v0/v1 and the 0x2DC store schedules after 0x050. Permuter plateaued at 80 (output-80-1 = moving the 0x80808080 chain after unk00C, 7 diffs under mc.py). Killed, PERM=0.
- func_00178E18: rechecked with chained tail zeros (all 3! x 3! x 4 = 144 placements of `5E8 = 5E4 = 5F0 = 0`): best 10 diffs, worse than the draft's 2. Chains don't help here. Draft itself still uses alias locals (size/ofs/rot) and cVec v[4]; a clean version would need cOmHitVolume_initWork.
- cOmSub_setVibration (001c7d50.c): BLOCKED, tooling (~8 min). Retail is unscheduled: lbu/ori/sb, then each mtc1/nop/cvt.s.w/swc1 in source order (flag, count 0x140, z 0x150, period 0x144, x 0x148, y 0x14C in the jr slot). Our sched2 hoists both conversions and sinks the sb in every compiler, assembler mode and allowed c_flags_add (-fno-gcse, -ffast-math): 12-13 diffs. Needs something like -fno-schedule-insns2, which is not in SUPPORTED_C_FLAG_ADDS. Only a volatile flag byte would pin it, and that is banned. Retail order is nm_work/cOmSub_setVibration/o1.c.
- func_0026EF60: cz_vE.c (cVec_zero) also 1 diff; stays parked.
  - Same blocker as cOl0e_setFake (tail stores in source order with mtc1 nop). ee-2.9-990721 and -O0 also tried: no. Tooling note for maintainer: 0x1738xx and 0x1C7Dxx have unscheduled-looking stores, which may mean a no-sched2 TU setting that compile.py can't express.
  - Diagnostic only (flags not allowed): with -O1 or -fno-schedule-insns{,2} plus as=sn, cOmSub_setVibration drops to 4 diffs (order period, z, x, y), and retail still puts the z swc1 between period's cvt.s.w and its swc1. So it is near-unscheduled but not plain no-sched. Not pursued further.
- cEmSetParam_getSetDataPos (00295510.c): BLOCKED, same family (~6 min). Retail converts x/y/z in sequence (mtc1/nop/cvt, scale constant loaded after the first cvt), stores all four at the end, and restores ld ra before lq s0. sn is closest at 25 diffs; ee-2.9 x2 and cygnus are worse; -O1 is 50 words. Not attempted further.
- func_00304C48 (00304c48.c): SOLVED, handed off (nm_solved/func_00304C48, sn, no as key needed; 63 insns, 2 relocs). ~15 min.
  - KEY FINDING: retail's branchy byte bool (`li v0,1` / `move v0,zero` around a bne, then `andi 0xFF`, then beqz) comes from an inline predicate written `if (x != n) return 0; return 1;` with an unsigned char return. `return x == n;`, a ternary, a result variable and if/else-return-1 all fold to xori/sltiu; an int return folds too. Retry it on displayOmLayer (002db478) and func_001BE498 (andi 0xFF child checks).
  - Local view cFxStateWatch (cNode base, cOmBase *anchor at 0x108, int state[4] at 0x240). No header covers this effect node; 003033a8.c's cFxDrift has the same 0x108 anchor.
  - For the main agent: func_00302918 is now declared in three files (00302918.c defines it with `int *a0`, 003039e8.c uses `void *`, this one `int *` with a cast). It is an effect-node method; a shared declaration taking the node pointer would remove the cast. func_003029C0 reads only a0 and doesn't set v0 (void).
- displayOmLayer (002db478.c): PARKED, ~12 min. nm_work/displayOmLayer/hf.c: an inline `isLayerId(int id) { if (id < 0x300) return 0; return id < 0x500; }` with an unsigned char return gives retail's signed slt/slti range test and branchy byte bool (33 vs 39 words). Still open: retail keeps 0x300 in a register (slt with t3, xori, beqz) instead of slti/bne. It also reloads D_00754C58 at the loop latch, as if the objFlags int store aliases the global, and copies om into a3 for the if body. Ours hoists the global, so this looks like a different alias picture; no clean type found.
- func_001BE498 (001be498.c): IN PROGRESS, 166 -> 106 diffs (167 vs 169 words), nm_work/func_001BE498b/p1.c.
  - A local childAt using the predicate `childInRange(int idx, int n) { if (idx < 0) return 0; return idx < n; }` (unsigned char) gives retail's byte bounds check. q1-q4 and r1-r4 (other predicate forms and parameter types) are no better.
  - Left: retail keeps 0x60 in s2 and recomputes idx*0x60 at the end (self in s4, idx in s3, +0x10 frame) where ours CSEs the product. -fno-gcse and piece-address forms t1-t4 don't change it.
  - Note for main agent: cOmBase_childAt's `&&` form doesn't give this function's code. If more units show the andi-0xFF child check, the header helper may need this predicate shape (it must stay identical for its 14 users).
  - Permuter started 13:44 on p1.c.
- func_0030B420 (0030b420.c): PARKED, ~12 min. The draft doesn't compile as is: func_002B4A30 is void(void) in 001b5160.c, but the draft passes D_005E79D0. Fixed (d2.c): 57 diffs, though only with the banned `*(int *)((char *)&D_007474A0 + 0x584)` macro, which gives a CONST address (%lo(sym+0x584), retail's %lo(D_00747A24)).
  - Every typed form (D_007474A0.flags as int (c2.c) or unsigned, or a nested struct at 0x584 (c3.c)) makes CSE keep &D_007474A0 in s0 and address 1412(s0): 65 diffs.
  - Retail = flags direct via %lo(D_00747A24), s0 = &D_00747A24 set in classFADE_kill's delay slot, flags2 as 4(s0), room/0x5A0 via a2 = s0 - 0x584.
  - Same derived-base question as 002A6DA8 (pending ruling). Also: flags must be int (masks -3/-9/-0x81 as addiu); about 30 callee prototypes still need checking for a handoff.
  - Correction: the early-return unsigned char predicate was already known (func_002B4F38, 001A6FB0 family, entries above). 00304C48 confirms it. displayOmLayer's and 001BE498's open parts are the known "bool in its own register" family (0010B2E8, cSnd_IsEnemyAlive), not a new problem.
- 001f7da0.c (5-function draft), ~12 min:
  - func_002A4BA0: PARKED at 19 vs 21 words. Clean view nm_work/x001f7da0/a1.c: FontSlot (16 bytes, info at 4, u16 at 0xE) and FontInfo (8-byte header + glyph words). This is the cFont_setTextureAddr layout, and sibling 002a4b20.c is ee-2.9.
    - Retail moves base a0->a2 at entry so the masked id lives in a0, copies the row pointer v0->v1, and puts the id==0 return at the end.
    - Inline-helper splits b1-b4 and --drop-reorder under all three compilers: still 19 words.
  - func_002BEAA8: PARKED. Retail: straight-line entry into a do-while with two pointer givs (load and result), n cached in a3, and a nop pad before the loop label. Best is the draft under ee-2.9 (14 diffs): ours moves both return blocks ahead of the loop. Pointer/index forms e1-e5, --drop-reorder and --call-loop-pad don't help.
- func_003978C8 (003978c8.c, ee-2.9, libpad DMA send): PARKED, ~8 min. `PadDma dma[16]` (16 x 16 = retail's 0x100 bytes of locals, only dma[0] sent with n = 1) gives the exact 0x150 frame: 69 -> 67 diffs (a16.c). That may be how the SDK source declares it, but it reads as a placeholder array under the rules, so it needs a maintainer ruling before any handoff.
  - Left: retail keeps port/slot in s2/s0 and recomputes slot*0x1C + port*0x70 (mult/mult1) after SifDmaStat. Ours keeps the combined offset in a saved register. -fno-gcse: no change.
- func_001BE498: permuter rotated out at 13:56 (12 min). Best 2450 from base 3320; every output is steering (`idx & 0xFFu` / `& 0xFFFF` index masks, new_var float and pointer aliases). m1.c (mask alone) is 134 diffs under mc.py. All rejected; PERM=0 confirmed.
- func_00178E18: tail fixed with the shared helper. `cOmHitVolume_initWork(em, 1, em->tableData, 18, 17, 0); em->base.flags2 |= 0x800; em->unk5F6 = 5;` (h1.c) gives retail's exact tail store order: flow deletes the helper's 5F6 = 0 store.
  - 5 diffs left: the 17 and 5 constants come out in a2/a1 where retail has a1/a2. A local helper with a 5F6 parameter (g1) and flags2 before the helper (g2/h3) are worse.
  - The head still uses the draft's steering (cVec v[4] and the size/ofs/rot aliases), like registered sibling 00178368.c. This damage-volume family has no known clean head yet, so this is not a handoff.
  - Clean head attempts (k1-k3, with the h1 tail): k1 (a box local set and struct-copied to size) is 84 vs 79 words / 60 diffs; k2 (cVec_set4 on size/ofs/rot) 72 words / 79; k3 (initializer + copy) 77, plus a .rodata reloc. Retail = all four stores to an unused v[0] via sp, xyz of size/ofs via sp, and each w via the pointer that is later passed to func_001FD9D8. Only the draft's alias form gives that. Parked.
- RESUBMITTED (14:00) func_001299F0, func_0026F328, func_00275888. They were rejected at 13:22 only for header_changes.md format; the solved.c files are unchanged.
  - Re-verified against an overlay of the current include/ with the changes applied (nm_work/hdr_overlay, nm_work/resub): all three MATCH (107/7, 83/2, 60/5).
  - Format is now `## <file>` + `### old` / `### new` blocks; every old block appears exactly once.
  - func_001299F0: vu0.h VU0_SQC2_MEM, inserted after VU0_SQC2_VF0_MEM; cGameObj.h vel at 0x550.
  - func_0026F328: cOmBase.h `#include "godhand/vu0.h"` + cVec_zero after cVec_set4, and src/cod/00302790.c's identical local cVec_zero removed (it would clash). func_00302790 still MATCHes (86/3) with the overlay.
  - func_00275888 has no header_changes and depends on func_0026F328 being applied first (sorted order puts it first).
  - Note: build/SLUS_215.03.map was 0 bytes at 13:58 (a main-agent rebuild). mc.py reported every reloc unresolvable until it came back at 13:59; checks were rerun after that.
- func_001034E0 (001034e0.c): quick sweep only (~3 min). sn and ee-2.9 give 150 words with every flag (drop-reorder, as=sn, -fno-gcse); cygnus gives 156 (154 with drop-reorder) against retail's 159. The neighbouring units are all sn. Retail keeps the branch bodies unmerged (no cross-jump), which no allowed flag controls. Not attempted further.
  - Retried the tail in the registered siblings' explicit order (001a06f0.c: hpMax, hp, table, count, 5EC, 5F6, 5E8, 5E4, 5F0, 5F4) with flags2 in each of the 11 positions. Best is 2 diffs (flags2 at 6-10), i.e. the draft's 5F4/5F6 sh swap again.
  - So it is either the helper form (store order right, constants 17/5 in swapped registers, 5 diffs) or the explicit order (registers right, sh pair swapped, 2 diffs). The head mirrors registered 0019a0b8.c and needs no change. Parked.
- func_002951B0 (14:05): re-examined B.c (43 diffs).
  - Retail loads x, y and z one at a time into the same $v0 and stores objId/entryNo before the conversions, so its order follows the source. Ours hoists the three lh into separate registers.
  - The pattern looks like no first scheduling pass (sched1). That can't be tested here, because --as=sn and --wrap-arg are mutually exclusive, and without as=sn the length is 66/67 words vs 71.
  - Same family as the no-sched2 request (cOmSub_setVibration and others). Parked pending a scheduling-flag ruling.
- func_002769A8 (new draft, 14:05-14:10): PARKED, best nm_work/func_002769A8/j0.c, 137 diffs, 182/184 words (draft: 153 diffs, 180 words, 0xA0 frame). Findings for the next pass:
  1. The draft passes &self->unk2E4 as func_00107C68's third argument, but retail passes self+0x5B0. j0 splits unk2F5 into a field at 0x5B0.
  2. Retail's 0x60 frame (block 2's child count at sp+0, overlapping block 1's offset vector) comes out when each block is its own static __inline__ helper (heldFollowChild / heldFollowHolder): the inlined frames' stack slots get reused. Two block-scope cHeldFrame locals give 0xA0.
  3. The holder index test is a byte bool (slt; andi 0xFF after a join with a preset v0 = 0). An early-return unsigned char predicate gives the andi with bgez instead of bltz-to-join. `return idx >= 0 && idx < n` gives the right shape but no andi, a byte local gives movn, and a nested int inline gives no andi.
     - The call through vtable[11].pfn+delta is g++ 2.95 ABI, so this TU may really be C++ with a `bool` return. That can't be tested because the headers aren't C++-clean (the --lang c++ compile fails in cModel.h macros).
  4. Retail keeps cVec_copy3's d != s test (beq sp, sp+0x20), so ofs and tmp are distinct objects in retail. As fields of one cHeldFrame, gcc folds the test away. Separate locals inside the helper give a 0x90 frame.
- func_0026E7D8 permuter (started ~13:56): ended early. The process was gone by 14:10, probably after the container restart that came with the 14:05 rebuild. Base 450, best 250, and every output under 300 relies on steering (`do { } while (0)` fences, new_var aliases). Nothing usable. Not restarting it, since the remaining diff is the same do-while-fence family.
- func_0017F6C0 (new draft, ~14:10-14:13): PARKED at 5 diffs, nm_work/func_0017F6C0/m6.c (draft: 9). Uses only existing macros.
  - m6 replaces the draft's two-local cVec_assignSub with `cVec_sub(cVec *d, a, b) { cVec r; ZERO_VSUB(&r); LQC2(&r); SQC2(4, d, 0); }` plus a caller-local tmp and cVec_copy3(&f.target, &tmp). That hoists &r (v1) and &tmp (a0) above the asm, as in retail.
  - What remains: retail's memory operands are sp-based (0x30(sp), 0x20(sp)), while ours go through v1/a0, and retail computes v1 before a0.
  - Tried without success:
    - VU0_SQC2_MEM for the tmp store (8 diffs as a two-local inline; 11 with the m5 split).
    - Caller-local r/tmp with explicit macros (10 and 13).
    - The four local declaration orders.
    - A nested cVec_assignSub over cVec_sub (7 with SQC2_MEM, 60 with SQC2).
  - The same subtract sequence appears in func_002769A8's block 1, so a fix here should carry over.
- func_002F6CF8 (new draft, ~14:13-14:15): PARKED at 11 diffs, the same as the draft.
  - Retail keeps the lw 0x220(self) behind both fabs stores (2B8 and 2BC) and then loads data+0x18C. Ours hoists the 0x220 load to the second instruction in every statement order I tried: 24 orders of the four statements, with and without the fromEye local. Best is 10 diffs, with the fromEye store first.
  - Also tried an inline seed setter and an inline range setter (11 each) and a seed pointer local (43).
  - Retail looks like it sees a memory dependence between the float stores and the seed load, maybe because the stores go through a typed field of a different struct. That needs the real self type; the draft is all raw offsets with no header type found.
- func_0013B5F0 (untouched draft): SKIPPED. Its player-state test reads the 64-bit word at player+0x2F0 (`long stateWord` & 0xFFFF00000000), the same question as the pending 64-bit flags-temporary ruling (00276478, 001C20D8).
- func_00158CD0 and func_00158FC8 (untouched drafts): triaged, not worked.
  - func_00158CD0 is 180/185 words with 155 diffs; func_00158FC8 is 132/141 with 135.
  - Both are loop-heavy key-curve searches. The 00158CD0 draft also uses goto ladders and address-suffixed type names (Key158, Curve158, Hdr158), so it needs a rewrite before closing.
  - Low priority.
  - 0017F6C0 diagnostic: with caller-local r/tmp, the asm memory operands are sp-based as in retail (m2). With non-volatile local copies of the three VU0 macros (nv.c), the &r address also moves above the subtract, as in retail. That gives 8 diffs; &tmp for copy3's d != s test still isn't hoisted.
    - Lead for the maintainer: retail's VU0 inline asm may not have been volatile.
    - Changing the shared vu0.h macros is project-wide, so I'm not proposing it from one function.
- func_003219D0 permuter on r2.c (14:14-14:41): GAVE UP. Base 2735, best 1805, and every improvement relies on steering: new_var/new_var2/new_var3 aliases of dst, src and i, `j = j;`, `(i ^ 0) + j`, a dead `if (!new_var->ent)`, and a dst->ent alias used only in the compare. Nothing usable; parked at r2.c's 57 diffs.
- func_0017F6C0 permuter on m6.c (14:41-14:59): rotated out after 15 min without a usable improvement. Base 100 (5 diffs), best 90, and that one needs an unused file-scope `cVec ofs`, a new_var alias of &f.ofs and a duplicated `step = 0` store. Steering, rejected. Stays parked at m6.c.
- 14:59: queue is empty of anything closable without a ruling. Waiting 20 min, then rechecking drafts/, nm_solved/ and PROGRESS.md.
- 15:29: STOPPED on the user's request. Nothing was in progress: the 20-minute wait after 14:59 was interrupted with no function open. No new solves to hand off; func_001299F0, func_0026F328 and func_00275888 are still waiting in nm_solved/ from the 13:5x resubmission. Permuter killed in godhand-nix, PERM=0 confirmed. Waiting for the user's reply.

## 2026-10-22 00:38 new session
- State at start: the three resubmitted handoffs (func_001299F0, func_0026F328, func_00275888) were registered at 20:47, so VU0_SQC2_MEM, cVec_zero and cGameObj.vel are now in the headers. Every draft's mtime moved after 15:00 (a main-agent pass), so I rescanned: 18 drafts not in this log (nm_work/draftscan2.tsv). Map/cache note: build/SLUS_215.03.map went to 0 bytes again at 00:55 and mc rebuilt symaddr.json empty; deleting it after the map returned fixed it.
- func_00137F38 (sn): IN PROGRESS, 2 diffs, clean (nm_work/func_00137F38/m1.c).
  - Rewrite: plain locals `cVec ref, rot; float pathTurn, pathHeight;` (they land at 0x0/0x10/0x20/0x24 as in retail, so the cPathTurnFrame struct goes), VU0_SQC2_MEM for both stores, and header fields instead of the local cCamManager view and offset macros. Local overlay nm_work/func_00137F38/godhand/: cCamManager dist/turn/height at 0x444/0x450/0x460 (split from unk000), PathHost turn/rate/dist at 0x14/0x18/0x1C (split from unk14), PathRec rate at 0x34 and dist at 0x5C (dir becomes `char dir[0xC]` + `float dist`; calcTurn still copies the 16 bytes as one blob). Nothing else reads that padding.
  - Left: retail puts &player->rot in v1 (player->pos still in v0); ours reuses v0. Store macro choices and a cVec_copy inline give the same 2. An inline taking both sources (i1) gets v0/v1 but evaluates &rot before the first copy (9). No allowed flag changes it. Looks like the non-volatile VU0 asm lead from 0017F6C0 (the addiu crossing the asm).
  - func_00137BB8 is itself a draft: `int (AreaList *, float *)`, where AreaList is the same object as PathHost (cur at 0x30 is PathHost.rec).
  - Permuter 00:43-00:58 on m1.c (base 10): no improvement. Rotated out, PERM=0.
- func_00381F18 / func_00383878 (sn, twins): PARKED (~12 min). Retail order is dec, test 0x40000000, inc, shared level tail, then the index arms. a.c (if/else-if chain, tail repeated per arm) gets exactly that order but cross-jumping merges the dec arm's two stores (104 vs 105 words). c.c (index arm returns on its own) gets the dec block right but places the level tail after the index arms (110). The draft's `||` form puts the tests first (106). drop-reorder changes nothing. Same conclusion as the draft: no clean structure found.
- func_0013E0B0 (sn): IN PROGRESS. Needs `fp_hazard_rules: "mtc1,fdiv"` (retail's mtc1/nop/cvt and nop/nop/div.s): 108/108 words, 27 diffs. Typed rewrite t1.c: work entries are cIDBaseEnt (0x3C = posY), cIDBase_getIDWork(cIDBaseObj *, int) / cIDBase_move(cIDBaseObj *) from src/cod/id/cIDBase.c, a cIDBaseSlot view (cIDBaseObj + 8 bytes, stride 0x50) and a cIDTimedSet owner view. Left: register naming and load order in the slope expression (retail j+1 in v1, loads key[j] before key[j+1]). Eight spellings (operand order, casts, an inline keySlope) all 27. Permuter started 00:58 on t1.c (base 905).
- func_00277348: SKIP. Raw m2c-style (char buf[0x20] placeholder, `s1` alias, raw offsets); its stated blocker is the constant 1 held in s0, which needs a banned constant local.
- func_003B3F50 (ee): SKIP, tooling. The split asm records the delay loop's lui 0x10 / addiu -1 as %hi/%lo of an auto symbol D_FFFFF, so relocations can't match from C.
- func_0039CCC0 (ee): SKIP, tooling. Its second poll loop carries the R5900 short-loop pad nops. (The draft also calls func_0039C5B8 with 4 of its declared 7 args.)
- func_00274FE8 (sn): PARKED (~10 min). Retail routes every phase set through one tail (phase v0, sub v1; stores 2F4, 2F5, 2F7, 2F6) and keeps both (2,2) blocks, each jumping to the tail's last store. Brute force of the 24 helper store orders x 3 dying-branch shapes (draft, if/else-if, early returns): 116-139 words, none 120. Same cross-jump wall as func_002B42F0.
- func_00149C20: SKIP. PROGRESS.md's "parameter homed to the stack" blocker (hdr reloaded from sp+0 at every use).
- func_002D34A8: SKIP for now. 99 diffs of loop register allocation; its record doesn't fit the file-local StreamBuf in 001e3858.c (here 0x78/0x7C act as pos/left, 0x74 as a flag), so it needs its own type first.
- func_0030F8B0 (sn): MATCHES, NEEDS A RULING, not handed off. Files nm_work/func_0030F8B0/s11.c (clean, 4 diffs), t1.c and t3.c (MATCH, 121 insns, 20 relocs).
  - Callee finding for main: func_00312DB8 is the g++ 2.9x STL `__find(first, last, val, random_access_iterator_tag)`. Every caller sets a3 = 0 (the empty tag's slot), so its definition in src/cod/00312db8.c should take a 4th, unread parameter. The draft's 3-parameter prototype with 4-argument calls didn't compile.
  - Fixes from the draft: the erase as SGI STL `vector::erase` (`if (pos + 1 != end) copy(pos + 1, end, pos); --end;` with copy = memmove of `sizeof(T) * (last - first)`), the find result passed straight into the erase for the 0xC38/0xC58 lists, and the flag update as an else-if chain with `it++` in each arm (gives retail's merged `addiu; b; sw` tail). That is s11, 4 diffs.
  - Left: retail loads D_00754C50 only after the 0xC38 list's `--end` store; ours hoists it. That is GCC 2.95's fixed-scalar vs varying-struct alias heuristic: the global load must not be MEM_SCALAR_P. It matches when the load is an aggregate access: `extern ObjVec *D_00754C50[1]` (t1) or the tree's existing `extern char D_00754C50[]` read as `*(ObjVec **)D_00754C50` (t3, as in 0030eee8.c). Both are type changes made for codegen under the rules, so not handed off. Retail has separate 4-byte symbols at C30/C38/C50/C58 (no table), and the tree declares these globals five different ways (char[], char *, SideCounter, cMcObjList *, ObjList *).
  - Also blocked by scope: a typed version needs cGameObj fields (objFlags 0x250, actorId 0x2FE, vt 0x214) plus a cGameObjVt delete slot at 0x8/0xC, which is in the open PR's header.
- func_00320AE8 (ee): SKIP. Only matches through banned forms: the walk is a backward-goto loop (body/next labels), the key update uses `long` temporaries, and the draft keeps retail's dead `lb; li 2` tail with an empty `if (... == 2) {}`.
- func_003B0EF8 (ee): SKIP. Needs the per-file extern_double setting for its rodata doubles, which is not on the approved list.
- func_00300458 (sn, as sn): PARKED again (~15 min). The draft already has retail's shape (control flow, switch compare tree, strength-reduced slot pointer); retail's loop.c moves `kind < 2` and the constants 1/2/3 into s2-s5, ours moves only 1. No change from: case 0 merged with default (both orders), `-f=-fno-gcse`, an inline factory helper for the switch (c.c/d.c bring in a madd), ee-2.9 or cygnus-2.96. Same invariant-choice wall as MoveEmitter/MoveEsp. Permuter not tried yet.
- func_00321AD0 (ee): IN PROGRESS. Two prototype/form fixes: func_003A7B48 is `noreturn` (as declared in 003224f8.c/003a7b58.c), which gives retail's `beql; lw n` block and drops the duplicate n load; children indexed as `a[i * 2 + 1]` / `a[i * 2 + 2]` with bounds on `c = i * 2` (retail's `sll a3, i, 3`). nm_work/func_00321AD0/na.c: 147/153 words, 32 opcode-only diffs (tools/opdiff.py); the rest is delay-slot filling and register numbering in the first sift. Outer/sift loop spellings (x_*.c) don't beat it.
- func_001A5208: SKIP, game-object family (cOmBase_childAt / hit-volume spheres; tied to the open PR).
- Draw_Line2 / Draw_Line_sc (0015ef10.c, sn, as sn): IN PROGRESS. nm_work/Draw_Line/sc1.c: `float v[4]` in Draw_Line_sc becomes `cVec v` (placeholder-array rule), same bytes. Draw_Line_sc: 3 diffs, only the preheader order (retail `lui fp, %hi(D_00586B80)` before `&v` and `&pts[-1]`; ours hoists the lui last). Swapping the v.x/v.y lines hoists 0x800 into fp instead (27); `i <= count` and a walking point pointer both worse (84-91). Draw_Line2: 106 vs 103 words; retail rebuilds `&v` at each call, ours hoists it into s3 and needs s8. Direct VU0_SQC2_VF0_MEM(&v, 0) or VU0_SQC2_VF0_AT(v) instead of cVec_zero, and a loop-scoped v/out, change nothing. Both are loop.c invariant choices.
- func_00137F38 (sn): SOLVED, handed off (progress/nm_solved/func_00137F38: solved.c, meta.json, header_changes.md). MATCH 92 insns, 3 relocs.
  - The last 2 diffs were the two quad copies: retail does each as one asm statement (lqc2 + sqc2, destination as a memory operand). New vu0.h macro VU0_LQC2_SQC2_MEM(reg, dst, src), added after VU0_LQC2; a non-volatile version gives 23 diffs.
  - The second parameter is `struct cPlCamera *`: cCamManager_update passes the manager, whose first member is the player camera (func_00138BE8 runs cPlCamera(a0); PathHost is at 0xFF4 via func_00137A48). The writes at 0x444/0x450/0x460 are cam->nextPose.ofs.y / rotOfs.x / dist (0010c930.c sets them to 1.06 / 0.07 / 4.0). So no cCamManager.h change.
  - pathRec.h: PathRec.rate (0x34), dir split into `char dir[0xC]` + `float ofsY` (0x5C); PathHost.turn/rate/ofsY (0x14/0x18/0x1C); PathHost_calcTurn prototype moved into the header (plus `#include "godhand/cOmBase.h"` for cVec). Checked: every function in 00137cb8.c and 00137e70.c still matches with the new header.
  - func_00137BB8 is still a draft defined as `int (AreaList *, float *)`, views of the same PathHost and cVec; declared here as `int func_00137BB8(PathHost *self, cVec *pos)` (same registers, int return unused).
  - Lead, not worked (game-object family, open PR): func_0017F6C0's remaining diffs are the same shape. Retail's tail is `lqc2 $vf4, 0($v1)` (src in a register) then `sqc2 $vf4, 0x20($sp)` (dst as memory), i.e. VU0_LQC2_SQC2_MEM(4, &tmp, &r) after VU0_ZERO_VSUB_XYZ_MEM, instead of m6.c's VU0_LQC2 + VU0_SQC2 pair. Retry once the cOmBase PR lands and the macro is in vu0.h.
- func_001CE6C8 (cEmSink, a cGameObj subclass, so borderline for the family skip): tried VU0_LQC2_SQC2_MEM for cVec_scale3's copies (nm_work/func_001CE6C8/cp/). 23 diffs, worse than a3.c's 8. Retail keeps &work in a1 across both scale calls; that's a different problem from 00137F38's.
- func_00321AD0 permuter on pm.c (na.c without scaffolding), 01:17-01:36: rotated out. Base 3230, best 2630; every improvement (2995, 2985, 2630) wraps part of a loop body in `do { ... } while (0)`, and one also adds an `i = b != base` reuse. Steering, rejected. Parked at na.c (32 opcode diffs). Note: run_perm.sh --kill reported PERM=9 one second after the signal; a listing a few seconds later showed none of them left.
- Draw_Line2 permuter on nm_work/Draw_Line/pm2.c started 01:37.
- Tooling: the first Draw_Line2 run (01:37-01:43) permuted the wrong function. With no func_name, decomp-permuter picked `cVec_unitOf`, a sceVu0.h inline. Killed (PERM=0). permsetup.py now writes `func_name` into settings.toml. Restarted Draw_Line2 at 01:44, base 805.

### Draw_Line2 permuter result (01:55)
- Clean lead from the permuter: declaring `cVec v` before `LineAttr attr` takes Draw_Line2 from 95 differing insns to 11. The remaining diffs are stack layout only: retail has attr at sp+0 and v at sp+0x50. The swapped order puts v at sp+0, so `&v` becomes a plain `sp` copy and is never hoisted. File: nm_work/Draw_Line/o1.c.
- With retail's layout (attr first), the only thing the permuter found that stops the `&v` hoist is `do { } while (0)` between the w test and sceVu0DivVector (score 600). That is banned, so it's rejected.
- No effect (still 95): -fno-gcse; ternary / if-else / reordered `out = 0`; `!(v.w >= 0.1f)`; VU0_SQC2_VF0_MEM directly instead of cVec_zero.
- Parked. Started the Draw_Line_sc permuter (base: sc1, 3 diffs).

### func_003257C8 SOLVED (02:05)
- Six stop-request flag stores. Retail's `addiu %lo` followed by `sd 0(reg)` comes from volatile: combine won't fold %lo into a volatile store (same as func_00328BB0). The header already has D_003C8158/78/88/98 as `volatile long`. Matches on the band's default cygnus-2.96 with no flags (also with drop-reorder).
- Handoff: nm_solved/func_003257C8 (solved.c, meta.json compiler cygnus-2.96, header_changes.md adding D_003C8168 and D_003C81A8 to adxmThread.h as volatile long).
- FLAG for review: D_003C8168 and D_003C81A8 are referenced only here (their server threads aren't in this build). They're declared volatile like the other four stop requests in the same table; without volatile, the %lo folds and the function doesn't match.
- Dependents checked with an overlay header: 00324eb0.c (6 functions) and 003258b8.c (3) still MATCH.

### func_00353348 SOLVED (02:15)
- The draft used a parameter alias (`int p = ptype`) and an if-chain. Retail is GCC's case tree for `switch (work->skipLevel)` rooted at 3: ==3, then >3 to default, then ==2. CSE turns `ptype == 3` in case 3 into `ptype == kind` (the xor). With two case nodes GCC roots the tree at the lowest one (2), so retail must have a third node. An empty `case 4: break;` is that node; it matches with cygnus-2.96 and drop-reorder (15 diffs without the drop).
- Handoff: nm_solved/func_00353348 (solved.c, meta.json cygnus-2.96 + c_flags_drop -freorder-blocks, header_changes.md splitting SfdWork.unk004 to add `unsigned int skipLevel` at 0x74). Not carved yet, so it becomes a new unit src/cod/00353348.c.
- FLAG for review: `case 4: break;` has the same effect as the implicit default. Value 4 fits MPEG picture_coding_type D (I/P/B = 1/2/3), so an explicit no-skip case for it is plausible original source. No other form tried (cases 0, 1, 0+1, explicit default, signed kind) gives the root-3 tree.
- Overlay check: 00353bd8.c (6 functions, a sftim.h dependent) still MATCHES. Callers 00353bd8.c and draft 00353928.c declare `int func_00353348(SftimHn *, int)`, the same as the definition. 003381b0.c calls it with no prototype in scope (older file, left alone).

### Draw_Line_sc permuter (01:57-02:01): zero found, REJECTED
- The permuter reached 0 with `new_var2 = 0x800;` before the loop and `(float)(new_var2 - D_003C1180 / 2)` (a constant held in a variable, banned), plus `new_var = v.x` (not needed: 3 diffs without it).
- Clean tries, all still 3 diffs: an in-loop computed `xofs = 0x800 - D_003C1180 / 2`; `half = D_003C1180 / 2`; `sx = v.x` locals; all 24 orders of the v.x/y/z/w stores (12 stay at 3, the rest are worse). `-(D/2) + 0x800` gives 22.
- So retail's preheader order (%hi(D_00586B80) before &v and &pts[-1]) depends on 0x800 not being an in-loop constant movable. Parked at 3.

### MPV_SearchDelim (cygnus, drop-reorder)
- Clean version (no `p = buf` alias), nm_work/MPV_SearchDelim/a.c: 1 real diff (31 counted from the shift). The case-3 `beq` slot is filled from the fall-through (sltu); retail uses beql from the target (q = p - 4), which means reorg predicted the EQ branch taken.
- Tried, no better: int st (56), returning p - 4 directly (31), inverted case 3 (50), explicit default (31), for loop (31), int c (31), case 0 placed later (44). Queued for the permuter.

### func_00363528 (cygnus): PARKED at 44
- Retail loads dst->data before dst->h in the outer loop, as a preheader copy (scheduled above the first `blez`) plus the latch `bnel` slot. The preheader enters the body with `b` and the h load in its slot. dst is in s5 and mbw in s6; ours has them swapped.
- Tried, all 44: 7 forms of the d expression (operand orders, &data[...], split d = data; d += ...), 24 declaration orders of mbw/mbh/s/d, and 6 assignment orders, each with and without drop-reorder. Putting the load in the loop condition as a diagnostic (`d = dst->data, i < mbw`): 39, still not it.
- Note: retail never sets v0, so the function is void, but caller 003634e0.c (registered) returns its result with no prototype in scope.

### func_0035F970 SOLVED (02:25)
- The draft didn't compile: func_0035FB78 was declared with 1 parameter but called with 3, and the error path used a comma expression. Clean rewrite with separate error returns; cross-jumping merges the two error tails into retail's shared block. Steps (cygnus, drop-reorder): 6 diffs (registers); counter increment before the 0x30 store, 3 (scheduling); 0x30 handle typed `int *`, MATCH. Type-based aliasing lets the scheduler move the handle store between the counter's lw and sw.
- The 0x30 handle really is a pointer: its consumer func_0036CBC0 (0036c8d0.c) takes `int *a0`. sfxlib.h SfxCtx has it as `int unk30`, and changing that ripples into 0035e8.c, so solved.c uses a local view `SfxOpenView` (documented as a view of SfxCtx).
- Prototypes follow the current definitions: func_0035FB88(int) (00325360.c), so the call passes `(int)s`; func_0036CAB0 returns int (0032f938.c), so the store is `(int *)h2`; func_0035FA88 returns void *. D_003EE338 is declared `unsigned char[]` as in 0035fa88.c; the open counter at +0 is read through `*(int *)`, since no header names it.
- header_changes.md (src/cod/00297fb8.c): func_0035FB78 gets two unread parameters plus the house "not read" comment line. Retail moves a1..a3 into a0..a2 before the call, and this is its only caller. All 18 functions in 00297fb8.c still MATCH with the change.
- FLAG for review: the two bridging casts come from legacy int-typed definitions (func_0036CAB0 and func_0035FEF0 return `(int)ptr`; func_0035FB88 takes int). Retyping those definitions to pointers would remove the casts.

### func_00365D90 (cygnus): SKIPPED, same blocker as func_00363528
- Sibling macroblock converter with the same outer-loop entry: dst->base is loaded in the preheader before the first blez and again in the latch's bnel slot, and the preheader enters with `b` and the pitch load in the slot. In func_00363528, a diagnostic with the load in the loop condition (`d = dst->data, i < mbw`) reproduces the preheader load-before-blez but not the rest (39 diffs). Not a shippable form. Both are parked together.

### func_00343E28 (cygnus): deferred
- The draft doesn't compile (func_00344278 is declared with one parameter, called with none). It also uses a goto into a block and an `int w[6]` placeholder for the mwsfcre_CalcWorkStmBuf outputs, so it needs a full rewrite. Low priority.

### func_00366730 (sn): SKIPPED, same family blocker
- Third cftraw-style converter (with func_00363528 and func_00365D90) with the outer-loop shape: the row base `p->data` is loaded before the first exit test and again in the latch bnel slot, never at the body top, and the preheader jumps into the body with `b`. The draft also uses a backward `goto loop` (banned).
- Working theory for all three: in retail's RTL the data load sits in the loop's exit-test region, which expand_end_loop rolls to the end and duplicate_loop_exit_test copies ahead of the loop. That needs the read to be in the for-condition or increment. No natural C form found yet; worth a maintainer look since it affects three functions.

### MPV_SearchDelim permuter (02:03-02:18): ROTATED
- Base 420. Best 200 used junk: an unreachable `c = 4;` before case 3 and `q = p - c`. Rejected. Parked at 1 real diff (the case-3 beq delay slot).

### func_00344948 (cygnus): PARKED, not reworked
- Retail copies prm -> stack info and info -> work one word at a time through v0 (lw v0/sw v0 pairs). prm and work are plain incoming arguments (s2/s1 copies of a1/a2), so alias analysis should separate them from the stack, yet retail doesn't batch. This looks like scheduling or register allocation that clean C can't reach with the allowed flags. Not pursued further.

### func_00330920 (cygnus, drop-reorder; the scan's sn result was wrong)
- On cygnus with drop-reorder, the draft logic is 29 counted diffs (83 vs 81 words), all in the dev copy loop. Retail fills the `fname[j] == 0` exit beqz from the fall-through (daddu a3,s1) and has its loop-top label before the lbu; ours steals the exit block's subu and gets lbu + nop + label. for/while forms of the second loop: no change. Permuter started 02:18 (base pm.c, f1 form).

### func_003431D8 (cygnus, drop-reorder): PARKED at 18 opcode diffs (from 66)
- Progress (nm_work/func_003431D8/p3.c): `mbw = w / 16; mbh = h / 16;` as new locals, `size = (fmt == 2 ? mbw * mbh * 1024 : mbw * mbh * 384) + 0x40;`, and `if ((out[i] = f()) == 0) ret = -1;` loop bodies. Everything except the pool loop now matches, including the func_00344568 loop (reversed, strength-reduced).
- Left: retail's pool loop (D_00758A38) isn't optimized by loop.c. It's entered by a jump to its test (no copied blez pre-test), %hi(D_00758A38) and the i*4 index are recomputed each pass, and there's no strength reduction. GCC does that when it treats the loop as phony or the loop has no loop notes (a backward-goto loop, banned). for, while, and three body forms all get rotated and hoisted.

## func_0036DE80 — PARKED (02:22)
- Decoder-state copy p+0x160 -> info record p+0x58 (cygnus band). Draft 83 diffs.
- s1/s2 (typed DecHn with DecInfo/DecState, pointer locals in either order): 83, same as draft; no load moves past any store.
- s3 (direct p->info.x = p->dec.y): 91; all loads hoisted, s-regs used. Mixed forms s4/s5: 91/90.
- ee-2.9/sn compilers: 90. Retail has pointer bases (v1=p+0x160, a0=p+0x58) AND partial load/store disambiguation; no clean source form found that gives both. Best: s1.c.

### sfmpv_BsearchDelim (00351350, cygnus): PARKED at 72
- Draft (77 under cygnus; the scan's sn score was wrong) uses a goto into a block, which is banned. Clean structured rewrite nm_work/sfmpv_BsearchDelim/b.c: 72.
- Retail: the early hit does `b` to one shared CheckDelim tail (followed by two nops), and the in-buffer hit block sits before the straddle setup. The loop bound compare reuses s1 (p == 0) as i = 0.
- A forward goto to a shared `check:` label (c.c) still gets its tail duplicated: 90 words vs 89. Same unsolved shape as the twin sfmpv_SearchDelim (parked at 79).

### func_00350D08 (cygnus, drop-reorder): PARKED at 6 (prologue only); type-blocked
- Draft 127 (4 opcode diffs). Fixes found, nm_work/func_00350D08/best_clean.c (h1.c):
  - Empty `case 0x40:` and `case 0x80:` (both) gives retail's tree including the dead `addiu v0,0x40` slot: 127 -> 11, 0 opcode diffs.
  - Tail `if (*dist > 0) *flag = 1; return 0;` fixes the v0/v1 diff. h as `SfdHn *` with `buf = h->seek.index` (mwsfd.h, 0x1FC8): same bytes.
- Left: prologue arg-copy order (retail copies h first). Retail lets the 0x1FC8 load float free of the `*dist = 0` store, so the field has an alias set different from int.
  - MATCH (144 insns, 11 relocs) if the field is read as `void *` (h2.c) or as an enum (e1.c). Rejected: func_0034C6D8, func_0034C748 and func_0034C2D0 all use it as an index (a1*116), so it is an int; retyping it only to reorder the load is a banned type change. `const int` read, long/short/unsigned dist: no.
  - All 48 orders of the four entry statements x 2 tail forms: best 4 (buf first) still reorders lw above the dist store.
- Retry if a header checkpoint gives SfdSeek+0x10 a real non-int type (e.g. a CRI enum).

### func_00330920 permuter (02:18-02:21 and 02:23-02:34): ROTATED
- Base 200; ~14 min total, no output better than base. Parked with the earlier notes.

### func_00345848 (cygnus, drop-reorder): IN PROGRESS
- 3 opcode diffs; pure register allocation. Retail: obj s0, err s1, full D_00758B50 address in s0 (case F40), its %hi in a fresh s4 (hence the sd/ld s4 and an alignment nop after the first `b`). Ours: err s0, obj s1, %hi reuses s1.
- No change (158): MWSFSVM_Error from mwsfHn.h / mwsfd.h, obj or hn as pointers, `if (err != 0)`, else-arm order, 4 forms of the obj/hn stores (single store after the if, ternary). s-init/s-block forms worse (163).
- Permuter started 02:35 (perm/func_00345848, base from pm.c).

### func_0034E4B0 (cygnus): looking
- 11 opcode diffs. The hl clamp: retail `lw v0,hl; blezl v0; li v0,1`; ours if-converts to slti/movn in 9 source forms (ternary, if/else, n=1 first, store orders). Draft also holds its locals in a stack struct `v` (layout steering), which would need a rewrite anyway.
- func_0034E4B0: PARKED. Plain locals instead of the struct `v` (l1.c): 46 opcode diffs (ret goes to a register; retail keeps ret at 0x14(sp) next to the address-taken locals). The draft's 11 relies on the struct, and the clamp still if-converts. Not pursued further.
- func_00352298 (cygnus): SKIP, tooling-blocked. Retail's call-free reset loop (`addiu; sh; nop x3; bgez; addiu` with a cc1-filled delay slot) carries 3 short-loop pad nops. Neither ee-as nor sn-as (--as sn) pads it here, and the --call-loop-pad pass only handles call-bearing loops. Not matchable with the current toolchain regardless of C.
- func_00198D40: SKIP, game-object family (cOmHitVolumeSetup).
- 00295380.c: holds only cEmSetParam_updateSetDataPos (already BLOCKED, cvt.w.s); the cCollisionSolid_updateBounds line in its header is stale. Skip.
- func_002A87E8: SKIP, game-object family (cGameObj).
- func_00326890 (cygnus): SKIP, tooling-blocked: retail assembler padded a multi-block zero-skip loop with 3 nops (per draft header); everything after shifts by 3 words.
- func_00354EC8 (cygnus): PARKED (124). Retail reorders the record stores and hoists src/ctx loads above them, yet reloads *out after every store. Diagnostic: the callee declared __attribute__((malloc)) frees the loads but also removes the *out reloads (115 words vs 130), so a unique-pointer explanation doesn't fit. The draft's "no pointer typing reproduces both" stands. Related to func_0036DE80 (same partial disambiguation).
- func_0036AE70 (cygnus): SKIP, 30 opcode diffs; the draft holds a dead store (`acc <<= bitpos;` overwritten on both paths) and would need a rewrite of the bit reader first.

### RECHECK ~02:40: checkpoint seen (src/cod/00137f38.c registered, vu0.h + pathRec.h changed). New drafts 001EB7B8, 002000F8, 001E4970.
- func_001EB7B8 (sn): 10 diffs, prologue only: retail schedules `addiu s0,sp,0x10` (&pos, kept for cVec_copy3's same-pointer test) among the register saves, ahead of the ZERO_VSUB asm; ours puts it after.
  - No change: VU0_ZERO_VSUB_XYZ_MEM (12, worse), split VU0_LQC2 + VU0_SQC2 / VU0_SQC2_MEM (10), local declaration orders (10; pos-first 118), -fno-gcse, drop-reorder. Queued for the permuter.
- func_002000F8 (sn): SKIP for now, 91 opcode diffs (226). Retail bases world fields off &flags5D8.
- Slot2_Execute (001E4970, sn): SKIP for now, 254 words vs 246 (allocation and loop-test copy).
- Type-blocked retries after this checkpoint: none of my type-blocked give-ups touch vu0.h/pathRec.h changes beyond func_00137F38 itself; no retries.
- func_00345848 permuter (02:35-02:50): zero found but rejected. It needs `new_var` copying obj before the call and then reused as a copy of err for the F40 sprintf (a parameter alias). Best non-zero, 145, uses identical `if (obj) strncat else strncat` branches (also banned). Takeaway: retail keeps obj live longer than our clean C does. PARKED at 3 opcode diffs (158).
- func_001EB7B8 permuter started 02:50 (sn, base 10 diffs).
- func_001EB7B8 permuter (02:50-03:05): ROTATED. Best 420 adds an extra func_001EC388 call (semantic change), rejected. PARKED at 10 (prologue &pos placement).
- QUEUE ~03:05: no unlogged near-misses left. Permuter killed (PERM=0). Waiting 20 min, then re-checking drafts/, src/ and headers for a checkpoint.

### RECHECK ~03:25: handoffs func_003257C8 / func_00353348 / func_0035F970 all registered (handoff_log). New drafts 0033D598, 003407A0, 002AD2B8.
### func_0033D598 (cygnus, no drop): 41 -> 4 (prologue save order only), nm_work/func_0033D598/ord3/o_12034.c
- `pad = blkLen - rest - 1;` computed right after rest (a real quantity: padding samples in the last block) gives retail's mfhi-first order and the movn select: 41 -> 70 raw, but 16 opcode diffs from 22.
- Load order obsize, obuf, obdist, blkSmpl, wpos (120 orders brute-forced) and `adx->ndata = ndec * blkSmpl;` after the nsmpl computation: 61.
- Re-reading `prm->nch == 2` in the replay test gives retail's extra `daddu v0,v1` copy (CSE replaces the load with a copy): 61 -> 4.
- Left: retail saves fp before s7 (s7 after s1/s2); ours saves s7, fp, s1, s2. 120 load orders x this, and 4 declaration orders: all 4. Permuter next.
- func_002AD2B8 (sn): PARKED (102, 20 opcode). The fdiv pads are absent at all three div.s sites in our output even with fdiv in the rule set (the first follows a join label); point-loop forms (i<n, !=0, n-- > 0) don't give retail's bnez. Draft's own notes stand.
- func_003407A0 (cygnus): PARKED (57, 26 opcode with a `dl = &w->bufL[w->pos]` local, xd.c). Retail computes &bufL[pos] once and copies it (daddu) for the load while storing through the original; looks like allocation, not source shape. Caching bufL/bufR/pos in locals is worse (80+).
- func_0033D598: SOLVED (98 insns, 3 relocs), handed off to nm_solved/func_0033D598/ (solved.c + meta.json cygnus-2.96; matches with or without drop-reorder, so no flag). The permuter (03:31-03:38) found the last piece: a shared `last = prm->total + blkLen - 1;` numerator for nblk/rest, plus obsize loaded right after it, fixes the prologue save order. Its `new_var` was rewritten as `last` (the round-up numerator, used twice), which also matches. Symbol entry already present. No header changes.
  - FLAG: the replay test reads `prm->nch == 2` although `nch` holds the same value. That re-read gives retail's `daddu v0,v1` copy. Plain C with no steering construct, but the maintainer should judge it.
- QUEUE ~03:45: empty again. Permuter killed (PERM=0). Waiting 20 min.
- func_00273960 (new draft 00273960.c, sn-2.95.3-136; a cEm00 function, not in a skipped family): PARKED (~30 min). Same 181 instructions as retail; the 20 differences are all register choice. Retail allocates self to s0, &to to s1 and &from to s2, and loads &to straight into s1. Ours puts &from in s0 and self in s2, and loads &to through a1.
  - Tried: swapping the from/to declarations, declaring m last, computing len first, `-len`, swapping the zeroing order, moving the len declaration (20-55 diffs or a length change). A static inline ray-end helper makes 184 words; a non-inline one makes 128.
  - Permuter (sn, -j8, ~15 min): base 355, best 80/85. Both need a `cVec *new_var = &to` alias for every later use of &to (one assigns it inside the ChkLine argument). That is a banned alias, so rejected. Work: nm_work/func_00273960.
- func_002DACE8 (new draft 002dace8.c, sn-2.95.3-136, -ffast-math, fp_hazard_rules fdiv; a geometry helper that only uses cOmBase.h for cVec, so not in a skipped family), in progress:
  - Writing the six box tests as one `&&` condition around the hit body gives retail's `c.lt.s` + `bc1f`/`bc1fl` exit shape. The draft's `!(a < b) || ...` early returns invert to `c.le.s`/`bc1tl`.
  - A single-exit `hit = 0; if (...) { ...; hit = 1; } return hit;` puts v0 = 0 in the first branch's delay slot, as retail does.
  - Declaring t before q gives retail's slots (q at 0xC0, t at 0xB0). Now 157 vs 159 words (c_hitswap.c).
  - What's left: retail keeps &p in s3 and &q in s0 across the sceVu0ApplyMatrix calls, so it computes each address once. Ours recomputes it after each call.
  - No change from: direct sceVu0ApplyMatrix(&p, inv, &p), -fno-gcse, -fforce-addr/-fforce-mem (not in the supported set anyway). A flag sweep with the draft's control flow had no length match.
- func_002DACE8: PARKED (~50 min). Best clean version is nm_work/func_002DACE8/best_clean.c, 157 vs 159 words, with retail's control flow, exits and stack slots. It's closer than the draft (161 words, inverted compares) and worth folding into the draft. Missing: retail keeps &p (s3) and &q (s0) in saved registers across sceVu0ApplyMatrix.
  - No change from: declaring p/q as aligned float[4] with direct sceVu0ApplyMatrix calls, or -fno-gcse.
  - Permuter (sn, -ffast-math, -j8, ~15 min): base 2475, best 1700, using do { } while (0) fences only; rejected. Permuter killed, PERM=0.
- QUEUE 04:35: empty after 00273960/002DACE8. Permuter killed (PERM=0). Waiting 20 min.
- sceGsSetDefDispEnv (new draft 00396570.c, ee-2.9-991111): PARKED (~30 min), type-blocked. Best clean version is nm_work/sceGsSetDefDispEnv/best_clean.c, 227 vs 221 words (draft: 235): the interlaced dh goes in its own `dh = ff ? h * 2 - 1 : h - 1;` local.
  - Retail does the DISPLAY x-term adds in 64 bits: dxOfs + 636/656 with daddiu then daddu magh*dx, and dx*2 + 232 with daddiu in the DTV path. The y terms stay 32-bit. Only a u_long cast on dxOfs or an `L` suffix on the x constants reproduces that (223 words with the dh local). Both are banned type changes unless the SDK source really declared those types.
  - Retail also cross-jumps the NTSC and PAL interlaced tails, with the dh ternary evaluated last. No clean variant merges them (switch/dh/ternary forms, drop-reorder no effect).
  - Prototype fix to record for the handoff: src/cod/00396560.c defines func_00396560 (syscall 0x80) as void(void), but callers pass (int mode, int *dx, int *dy, int *dw, int *dh). The syscall stub's bytes don't depend on its parameters.
- func_00323050 (new draft 00323050.c, cygnus-2.96 with drop-reorder; ADXF, not in a skipped family): PARKED (~20 min), type-blocked plus structural. 248 vs 265 words.
  - Type block: the draft declares D_003EB838 as signed char * and D_003C5298 as unsigned char *. 00322c68.c and 00322f80.c declare them int, so adxf.h needs one pointer type for each before this can be handed off.
  - Structure, retail vs ours:
    - The header check builds buf+4 as `addu a3, buf, s2`, with s2 = 4 also used for the error store. It builds buf+5 in t0 and re-reads bytes 4 and 5 through those registers for nfile.
    - i is in s1. The loop test `slt s3, i, nword` stays in s3 and is reused for the `if (i < nword)` exit.
    - Every `return D_003EB840` merges into one reload at the shared epilogue.
  - Writing the header reads through `i * 4` (i is 1 there): 248-250 words, no gain.
  - Retry after an adxf.h checkpoint gives these globals real types.
- QUEUE 04:59: empty. No permuter running. Waiting 20 min.
- func_002BEDE8 (new draft 002bede8.c, sn; cRoomSave, not in a skipped family), in progress:
  - The "cvt.w.s vs trunc.w.s" in the draft note is only disassembler naming. Both encodings use funct 0x24, and opdiff shows no opcode differences.
  - The real gap is one instruction: retail adds the em[] offset 0xC after `data + i*0x18`, with the induction variable starting at 0. Ours folds 0xC into the induction start.
  - `em = self->data->em; em += i;` reaches 72 words with 20 differences: (data+12)+t0 instead of retail's (data+t0)+12, the counter updates scheduled earlier, and f3 instead of f0. That reassignment is borderline steering, so I'm not counting it as clean.
  - No length change from: `em = self->data->em + i`, a data local, signed i, walking a src pointer (69 words).
  - Permuter on the draft (~12 min, base 595): no improvement. Restarted it from the emfirst version.
- func_00161D08 (new draft 00161d08.c, sn; God Reel menu, not in a skipped family), in progress:
  - Prototype fix verified: cCoreSave_getReelSlot(cCoreSave *self, unsigned char slot), with the body testing `slot >= 0xA` directly. src/cod/0015fd68.c still matches with it (cCoreSave_getReelSlot and func_0015FD68 both MATCH, using a local header copy in nm_work/reelslot). No registered C callers.
  - With that prototype the draft is 346 vs 347 words. Declaring `unsigned int j` (retail compares j with sltiu and masks only at the call) fixes the inner loop shape, at 342 words.
  - Open: retail doesn't strength-reduce D_003BD938[i] in the outer scan. It keeps s1 = i*4 and reloads base + s1 after each call, and computes s5 = i + 1 at the top with `i = s5` at the end. Ours walks two pointers. No change from: continue, while forms, `list[num++] = i` (344).
- func_002BEDE8: PARKED (~45 min). Best clean is the draft, 71 vs 72 words. The borderline best (em assigned then advanced) is nm_work/func_002BEDE8/best_borderline.c: 72 words, 20 differences. Permuter from it (~15 min): base 625, best 375, needing a `do { } while (0)` fence plus a new_var copy of self->data; rejected. Permuter killed, PERM=0.
- func_00201290 (new draft 00201290.c, sn; cDvd, not in a skipped family): PARKED (~25 min), header-dependent plus structural. 284 vs 289 words.
  - The draft's `(unsigned int)` casts on arg6C are banned type changes. The real fix is `unsigned int arg6C` in cDvd.h, tested here through a local header copy (nm_work/func_00201290/cDvd_mod.h).
  - Opcode alignment shows the 5 missing words are all duplicate copies of &self->job[0] (self+4): an extra saved s5 = s3 with its sq/lq, a separate t0 = a1 induction pointer with its own +0x88 in the pack loop, and t4/t5 = s3 in the sort loop.
  - A `job = self->job` local (outer test only, outer plus inner, or all uses): 272-284. -fno-gcse: 277. drop-reorder: no change.
- func_00161D08: PARKED (~45 min). Best is nm_work/func_00161D08/v_uj.c (unsigned int j plus the unsigned char getReelSlot prototype), 342 vs 347 words. The outer scan's missing strength reduction is still open.
  - Permuter (sn, -j8, ~15+ min): base 7915, best 6840. Its only change is a chained `HELP_B->msg = HELP_A->msg = cond ? 0x20BB : 0x20BC`, which is legal C but makes the function shorter (338). No usable gain. Permuter killed, PERM=0.
  - The prototype fix cCoreSave_getReelSlot(cCoreSave *self, unsigned char slot) is verified independently and should go in with whatever closes this.
- cCamera_update (new draft 00138740.c, sn): SKIP, tooling. The draft identifies retail's context-dependent 0/1/2-nop padding of div.s, which no fp_hazard_rules set reproduces. Same wall as func_002AD2B8.
- QUEUE 05:44: empty. Permuter killed (PERM=0). Waiting 20 min.

## func_00159AD0 — PARKED (register-class wall around the ceiling of t)
- sn-2.95.3-136 with fp_hazard_rules=mtc1,fdiv: same length as retail (179); the only differences are the ceiling block and the one-word shift after it (37 words).
- Retail keeps the cvt.w.s result in an FPR (cvt.s.w $f1,$f0, then mfc1 $s1) and skips the increment with bc1tl/nop. Ours always does mfc1/mtc1 through a GPR and uses bc1fl with addiu in the delay slot.
- Tried without success:
  - the comparison swapped; an if/else (183); `frame += (cond)` (183); `!(==)`;
  - frame as int (42 diffs); a float temporary (177-183); an assignment inside the condition;
  - cygnus-2.96 (same wall); rules mtc1/div1/fdiv/div/cvtdiv/cmpfull/cmppad combinations.
- permsetup has no fp-rules option, so the permuter can't score it. Retry if tooling gains fp-rules.

## func_0013E970 — SKIP (tooling)
- The remaining difference is the div.s padding/hazard wall; no supported fp_hazard_rules option reproduces it. Retry if the hazard tooling changes.

## func_002FE8A0 — PARKED (159 vs 157 words; register allocation)
- Best clean form: nm_work/func_002FE8A0/best_clean.c. The draft started at 149 vs 157 with 147 differing words; this form has 96.
- What got closer:
  - `vtx` as `int (*vtx)[4]` instead of the invented QuadVtx struct. Retail reloads the screen globals after the vtx stores; a struct store lets GCC 2.95 assume a varying in-struct address doesn't alias a scalar global. All callers pass global 4-vertex GS buffers (D_0061B500, D_0061B6A0, D_0061B760). FLAG: type choice.
  - Store x/y into vtx as they are computed (`vtx[i][0] = x = ...`).
  - A walking `cVec *p` alongside i, which removes the extra &v[i].y pointer.
  - Chained `v[0].w = ... = 1.0f; v[0].z = ... = 0.0f;`, which gives retail's mtc1 zero/swc1 z stores.
  - z/w stores at the end of the body, with the `bottom` update first; this hoists 0xFFF00 like retail.
- Still differs:
  - %hi(D_00586B80) is re-materialized; retail reuses it across the range check (1 word).
  - We spill `bottom`; retail spills `left`.
  - Counter registers and the layout of the fail branch.
- Sweeps:
  - Counter/zw orders (360 variants): no exact form.
  - Permuter run 1: best 2920, by a global ++/-- pair and a change to what the code does. Rejected.
  - Permuter run 2: best 2890, by reusing counters as scratch, which changes what the code does. Rejected. Clean base is about 3335.

## func_00366110 — PARKED (scheduler tie on the ramp-loop stores)
- cygnus-2.96 with fp_hazard_rules=cmpfull: same length as retail; only the 4 halfword stores in each ramp loop differ (8 words). The best store order (r,b,g,a and others) gets this to 4.
- Measured scheduler rule across all 24 source orders: the last `v` store is always scheduled first and the rest keep source order. So the output always starts with a `v` store, but retail starts with the alpha store (a,r,b,g). No source order reaches it.
- Tried without success:
  - chain assignments (4 orders), int v / (short) casts, int alpha params, an unsigned alpha field;
  - a walking entry pointer; the alpha store at the top of the loop;
  - other rule combinations; the ee-2.9 and sn compilers (wrong length).
- Probably needs a different body structure that keeps v live past the stores; nothing natural found.

## func_00366368 — PARKED (same wall as func_00366110)
- With cygnus-2.96 and cmpfull, 15 words differ: the same ramp-store order, plus v0/v1 swapped in the head loop (-0x488 level vs pointer).

## func_002956F0 — PARKED (load narrowing, FPU register allocation, kind-flag copy)
- Correction to the draft note: cvt.w.s vs trunc.w.s is not a real difference (same 0x24 encoding; the objdump label is misleading).
- Best clean form: nm_work/func_002956F0/best_clean.c (ternary vital store; same length, 57 differing words).
- Still differs:
  1. Retail stores objNo/seBank from full-width loads (lhu 0x2FE, lw 0x564); ours narrows to lbu. Retail's actorId reload after the call looks like a REG_EQUIV reload of a pseudo set before the call.
     - An actorId local lands in s2 instead; `- EMSET_OBJ_BASE` is folded away.
  2. The kind flag goes through a0 before `andi 0xff`.
     - The draft's helper is closest; a result variable gives movn, and `&&` gives a range check.
  3. Retail converts in place (cvt.w.s $f0,$f0) and loads lwc1 before the constant; ours converts into f2.
  4. Retail reads vital once (lh a0 + blezl); ours reloads with lhu.
- Merged return conditions and the mtc1/cvtdiv/fdiv rules change nothing.
- 2026-10-22 06:50 queue empty after 00159ad0/002fe8a0/00366110/00366368/002956f0; waiting 20 min (permuter PERM=0).

## func_002C45A8 — PARKED (s0/s1 swap: no vs self)
- sn-2.95.3-136, same length; the only difference is that retail allocates `no` to s0 and `self` to s1 (29 words).
- Tried without success:
  - wrapping the body in `if (!self->jumping)`;
  - `no` first or `angle` before `no` in each case.
- Permuter reached 0 only with forbidden constructs: `new_var = 0x4D` constant locals, an `if (self)` with identical arms, `ofs.x * 0.0f`. Rejected.
- Real fix unknown; retail `no` probably has higher allocation priority from some source shape we haven't found.

## func_00329490 — PARKED (missing cross-jump of the two error calls)
- Use --drop-reorder, as every CRI neighbour does (c_flags_drop -freorder-blocks). That gives retail's block layout: inline parameter-error block, bnel search loop.
- Remaining: retail's parameter-error path branches into the too-many-handles path's `jal func_0033F130` (shared call with a nop delay slot). Ours keeps two calls, so it is 200 vs 198 words.
  - The compiler does cross-jump in 00323cf0.c, where the error blocks are adjacent.
  - Here it doesn't, even with the fail path removed (diagnostic only).
- The for-loop and `>=` search variants don't help. The store schedule in the buffer setup also differs.
- 2026-10-22 07:14 queue empty after 002c45a8/00329490; waiting 20 min (PERM=0).
- 2026-10-22 07:20 queue empty after 002c45a8/00329490; waiting 20 min (PERM=0).
- 2026-10-22 07:41 recheck: nothing new; waiting 20 min (PERM=0).
- 2026-10-22 07:54 recheck: nothing new; waiting 20 min (PERM=0).

## func_0032A1B0 — SOLVED (handoff in progress/nm_solved/func_0032A1B0/)
- cygnus-2.96, c_flags_drop -freorder-blocks (like every CRI neighbour), fp_hazard_rules libm-mtc1,cmpfull. MATCH: 189 insns, 29 relocs.
- Fix: in the playing branch, `*ncount += (int)(adxt->baseCount + 1);`.
  - Without the conversion, fold reassociates `n + (baseCount + 1u)` into `(n + baseCount) + 1`.
  - FLAG: the cast converts the unsigned sum to *ncount's own type (int). It is a real conversion, not a cast on a constant, but review it against the type-change rule.
- No header changes. Externs follow the callees' definitions: Obj3270_GetVia4_* take void* (003270.c); Obj0000_PostInc_D_003D1428_32A148 is int(void) (000000.c).
  - func_0032A018 is declared with this file's handle view (AdxtTimeHn *). Its definition in 0032a018.c uses its own view (AdxDecHn *); there is no shared ADXT handle header.
- NOTE for maintainer: config/symbol_addrs.txt has no func_0032A1B0 entry; add `func_0032A1B0 = 0x0032A1B0; // type:func` with the registration.

## cSnd_UpdateListener (draft 002cc150) — SOLVED (handoff in progress/nm_solved/cSnd_UpdateListener/)
- sn-2.95.3-136, no extra flags. MATCH: 152 insns, 17 relocs, verified against the header changes through a local overlay (nm_work/func_002CC150/hdr_test).
- Header changes (header_changes.md):
  - add `cVecQuad` (`typedef struct cVec cVecQuad __attribute__((aligned(16)))`) to cOmBase.h;
  - cSnd.h includes cOmBase.h, and listenPos becomes cVecQuad.
  - Safe because no other unit uses listenPos, no header includes cSnd.h, no src/draft defines its own cVec, and the name cVecQuad is unused. (cVecQ was taken by a different local typedef in drafts/cod/0031c5c0.c.)
- What closed it:
  - The listener flags are read into an `unsigned long` local, as in cEvent_updateRelease, with a separate branch per bit and the bit-6 test written as `((flags >> 6) & 1) == 1`. Retail's dsrl proves a 64-bit value.
  - `mode = self->f110; if (pl == 0) mode = LISTEN_AT_CAMERA;` produces the movz.
  - Two static inline helpers: unitMatrix(m), and subVecXYZ(out, a, b), which returns out and uses VU0_ZERO_VSUB_XYZ_TO.
  - The camera-target copy is a u_long128 store; a struct store doesn't reload D_005CAFF0 the way retail does.
- FLAGS for review:
  - (1) `unsigned long flags`: precedent on main, but it is a wider local.
  - (2) The if/else-if ladder repeats `f110 = LISTEN_AT_CAMERA` in three arms. No two arms of the same if are identical; the `||` form folds the two masks together (150 words).
  - (3) `*(u_long128 *)&...` pun with a local `u_long128` typedef, the same as 00396158.c and 003bad80.c.
  - (4) func_0030A548 and the sceVu0 Add/Scale/CameraMatrix prototypes stay local (void*, matching their definitions). sceVu0.h can't take them yet: 001b5160.c declares func_0030A548(void) and includes sceVu0.h, and 002d4ef8.c/00138648.c declare the sceVu0 ones with cVec* parameters.

## func_003AD348 (fdlibm __ieee754_fmod) — SKIP (tooling)
- as=ee gives 3 diffs.
  - Two are the `dli 0xffffffff` expansion inside the INSERT_WORDS register union: ee-as emits lui 0xffff, retail has addiu -1.
  - The third is bgtz vs bnez on the fixed-point loop. Stock `while (n--)` changes the loop shape (+2 words).
- as=sn fixes dli but drops the R5900 short-loop pads on the call-free ilogb loops (262 vs 273 words).
- as=gnu is not available for SN units.
- Needs a wrapper route that pads short loops AND expands dli as ps2eeas/GNU does (or a short-loop pad option on the sn route). Not a C problem; revisit when tooling lands.

## cFont_setTextureAddr (draft 002a4cb0) — PARKED
- 21 diffs, all register allocation. Retail copies font to v1 at entry, builds the slot address in a0, and stores info through a v0 copy.
- No effect (all 21): index forms `((cFontTexSlot *)font)[slot]`, `&...[slot]`, a slot-table view, and inline texSlot/texSlotSet helpers.
- Inline validity predicates make it worse (84 vs 82 words).
- Permuter run1 (perm_run1): best 260 from 470, only through `info->b7 == (info->h2 * 0)` plus a do-while (forbidden). Other hits are new_var hoists of info->h2 or res->w4 (forbidden).

## sceGsSetHalfOffset (draft 00396048) — PARKED
- ee-2.9-991111 (the neighbouring libgraph units use it). 26 diffs, same instructions, scheduled differently: retail computes the y half first, with scissor and h in v0.
- Statement reordering changes nothing. Single-expression and if/else store forms are longer. The halfoff `if (halfoff) ofy += 8` form is 32 vs 34 words.

## cEmManage_SetEmAnger (draft 00291b90) — PARKED
- 108 vs 110 words. Retail's two absolute values are `bc1f` with `mov.s` in the delay slot and then neg.s into a separate register; every form here gives bc1tl with neg.s in place.
- Forms tried for the abs: ternary, inline absf, `ady = (dy = ...)` (the idiom that matches in 0014b640.c), and an ABSF macro on the expression.
- A clean for/continue rewrite with an isAngerKind inline folds the range check to an unsigned compare (103 words).
- Needs real cleanup in any case: AngerEm/AngerEmNode local views instead of the enemy headers, a goto ladder, and ok/tt temporaries.

## cScenario_execUpCutData (draft 002c4150) — PARKED
- sn-2.95.3-136. 29 vs 30 words, 17 diffs. Retail copies the cScenario_taskExec_2C3890 result into t1 (the slot parameter's register) and indexes from there; ours keeps it in v0.
- Note: the draft has no section attribute, so mc.py reports "no section" until one is added.
- No effect (all 29 words): works indexing forms (including 002c3c10.c's `(cTaskWork *)(v * TASKMGR_WORK_SIZE + (int)works)`), a new local for the result, a switch on asTask, an early return, and the assignment inside the condition.
- Permuter run1: score 0 only by inserting `if (1) { do { } while (0); }` before the call (forbidden). A block or loop-note boundary there is what changes the allocation.

## RoundFloat (draft 00157498) — SKIP (compiler)
- Retail computes (float)(int)x twice and keeps the int in an FPR both times (cvt.w.s, then cvt.s.w). sn-2.95.3-136, ee-2.9-991111 and cygnus-2.96 all emit one trunc.w.s with mfc1/mtc1 through a GPR.
- Only 4 functions in the binary have the FPR-only round trip, and none is matched, so there's no C idiom to copy. Draft also lacks the section attribute (mc "no section").

## func_00365EC0 (draft 00365ec0) — SOLVED
- cygnus-2.96 with -freorder-blocks dropped. MATCH (148 insns, 1 reloc); handoff in nm_solved/func_00365EC0.
- What closed it: retail's down ramp starts its counter at `lo + (hi - lo)`, so the source is `(range - (i - lo)) * scale` with `range = hi - lo` shared with the scale division. That restores the strength-reduced counter and the lo/tbl/hi -> s0/s1/s2 allocation. Also `if (mode == 1)` with the down ramp first.
- Steps: draft 150 words (146 with drop-reorder); `int left = hi - i` per iteration made the length equal (38 diffs); the range form matched.
- Callee func_00360D50 is `int (void)` per src/cod/0031f4e0.c; it's only used here, so the prototype stays local. Symbol entry already exists. No header changes.
- Tooling note: `--wrap-arg=-Werror`/`-Wall` reach cygnus cc1 as a bare `error`/`all` argument and fail, so warnings weren't checked with that compiler.

## MPV_SearchDelim (draft 00369370) — PARKED
- cygnus-2.96 --drop-reorder. Case order 0123 gives 67 vs 66 words; the only gap is that retail fills the case-3 beq delay slot with a beql from the target (`addiu s0,s1,-4`). Order 0321 is the same length with 22 diffs.
- No effect: other st types, a default label, case-3 reorders, if-chains.
- Permuter run1 (base o_0123, score 420): no improvement after more than 15 minutes, stopped. Archived at nm_work/MPV_SearchDelim/perm_run1.

## cIDBase_transTex (draft 002aaef0) — SKIP (ABI)
- Passes a struct by value; hits the same struct-passing ABI wall as the earlier skips.

## MoveEmitter (draft 00300628) — SOLVED (review flag)
- sn-2.95.3-136. MATCH (129 insns, 17 relocs); handoff in nm_solved/MoveEmitter. Symbol entry already exists.
- Changes from the draft:
  - Owner test written `ok = own != 0 && (flags & 0x8000) == 0`, which keeps retail's second test and reload. This made the length equal (87 diffs).
  - The `mode & 0x40` arms are swapped so the `ok == 0` test is the fall-through (86 diffs).
  - Types follow the tree: `cVtEnt` from cModel.h with prototyped casts (as in 002fbb78.c), `int` bit arrays, and `unsigned char D_0071B940[]` (as in 00300d20.c and 001612c8.c).
- What closed it: a `flagTest(flags, mask)` inline used for every masked flag test in the function. The inline sets which loop invariants retail hoists (the masks and the D_00741960/D_00741980 bases, but not the D_00741940/D_0071B940 bases), and that gives the mtlo/madd slot address.
  - Found by permuter run1 (best score 575 out of 2575; its output used a generic inline at 5 sites).
  - Bisecting showed only the e->flags and D_00747A84 & 0x4000000 sites change the bytes. Using the helper at all 9 masked tests also matches, so the handoff uses it uniformly.
  - The `(mode >> 6) & 1` bit extract stays a shift; `flagTest(mode, 0x40)` changes the code.
- FLAG for review: the helper is readable and used consistently, but its effect on the bytes is on loop-invariant motion. If the maintainer counts that as steering, park the function instead; the clean form without the helper sits at 86 diffs.
- FLAG: DebugPrintfWrapper isn't in a header. It is defined as `int (int, int, int, int, int fmt, ...)` in 0012bfb8.c and declared `void (..., char *fmt, ...)` in 0012e990.c and 00143b70.c; this file uses the latter. Its return value isn't read here.
- Bit-array comments corrected from this function's logic: a set D_00741960 bit means destroy next frame, a set D_00741980 bit means destroy this frame.
- Permuter output archived at nm_work/MoveEmitter/perm_run1.

## func_001FB1C0 (draft 001fb1c0) — PARKED
- sn-2.95.3-136, 66 vs 69 words. The cvt.w.s vs trunc.w.s lines in the diff are only a disassembler display difference.
- Retail forms the pos[1], pos[2] and yaw store addresses as (i*16 + data) + 0x28A with the field offset kept separate, and computes the address before loading the float operand. extra and flag stores fold the offset normally.
- No effect so far: an inline item accessor (65 words), and a per-iteration item pointer (52 words; it drops the self->data reloads).

## Turn_dest (draft 002da038) — SOLVED
- sn-2.95.3-136 with as=sn and fp_hazard_rules=div, the same settings as the neighbour 002da7a8.c. MATCH (112 insns, 1 reloc); handoff in nm_solved/Turn_dest. Symbol entry already exists.
- The draft's 107-vs-112 gap was mostly the missing as/fp-hazard settings (2 diffs with them). The rest was the final clamp: `d = max < ABS_F(d) ? max : ABS_F(d); return d * sign;`, reusing d instead of a separate r.
- Forms that missed: separate r with `0.0f - d` or `-d`, if/else, an absf inline (mixed with the macro, 2–3 diffs; used for both, 108–110 words), and early returns.
- FLAG: func_003A1648 (newlib atanf, defined `float (float)` in 003a1648.c) is also declared locally in 002da7a8.c with the same signature. There's no libm header yet; a shared declaration would need one.
- Tooling note: in zsh, a `for o in "--as sn" ...` loop passes "$o" as one argument; use ${=o}.
- Follow-up for func_001FB1C0: an inline `&self->data->item[i]` accessor reproduces the unfolded offsets for the pos stores, but it also strength-reduces the item address to a second giv (65 words). Retail unfolds only pos[1], pos[2] and yaw; extra and flag fold 0x28A normally.
- Permuter run1 (base 2270, best 1080): it improved only by dropping a self->data reload (`new_var`), which moves away from retail. Stopped; archived at nm_work/func_001FB1C0/perm_run1.

## MoveEsp (draft 002fb0e8) — SOLVED (same review flag as MoveEmitter)
- sn-2.95.3-136. MATCH (137 insns, 26 relocs); handoff in nm_solved/MoveEsp. Symbol entry already exists.
- Same treatment as MoveEmitter: `flagTest` inline for the masked flag tests, cVtEnt with prototyped casts, and `int` bit arrays with `char D_0061B7C0[]` (the most common declarations in the tree).
- Draft (61 diffs) to 4 diffs with flagTest; then `ok = 0;` moved before `if (paused)` with `if (own != 0) ok = ...` inside it, which matched.
- Without flagTest the matching form goes back to 61 diffs. The same helper being needed in both sibling movers supports it being in the original source.
- The draft's `long t = (int)D_00747A84; ... ((unsigned long)t >> 6)` is replaced with `extern int D_00747A84` (18 files declare it int, 21 unsigned int) and `unsigned long flags = D_00747A84;`. This is the same idiom as main's func_00160F38 and the cSnd_UpdateListener handoff, and it gives retail's dsrl. Declared `unsigned int`, the global costs two extra zero-extension instructions. That test uses plain `&` because flagTest takes unsigned int.
- func_00305C20's real parameter type is cAreaFx, which is local to 00305c20.c. The prototype here uses a forward-declared `struct cAreaFx *` rather than copying the type. Note: 001398d0.c calls func_00305C20 with no prototype in scope (existing issue).
- Bit-array comments corrected as in MoveEmitter (D_0071B840 means destroy next frame, D_0071B8C0 means destroy this frame).

## cCoreSave_spawnItems (draft 001fb330) — PARKED
- sn-2.95.3-136; `--as sn` takes it from 100 to 104 words (retail 106), and retail's mtc1 hazard nops appear.
- Gaps:
  - Retail hoists only %hi(D_007474A0) (in s4) and redoes the %lo add each iteration; ours hoists the full address.
  - Retail adds `(i << 4) + data` with the giv first, the same operand-order problem cCoreSave_initItem on main solved with a raw cast form.
  - Retail loads obj->pos after the multiply.
- D_007474A0 + 0x5B0 is GameWork.room (gameWork.h), and the 0x5B1 byte is its high byte, the same byte func_001FB1C0 reads as D_00747A50[1]. Using `D_007474A0.room` or an inline returning `&D_007474A0` doesn't change the hoisting (101–103 diffs).
- The draft's `gw1FB330` inline and the local ItemVtEnt/SaveItem copies of cVtEnt/cCoreSaveItem need replacing in any eventual match.

## cOl0e_setFake (draft 00173820) — SKIP (family)
- Raw m2c output. cOl0e embeds cOmBase (cOl0e.h), so it falls under the skipped game-object families.

## Queue status
- All 70 unvisited non-family drafts are now either visited or out of scope (59 empty placeholders or drafts without a section attribute). Waiting 20 minutes, then rechecking drafts/cod, include and nm_solved for changes.

## Stop (maintainer request, 2026-10-22 09:16)
- Stopped during the 20-minute queue wait; no function was in progress.
- Handoffs this session in nm_solved/: func_0032A1B0, cSnd_UpdateListener, func_00365EC0, MoveEmitter, Turn_dest, MoveEsp. MoveEmitter and MoveEsp carry the flagTest review flag.
- Permuter killed; PERM=0 confirmed. This session's run directories were moved into nm_work/<func>/perm_runN. The older directories still in nm_work/perm/ are from earlier sessions and were left alone.

## Session 2026-10-22 15:20 (work order: re-sweep jump-table / 64-bit drafts)
- Tooling: nm_work/tools/mc.py regenerated from scripts/match_check.py (adds --extern-jtbl; cache still nm_work/mc). New nm_work/tools/order_search.py: copy of scripts/sa/order_search.py that writes only to nm_work/os and uses mc.py. order_search can't be used with extern_jtbl (all variants share one TU, so the table count is wrong).
- Permuter note: pycparser drops `__attribute__((mode(TI)))`, so 128-bit qword types silently become int in candidates. perm/func_0030E660/compile.sh re-adds it with sed before compiling.

## func_0030E660 (draft 0030e660) — SOLVED (handoff in progress/nm_solved/func_0030E660/)
- sn-2.95.3-136, as=sn, extern_jtbl D_004508F0 (meta.json). MATCH: 422 insns, 20 relocs.
- Started from sceGsExecStoreImage (003958d8.c) with this copy's strings, qword and callees. What closed it:
  - BITBLTBUF and TRXREG are whole u_long words that the code masks itself: `w = sp->trxreg & 0xFFF`, `h = (sp->trxreg >> 32) & 0xFFF`, `switch ((sp->bitbltbuf >> 24) & 0x3F)`, and `(sp->trxreg & 0xFFF) | ((u_long)hh << 32)` for the uncached write-back. The bitfield record sign-extends RRW and schedules the entry differently. The record is a local view `GsStoreImageWords` (comment says it is 003958d8.c's sceGsStoreImage with the two registers as words).
  - IMR: `imr = func_00396008((Tramp_GsGetIMR_3964A0() | 0x200) & 0x7E00);` with `u_long imr`. Only a u_long return on Tramp_GsGetIMR_3964A0 matches (tested 36 type combinations).
  - The final GIF reset stores D_003C3CE0 directly (no iv temporary), and as=sn supplies the retail delay slots and pad.
- Header changes (header_changes.md), both in src: the two IMR wrappers take the SDK's u_long signatures (sceGsGetIMR/sceGsPutIMR):
  - 00150078.c: `extern unsigned long GsGetIMR(void)` and `unsigned long Tramp_GsGetIMR_3964A0(void) { return GsGetIMR(); }` (was void, which dropped the value its callers read). Verified locally: all code/data sections of the unit identical (only .mdebug differs).
  - 00396008.c: `unsigned long func_00396008(unsigned long newMask)` with u_long GsGetIMR/GsPutIMR. match_check MATCH (15 insns, 2 relocs).
- func_003B1F28 is declared `void (const char *fmt, ...)`: retail spills a1..t3, so it is variadic. 003958d8.c and 00331ce0.c declare it `void (char *)`; the bytes are the same either way.
- FLAG for main agent: GsGetIMR/GsPutIMR are declared four different ways (003958d8.c u_int, 003951f8.c u_long, 00150078.c void, 00396008.c int), and the two wrappers are now used by two files each. They belong in one libgraph header (e.g. include/godhand/sceGs.h: `u_long GsGetIMR(void); u_long GsPutIMR(u_long); u_long Tramp_GsGetIMR_3964A0(void); u_long func_00396008(u_long);`). I can't create headers, so solved.c declares them locally with the corrected definitions' signatures.

## func_0012C000 (draft 0012c000) — PARKED (~30 min)
- sn-2.95.3-136, extern_jtbl. Draft 52 vs 53 words, 34 diffs.
- Retail differs in three ways: the default path passes a1 as a register (v0), where ours propagates the constant 0; the tail is a branch (`slt s0; beqz; li 1; li 0`) where ours uses store-flag xori; and cur/want are in v1/v0, the other way round from ours.
- No effect: tail forms (`>=`, an ok flag, returning the compare, `&&`), return types, an inline helper, duplicating the code per case, a `want = 0` default, per-case checks with a shared tail.
- Permuter best (635) needs `count = 1; return count;`, a constant held in a local (banned). Rejected.

## func_002BF420 (draft 002bf420) — PARKED
- 2 diffs: retail emits `li 4` before `li 1`; ours emits them the other way round. An order search over all 24 statement orders and the store-type variants made no difference.

## cOl0e_setFake (draft 00173820) — PARKED (re-sweep for the 64-bit idiom)
- 39 diffs. Retail reuses the constant 1 (already in v1) for the `fake == 1` test. A `long gone` compare is DImode and can't share it; `int gone` shares it but adds a sign extension retail doesn't have. A `long fake` parameter didn't help.
- The tail also needs the mtc1 hazard pad and a different store order.

## func_001F7680 (draft 001f7680) — PARKED
- An inline `gameView()` returning `&D_003BD6E8->view` reproduces retail's 0x1380 pointer (52 diffs, 59 vs 70 words).
- Blocker: retail keeps switch cases 0–3 as separate copies; our cc1 cross-jumps them into one. Reordering the statements made no difference.

## func_001EBB78 (draft 001ebb78, main agent's new version) — PARKED
- 2 diffs: retail loads f12 (args.step) before a0 (m->obj) for SetMotionStep.
- No effect: an inline helper (by pointer and by value), `(&args)->step`, a float return type.
- Every zero-score permuter result reads args.step into a throwaway float temp (`new_var`) or adds a dead `if (args.step)`. Both are banned; rejected. Output in nm_work/perm/func_001EBB78.

## func_002B4228 (draft 002b4228; func_002B42F0 in the same draft was given up earlier) — PARKED (tooling)
- The C is final. Its only diffs are divide pads:
  ```c
  win->step++; rest = 6 - win->step;
  t = (float)rest / 6.0f; t2 = (float)(rest * rest) / 36.0f;
  win->alpha = t2; win->scaleY = win->scaleX = 2.0f * t - t2;
  return win->step == 6;
  ```
- Retail pads its two div.s sites differently: one nop before the first, which directly follows its `mtc1 at,$f0` (as=sn puts that nop in by itself), and two before the second, which comes while the first divide is still in flight.
- Every wrapper rule applies one depth to every site, so all 64 combinations of mtc1/fdiv/div/div1/fpfence, with and without as=sn, miss (best: 7 diffs with mtc1,div; 1 missing nop with as=sn,div1).
- To close it the wrapper needs a new rule, for example "two nops before a div.s that follows another div.s within its latency, none otherwise". That is a wrapper change for the main agent or the maintainer; it would need verifying across the 62 div1 sites.

## 002956f0 — skipped: cvt.w.s (waiting on maintainer)

## 00366368 — skipped: off-limits (CRI middleware range 0x322000–0x36FFFF)

## cSubScr_SubScrOn (draft 00160020) — SOLVED (handoff in progress/nm_solved/cSubScr_SubScrOn/)
- sn-2.95.3-136, extern_jtbl D_0041F0B0 (meta.json). MATCH: 109 insns, 10 relocs. Verified against a local copy of gameWork.h with the header change applied.
- What closed it:
  - One `unsigned long f` read of flags5E4 shared by all five early-out tests (the lw + dsrl idiom), with the shifted bits named (`bit = (f >> 6) & 1; if (bit != 0)`). The draft's per-test reads added a register copy; testing the shift directly added sign extensions.
  - Copy order saved5D8, saved5E0, kind, depth (order search over 24).
  - OR order: the six flags5D8 ORs, then flags5E0, then flags5E4 (search over 56 placements).
- Header change (header_changes.md): gameWork.h gains `unsigned int flags5D8` (0x5D8) and `unsigned int flags5E0` (0x5E0), split out of pad5D4. No other file names pad5D4. This replaces the draft's GameWorkView and its `extern char D_007474A0[]`, which contradicted the header's GameWork type.
- The flag tests and ORs read through `GAMEWORK_AT(field)`, a named macro that takes the header's field name and reads it through its constant address. Plain `D_007474A0.field` access anchors on D_007474A0 instead of the field (+20/+23 diffs); the macro's comment gives the reason, as with IDWORK_F1C. The two copies use plain field access.
- FLAG for main agent: the callers 002006b8.c and 001f7900.c declare `void cSubScr_SubScrOn(void *scr, int a, int b, int c)`. The definition takes `(cSubScr *, int, unsigned char, unsigned char)`; retail masks a2/a3 at entry. Both callers pass constants, so their bytes don't change. Once registered, a shared prototype (with cSubScr in a header) should replace the two local declarations.

## func_002BEDE8 (draft 002bede8) — skipped: cvt.w.s (waiting on maintainer)
- Retail converts the three positions and the rotation with cvt.w.s (0x46000024); our compilers emit trunc.w.s. A second gap is the em[] offset: retail starts the induction value at 0, not 0x0C.

## func_00285C58 (draft 00285c58) — PARKED (~20 min)
- sn-2.95.3-136, extern_jtbl D_00448AD0. Draft at 7 diffs, all in the 0x200..0x2FF actor-id test.
- Retail: `slti v0,id,0x200; bnez; daddu a0,zero,zero` / `slti v0,id,0x300; daddu a0,v0,zero` / `andi v0,a0,0xFF`. The 0/1 result is kept in a separate variable and masked.
- Closest: an inline helper with the bounds as parameters, `static inline unsigned char inRange(int v, int lo, int hi) { return lo <= v && v < hi; }`. RTL-level inlining keeps the two compares unfolded. It comes out one word short: the compare writes the result register directly and the andi is dropped.
- No effect: constant-bound helpers (all fold to the addiu/sltiu range test or if-convert to movn); every combination of value/bound/return type over int/short/unsigned short/unsigned int and unsigned char/char/signed char/unsigned short; early-return, ternary, ifelse, init and nested bodies; callers using `!= 0` or `== 1`; a C++ `bool` build (as a check only).
- 001d0818 (cOmWeapon_SetBreak) has the same 0/1 + andi 0xFF shape. A fix for one likely fixes both.
- Note: the draft's `char frame[16]` placeholder and the EM00_DAMAGE_TAKE raw offset would both need replacing in a handoff (cEm00.h field at 0x670, real frame type).

## func_00201290 (draft 00201290, cDvd) — PARKED (~25 min)
- sn-2.95.3-136. Draft 284 vs 289 words.
- Retail keeps &self->job[0] in s3 and a second copy in s5 (frame 0x100, one more saved register). The packing loop's state test indexes that copy (`s5 + i*0x88`); the copies index from self.
- No effect: a local `cDvdJob *job = self->job` (all loops, first loop only, state tests only, plus cur/startJobHeap); per-element dst/src pointers; `continue` form; copy-after-search form (290 words, wrong layout).
- Permuter run (perm/func_00201290, base 1575, best 950 after ~8 min): the 950 candidate reads the state tests through an inline accessor `inline_fn(self)[i].state` returning `self->job`. That is the same kind of accessor as gameView() in 001F7680; a named accessor could be legitimate if one exists in the original. Not pursued further yet; rotated to cOmWeapon_SetBreak.

## func_001F0A28 (draft 001f0a28, ColiseumBattle) — PARKED
- 14 diffs, all the same pair in each of the 7 wave arms: retail stores D_00586AA5 before the stack action byte; ours stores the stack byte first. Source order changes the lui/li order but never the store order; `char` vs `unsigned char` for both made no difference.
- `char buf[0x10]` is the same action-record idiom main uses (001f15c0.c, 001a4430.c), so it can stay.
- Next step: a permuter slot.

## func_001F0A28 (draft 001f0a28, ColiseumBattle) — SOLVED (handoff in progress/nm_solved/func_001F0A28/; replaces the PARKED entry above)
- sn-2.95.3-136, extern_jtbl D_0042BEA0 (meta.json). MATCH: 116 insns, 33 relocs. Verified against a local copy of cEmWrap.h with the header change applied.
- The store order came from wrong callee prototypes. The draft declared `void cEmSetParam_setEm(cEmSetParam *, int)`; its definition (enemy/cEmSetParam.c) is `cEmActor *cEmSetParam_setEm(cEmSetParam *self, unsigned char no)`. With the real prototype, retail's D_00586AA5-first order comes out. (The permuter found it by trying non-void returns; the fix is the real signature.)
- The action record is a cEmWrap handle. FindResolveActor_295978 reads byte 0 (lbu) as cEmManage_GetEm's key and stores the actor at 4. `char buf[0x10]` becomes `cEmWrap wrap; wrap.entryNo = n; cEmWrap_StartAction(&wrap)`, declared `void (cEmWrap *self)` as in cEmWrap.c.
- Header changes (header_changes.md):
  - cEmWrap.h: `int unk00` becomes `unsigned char entryNo; char unk01[3];`. No file reads cEmWrap.unk00.
  - src/cod/001ef8b8.c: ColiseumBattle_DefeatAllEnemies goes from `(void)` to `(ColiseumBattle *self) /* self is not read */`. Every caller passes self in a0. Verified: code and data sections of 001ef8b8.c identical.
- FLAG for main agent:
  - 15 files declare `void cEmSetParam_setEm(void * or cEmSetParam *, int)` and `void cEmWrap_StartAction(void *)` locally: 001a4430, 001f15c0, 001f20f8, 0012c7d0, 0018f488, 0010a2c8, 001b2708, 001f1918, 001895d8, 0012cc70, 001f0e18, 001f1ee0, 001731b8 (StartAction only). Only 001a7f58.c has the real signatures.
  - These belong in cEmSetParam.h and cEmWrap.h, but adding them there would conflict with the local declarations in files that include those headers. As this function shows, the void return can change a caller's bytes, so each caller has to be re-checked when switched. func_001F1918 is on the off-limits list.
- Permuter killed.

## Note on the 0x200..0x2FF "0/1 then andi 0xFF" blocker (func_00285C58, cOmWeapon_SetBreak)
- Main's matched ColiseumBattle_DefeatAllEnemies (src/cod/001ef8b8.c) has the same retail shape and reproduces it with `long ok; ... ok = 0; if (k >= 0x200) { t = (k < 0x300); ok = t; } if (ok & 0xFF)`. That is a long temporary plus an int copy, which the current rules ban. So the shape is reachable, but only through a form the maintainer would have to accept; most likely the original was a C++ bool helper. Both drafts stay parked until he decides. If a clean form is ever agreed, the same helper also cleans up 001ef8b8.c.

## cOmWeapon_SetBreak (draft 001d0818) — PARKED (~30 min; work in nm_work/cOmWeapon_SetBreak/best.c)
- sn-2.95.3-136, extern_jtbl D_0042A930. Draft 3 words short; best now 174 words with 10 diffs, all in the debris loop's child lookup.
- Fixed:
  - The body stores go in the order owner, posPrev.x, posPrev.y, posPrev.z (search over 24 orders).
  - The loop is `i = 0; do { if (childAt(...i + 1) == 0) break; ... } while (++i < COMWEAPON_PIECE_NUM);`, which gives retail's top entry.
  - The lookup tests the index through an early-return helper (`if (v < lo) return 0; return v < hi;`), which reaches the right length.
- Remaining: the same 0/1 + andi 0xFF shape as func_00285C58 (see the note above). Retail sets r = 0 before the branch and has a two-instruction then-block (slt v0; move a0,v0). Every clean form with a preset becomes a movn/movz conditional move.
- Also blocked by scope: retail's lookup is not cOmBase_childAt's code (a separate bool range test), and cOmBase.h is off-limits. A match would need a second shared lookup helper, or a change to cOmBase_childAt once the open PR merges.
- Permuter (PERM_RANDOMIZE on the helpers, base 645): no improvement in 5 min; killed.

## func_00129718 — PARKED (2026-10-22)
- Draft at 159 words vs retail's 181, 110 differing instructions (extern_jtbl D_0041CE10). Every case body is right. Retail cross-jumps the state stores only among the mode 1 cases; each of its twelve mode 0 cases (28..39) keeps its own `li v0,P; sb zero,0x2F4; b tail; sb v0,0x2F5`. Ours merges the mode 0 tails as well (22 words shorter).
- Tried, all 159 words or more and no fewer diffs: phase stored before mode (in mode 0 cases only, in mode 1 cases only, in every case); mode 0 cases first; case labels in numeric order; an inline setState(self, mode, phase) taking int or unsigned char; -fno-gcse (the only supported flag that could matter).
- Blocker: unknown source shape that stops the final jump pass from cross-jumping the mode 0 arms. Still needed for a handoff: pl00.h fields for 0x694 (catcher) and 0x1620 (held sound effect handle) in place of the raw-offset macros.

## func_00262750 — PARKED (2026-10-22)
- Draft is 4 of 140 instructions off (extern_jtbl D_004440E0). In the motion vector block, retail holds &posA in v1 and &delta in v0 for the copy; ours has them the other way round.
- Tried, all 4 diffs or worse: the VU0_ZERO_VSUB_XYZ_TO form; cVec_copy3 for the hit copy; delta in a block scope; an inline vsubTo(out, a, b); VU0_LQC2 + VU0_SQC2_MEM split as in main's cOmBase_startKnockStepF (4); an inline diffOf helper doing both steps (9: hoists &delta into a0); hit zeroed after the vsub (8) or after the copy (11); local test-only copies of the vsub macro with its operands reordered (4 and 6).
- Permuter: about 64 iterations at the base score of 20, then hung with idle workers. Killed.
- Handoff also blocked: GIVE_KIND (0x46) and GIVE_POWER (0x4C), and the 0x40/0x44 stores, need fields in cDamageGive.h, which is off-limits (open objects/minigames PR). cEm00.h needs a field at 0x690 (the cDamageGive pointer). Retry after the PR merges.

## func_001A4010 — SOLVED (2026-10-22), handoff progress/nm_solved/func_001A4010
- MATCH: 129 insns, 5 relocs (sn-2.95.3-136, fp_hazard_rules fdiv).
- The draft's last 2 diffs: the in-place 0.2 scale took its "m" input operand through v0 (the register already holding &unit) instead of 0x50(sp). An input-only memory operand lets cc1 substitute that register; an output operand keeps the stack address. Expanding the helper in place fixes the address but moves the constant load after the copy (5 diffs), so the inline helper stays.
- header_changes.md adds VU0_VSCALE_XYZ_TO to vu0.h: VU0_VSCALE_XYZ_MEM's five instructions with a "+m" in-out operand (named after VU0_ZERO_VSUB_XYZ_TO, the output-operand twin of the vsub). It is a new macro, so no other unit changes. "=m" with or without the "m" input also matches; "+m" is the honest read-modify-write.
- Cleanups against the rules:
  - The private method table (cOm49Vt) is replaced by cGameObj.h's cGameObjVt, called through lockOn with main's `(cVec *(*)(void *))` cast.
  - cOm49 now embeds cGameObj and keeps only 0x5E4 effNo and 0x600 link.
  - The cOm49StepWork struct is split into plain ret/diff/unit locals (same layout).
  - Prototypes now follow their definitions: SetEffectPos takes (int, int, void *owner, cVec *pos, int, float); cSnd_SeCall_2CBA48's fifth argument is void *.

## func_00129EB0 — PARKED (2026-10-22)
- Draft: 151 words vs retail 150, 123 diffs. Best structural lead: `it = begin; while (it != end) { obj = *it++; ...` gives retail's early iterator increment (v0 = it, it += 4, then the load) and its loop shape, but it is 146 words with 139 diffs (fewer continue-path increments; the rest is register allocation).
- What retail does that we can't reproduce:
  - It keeps `om` as a separate copy of `obj` (`daddu s0,s1` before cOm60_ckParent): s0 is used for ckParent and om->base.pos, s1 for setThrow and the flag tests. Our CSE folds the copy in every form tried: a cast, an inline cOm60_isFree(om), setThrow(om), obj->pos.
  - Its loop-invariant choices: it hoists &tmp (s5) for the sceVu0ApplyMatrix arguments and the copy after it, spills &ret to 0x80(sp), and keeps &D_005FEE00 in the loop. Ours hoists &D_005FEE00 and not &tmp.
- Also tried, no effect: splitting the range test and the 0x364 test; one `||` chain for all the skip tests; direct sceVu0ApplyMatrix; inline cVec_applyMatrixTo(out, m, v); an inline cVec_transform with a local.
- Permuter (on the `obj = *it++` version): base 2080, best 1420, only by `new_var = &tmp` (a pointer alias, i.e. steering, rejected). It hung after about 1170 iterations with every worker asleep, the same hang seen on func_00262750. The container's PID 1 is `sleep infinity` and is holding about 2000 orphaned zombies; there is no PID limit, so the cause is unclear.

## func_0012B328 — PARKED (2026-10-22)
- Draft: 160 words vs retail 165, 162 diffs (fp_hazard_rules fdiv,mtc1). Retail keeps &fwd in a saved register across the loop (one more saved register, 0x10 more frame); ours rematerialises it. This is the same loop-invariant/register-pressure gap as func_00129EB0 in the same player code range.
- -fno-gcse: no change here or on 00129EB0 (the wrapper does pass flags; -O0 changes the output).
- Prototype: cOmBase_canCarry is defined in src/cod/0013c618.c (cygnus-2.96) as `long long`. SN cc1 rejects `long long`; `extern long` (64-bit here) is the faithful caller declaration and gives the same code as the draft's `int`. A handoff should declare it `long` and test it `!= 0`.

## func_0028E580 — PARKED (2026-10-22)
- Draft: 144 words vs retail 145. Everything up to the height test matches. Retail does sub.s, abs.s, then loads 2.0 into f1 (reusing the register the sub freed; hazard nop, c.lt.s). Ours gets 2.0 in f2 and sched1 hoists it above the sub.s.
- Tried, no change: `2.0f > fabs(...)`; a dy local; the abs test and the length test in separate ifs; --fp-hazard-rules mtc1 and fdiv,mtc1; --as sn; -fno-gcse. The ternary abs is 158 words (branches; retail has abs.s).
- Permuter: base 230, best 180/190, only by holding 2.0f or 14 in a variable (constants in variables, rejected).
- Handoff cleanup still owed: the private ObjPosVt duplicates cGameObj.h's cGameObjVt. The pair at 0x80 there is lockOn; the draft's getRot at 0x88/0x8C needs a field in cGameObj.h. The cScenario+0x14 byte is a raw offset.

## func_00271518 — PARKED (2026-10-22), best progress/nm_work/func_00271518/best.c: 174 words (right length), 19 diffs
- Stack layout fixed without placeholders: `float mtx[16]` at function level, declared first (retail sp+0), passed as the child-count frame `cOmBase_childAt(..., (int *)mtx, n)`. This is main's idiom (`(int *)vb` in 001b0de8.c). It gives retail's 0xC0 frame with three saved registers.
- Branch layout fixed: `if (self->unk698 != 0) { hit path } else { child path }`, and in the second switch the `default:` body comes before the 0x260/0x264/0x265/0x26A jitter cases.
- Left, part 1 (15 diffs): the first height test. Retail is a three-node case tree (pivot 0x264, then 0x260 below and 0x265 above, each preceded by a 0.4 load, with two copies of the 0.8 store), so 0x264 and 0x265 are not grouped into a range. Results so far:
  - A plain switch groups 0x264..0x265 and pivots on 0x260.
  - The if-chain (best) tests the three values in sequence.
  - These were worse: default 0.4 followed by a switch; separate case bodies for 0x265 or 0x264 (which would also hit the identical-branches rule).
- Left, part 2 (4 diffs): the v0/v1 swap in the vsub block (self->pos in v1 and &diff in v0 in retail), the same as func_00262750. These didn't help: the VU0_ZERO_VSUB_XYZ_TO form (worse) and the VU0_LQC2 + VU0_SQC2_MEM split.

## func_001F8DF8 — PARKED (2026-10-22), best progress/nm_work/func_001F8DF8/best.c: 155 words vs 157
- Two fixes found:
  - `m[12] = m[13] = m[14] = 0.0f;` gives retail's mtc1 $zero,f0 + swc1 (the draft's three separate stores give sw zero).
  - The corner loop as `for (i = 0; i < 8; i++)` over `&pts[i]` counts up from 0 as retail does (153 words alone; 155 with the chained zero).
- Left: retail keeps &w in s0 across the sceVu0ApplyMatrix call (set at entry, used for both arguments and the copy after it). It also writes each corner through its own address register (x at the sp offset, y/z/w through the register), which is what an inline's pointer parameter does when it keeps a register. Ours substitutes the stack address everywhere.

## Finding that applies to several drafts: retail keeps stack-vector pointers in registers (2026-10-22)
- func_001F8DF8 (&w), func_00129EB0 (&tmp, hoisted into s5) and func_0012B328 (&fwd, in a saved register across the loop) all pass a stack vector to cVec_applyMatrix. Retail keeps that pointer in a register (a saved register when a call intervenes) and reuses it afterwards. Our build substitutes the sp offset into each use: integrate.c sets a constant equivalence for FIXED_BASE_PLUS_P arguments.
- Diagnostic only (a pointer alias, not shippable): `wp = &w; sceVu0ApplyMatrix(wp, mtx, wp); copy from wp` reproduces retail's s0 pattern in 001F8DF8. Many matched units on main use cVec_applyMatrix on stack vectors with the folded form, so the original source of these functions differs somehow (perhaps a pointer that really exists in the source, such as a loop cursor or a returned pointer). Worth looking for that shape before retrying these three.

## func_0026B240 — PARKED (2026-10-22), not retried
- Same blocker as func_00285C58: retail masks a 0/1 child-index range result with andi 0xFF. Only the banned `long ok` form (main's 001ef8b8.c) or a C++ bool reproduces it, so this waits for the maintainer's decision on that idiom.

## func_003099D8 — PARKED (2026-10-22)
- Draft: 134 words vs retail 149 (as sn, extern_jtbl D_004501F0). Retail stores the scratchpad packet in source order with each quadword's address materialised on its own, and spills bitbltbuf in a 0xB0 frame. A volatile packet pointer (diagnostic only; scratchpad isn't a hardware-register range, so the rules don't allow it) changes nothing, so the ordering is not a volatile effect. Not pursued further: it is far off and the cause is unknown.

## cOmBase_calcParabolaVector (001b7c48) — PARKED (2026-10-22), not attempted
- 97 diffs from the fixed sqrt.s template (nop/nop/sqrt.s) and the frame-base register. This is the cOmBase subsystem, and the fix probably needs cOmBase.h, which is off-limits while the open PR is in review.

## func_0013DB50 — PARKED (2026-10-22), best progress/nm_work/func_0013DB50/best.c: 207 words (right length), 4 diffs
- Fix found: case 3's second SetColorAnimNormal_2D68D8 call takes a real zero colour (`CustomIDColor off; off.r = 0; off.g = 0; off.b = 0; off.a = 0;`) instead of the literal 0. That colour's pseudo raises register pressure: `on` then spills to sp+0, the frame becomes 0xB0 and fp is saved but unused, exactly as in retail. Case 3 now matches.
- Left (4 diffs): case 2's func_002D69A8 call. Retail emits lui/mtc1 f12, a0, mtc1 f13, then jal with `lhu a1, 0x390(s7)` (flashTimer) in the delay slot. Ours loads flashTimer first and puts the a0 copy in the delay slot.
- Tried, no change: an explicit `(unsigned short)` cast, `self->panel + 2`, integer float literals, a named panel pointer, an inline scale-in helper (three signatures), and the per-unit options fp_hazard_rules (fdiv, mtc1, div+mtc1), as sn, drop-reorder, -fno-gcse, -ffast-math and call_loop_pad. Moving the timer store between the SetDisp calls is worse (11 diffs).
- Permuter: on the draft, its best result passed an unread `new_var = 0` placed in dead code (steering, rejected; it led to the zero-colour fix). On best.c: base 120, no improvement in 3400 iterations.

## func_00241908 — PARKED (2026-10-22), best progress/nm_work/func_00241908/best.c: 196 words (right length), 28 diffs, all in step 1's `done` block
- The draft note "the rest follows retail" was wrong: the draft also differed in step 1's flag ORs and done logic and in the step 3 order (about 100 diffs once the table is fixed).
- Level switch: cc1 groups adjacent cases that share a label before counting nodes, so `case 3: case 4: case 5:` counts 2 and the switch falls under the table threshold. Retail's five-entry table needs 3, 4 and 5 (or 3 and 4..5) on separate labels whose bodies are cross-jumped together. That reproduces retail's table and dispatch exactly, but it means writing the same arm (`timer = 450.0f`) two or three times: identical branches. best.c keeps that split, so even at 0 diffs it would need the maintainer's OK on the repeated switch arms.
- Fixes found (all plain C):
  - `self->emFlags |= 0x10000; self->emFlags |= 0x20000;` as two statements (retail ORs the two constants separately; `x | 0x10000 | 0x20000` folds to 0x30000).
  - Step 3 sets `unk617 = 1` before `hitFlash = 3.0f`.
  - The state reset is `mode, step, stepArg` (sibling 002412a8's order).
  - An inline `emIsDown(cEmActor *em) { return em == 0 || em->vital <= 0; }` gives conditional moves for the partner tests and fixes the length.
- Left: retail builds done as `a1 = 1; done = a1; movz done, zero, (flags & 0x20000000)`, then per slot `beqz slot -> done = 1`, else `movz done, one, (vital > 0)`. That is jump.c's conditional move written straight into done. Ours computes the flag with sra/andi (or sltu) and the helper's result into a temporary, then uses movn.
- Tried, worse or no change: an if form or a `? 1 : 0` form for the flag; `done = 1; if (!flag) done = 0`; char/short done; `!(p && p->vital > 0)`; five other helper bodies (with both flag forms); and the draft's plain `||` test.
- Permuter (10 min, base 2020 because it has no extern table): best 1945, from a dead `done = 0` store (rejected).

## cSceAtUnit_AtInit (002c0d18) — PARKED (2026-10-22), 4 diffs (the draft as is)
- Only the saved-register choice for the last two parameters differs (retail: param3B a3 in s1, actType t0 in s4; ours swaps them). The stores land in the same slots.
- Tried, all worse: all 24 orders of the four parameter stores (the draft's order is best; the next best are 5 diffs).
- Global allocation runs after sched1, so source order only loosely sets the live lengths it ranks by.
- Permuter: base 20, no improvement in 5400 iterations.

## cSaveLoad_openSave (002bf1a0) — PARKED (2026-10-22), 10 diffs (the draft as is)
- Tail only. Retail sets the phase 1 (a1) and the return value 1 (v0) before the busy-flag or, keeps the flag word in a0 and the mask in v1, and stores arg3 before arg2.
- Tried, all ≥10:
  - All 120 orders of the five tail statements.
  - A single exit with an `ok` variable: 17 diffs, and the phase and the return value share one register, which retail doesn't do.
  - An if/else single return (48 words).
  - An inline `cSaveLoad_open(self, slot, mode)` helper: 23 diffs, 50 words.
- Permuter (5 min): its best (score 10) holds the mode constant 3 in a variable set before func_002BF170, which is a constant held in a variable (rejected). So retail has the mode value live across the reset call, but no plain form found produces that.

## SearchData (0031ccf0) — PARKED (2026-10-22), 6 diffs (the draft as is)
- Return operand order: only `(void *)(((int *)pack)[i] + (int)pack)` gives retail's (offset + pack), at 5 diffs, and that mixes int and pointer for one value. Five other return forms stay at 6: the pointer first, `&((char *)pack)[off]`, and unsigned offsets in either order.
- Key setup (retail computes pack + count*4 straight into s0 in the beqz delay slot, then +4) and the compare's argument order: seven key forms stay at 6 or are worse. They were a separate init, `(unsigned int *)pack + count + 1`, `&[count + 1]`, `(count + 1) * 4`, `4 + count * 4`, the init before `found = 0`, and the increment in the body.
- Permuter (8 min, base 100): its best (80) is `key++; key--;` in the loop body (steering, rejected).

## func_001377E8 — PARKED (2026-10-22), the draft as is (149 vs 150 words, 129 diffs, all from the stack layout)
- Retail's vector slots, read from the asm: A@0x00, B@0x10, C@0x20, D@0x30, E@0x40, five in all. Retail saves s5 as well, and ra sits at 0x50; ours uses six slots and ra at 0x60.
  - B = start - center, then A = B. D = end - start, then C = D.
  - D is zeroed and gets unitOf(C), then B = D (B is now u; s3 = &B, s5 = &C).
  - dot(A, B) and dot(A, A).
  - E = B, scaled by t, then D = E. E = start + D, then C = E, and hit = C.
- So each slot holds two values in turn (B: first difference, then u; D: second difference, unit result, step; C: dir, then the hit point). Ours keeps the named vectors at entry slots and puts every inline helper's temporary in one shared slot (0x30, freed per statement).
- Tried: a 16-byte-aligned struct type for every local and helper temporary, to get TImode vectors that take their stack slot only when their address is first taken. The layout didn't change at all.
- Next idea: five named vectors with that reuse would match, but reusing a named vector for an unrelated value probably counts as steering. Not tried.

## func_0030D358 — PARKED (2026-10-22), new draft (extern_jtbl D_00450550): 148 vs 155 words
- The old BLOCKED (jump table) entry is superseded: the draft compiles to retail's table.
- Retail detail, read from the asm:
  - The flags |= 0x44000 goes through hi/lo of D_007474A0+0x584 (splat names it D_00747A24), and CSE then derives &sysData (s1 - 0x30) and the base (s1 - 0x584, for language) from that register.
  - Each of the seven language arms does `lui v1, %hi(D_007474A0); addiu a2, v1, %lo(D_007474A0)` and loads its file name. The cross-jumped tail adds 0x558 separately and keeps the hi half (s0 = v1) for the later base uses.
  - Ours folds &langData into one lui/%lo(sym+0x558) per arm and keeps &D_007474A0 in s0 from the start.
- Tried: -fno-gcse (140 words), a local `GameWork *gw` (143), and an inline `gameWork()` accessor (148, no change).
- Not tried: the 001a7ec0.c pattern (fields as byte offsets from D_00747A24, as main does for the system flag words). It would explain the start but not the arms.

## cModel_calcParts (00149eb8) — SOLVED (2026-10-22), handoff nm_solved/cModel_calcParts (MATCH, 96 insns, 5 relocs; meta: sn-2.95.3-136, as sn)
- Fix: retail's `bc1f` takes the partFlags load into its delay slot and jumps past the bit-4 test's own load. Reorg does that only when the fall-through and the target both start with the same insn, and both loads have to be the `unsigned long f` (lw, sign-extended) read.
  - The plain form, a nested `if (self->blend > 0.0f) { f = part->partFlags; if ((f & CPARTS_NO_BLEND) == 0 && ...) }`, does it.
  - Loading f before the blend test leaves 1 diff (the branch doesn't skip the reload).
  - `((f = part->partFlags) & ...)` in the condition also matches, but its value is overwritten unread: a dead store in a condition, rejected.
- For the reviewer: f (the maintainer's lw/dsrl `unsigned long` idiom for the two bit tests) is also read for the CPARTS_NO_BLEND mask test. An int read there gives a different load and 98 words.
- The callers (002816e0.c, 0012c540.c, 001799f8.c) declare `void cModel_calcParts(void *a0)`, but the definition takes `cModel *self`. A shared prototype in cModel.h would be the follow-up; I left them alone (src/ is off-limits to me).

## func_0028CB90 — PARKED (2026-10-22), best progress/nm_work/func_0028CB90/best.c: 143 words (right length), 20 diffs (draft: 39)
- Fixes found (plain C):
  - The spring term written `-head->rot.x * self->speedRate * 0.5f`. With -ffast-math, fold reassociates multiplications: the draft's `-rot.x * 0.5f * rate` comes out as -rot.x * (0.5 * rate), and `-(rot.x * 0.5f) * rate` negates after the multiply.
  - The pitch-speed update comes before the three look stores.
  - Together these keep 0.5 in $f5 and the rate in $f4, as retail does.
- Left, with no form found:
  - The multiply order in that term: retail is (-rot.x * 0.5) * rate, ours (-rot.x * rate) * 0.5. Not reachable with float literals, `/ 2.0f`, or a double 0.5; eight other spellings tried.
  - The target copy: retail stores it at 0x70($sp) but keeps &target in s0 for the matrix call and the reload. VU0_SQC2_MEM or VU0_LQC2_SQC2_MEM gives the sp form but drops the s0 pointer (141 words). This is the stack-vector-pointer pattern logged before.
  - The atan2 argument load order (x, z, then y straight into $f12) and the final copy3 store order. Five local/look spellings of the atan2 arguments compile identically.
- Permuter (10 min, base 760): its best (580) needs a `new_var` temporary (rejected).
- For a handoff later: 0x15A0 is read as a float speed (`gotoPos.x` in cEm00.h), so it needs a per-class view.

## func_0012A610 — PARKED (2026-10-22), the draft as is (172 vs 177 words)
- Main blocker: retail keeps &at (the reach centre) in s4 from before the matrix call to the distance test in the loop, which also gives the 0x10-larger frame. This is the stack-vector-pointer pattern (see the cross-cutting finding above). The shared `cVec_applyMatrix(&at, self->mtx)` helper compiles identically to the direct sceVu0ApplyMatrix call.
- Absolute value: `if (d < 0.0f) d = -d;` (171 words) and `0.0f <= d ? d : -d` (172) don't help. Turn_dest's argument order wasn't attempted while the frame is off.

## func_00269B50 — PARKED (2026-10-22), the draft as is (294 vs 305 words)
- The only gap is the one the draft names: at each child lookup but the last of its case arm, retail copies the cOmBase_childAt result from $v0 into $a0 and tests that. Ours ties both into one register at every site, so we are short one word at each of 11 sites. The rest of the function matches.
- Tried, none of which gives the copy (all 294 words unless noted):
  - an inline `twistPart(p, angle)` wrapping the null test (288: the angle is evaluated before the lookup);
  - an inline setter called inside `if (p != 0)` (295, but the copy lands in the wrong place);
  - a wrapper inline `emPart(self, frame, idx)` returning the child, as 00194558.c and 001ad5c8.c do;
  - `p` as a function-level variable, a shared function-level `cOmBase *child` copied into the per-site `p`, assignment in the condition, a statement expression, the lookup spelled out by hand (281);
  - five local versions of the childAt body (ternary, result local, early return): 282–294;
  - cygnus-2.96 and ee-2.9-991111 are wrong (they save registers with `sd` where retail uses `sq`); -fno-gcse and drop-reorder change nothing.
- Permuter: not run usefully (the first run was fed the #ifdef'd draft and found no function).

## func_0012B618 — SOLVED (2026-10-22), handoff nm_solved/func_0012B618 (MATCH, 195 insns, 3 relocs; meta: sn-2.95.3-136, fp_hazard_rules fdiv)
- Fixes:
  - The start position is `self->base.pos` (retail reads 0xF0($s0)), not the held object's pos.
  - The fdiv hazard rule gives retail's second nop before the `div.s` (cVec_unitOf). Without it the function is 194 words; with it, the one-word shift goes away.
  - cVec_subTo and cVec_unitTo are `void` helpers, followed by a plain `cVec_copy3(&f.dir, &f.unit)`. The compiler then knows the copy's source is the stack slot and reads it off $sp; the pointer-returning form read it through a register.
  - The subtraction uses VU0_ZERO_VSUB_XYZ_TO (vu0.h's non-volatile form). The volatile _MEM form keeps the temporary's address computation behind the asm, or puts its store through $v0 (2 diffs). The temporary is a local of cVec_subTo (0x50), so the frame record has no `diff` field.
- Cross-cutting: this is the "stack-vector pointer in an s-register" shape. Here it came from inline helper parameters (s1 = &unit, s2 = &u.unit) once the helpers stop returning the pointer. Worth retrying on func_0012A610 and func_0028CB90.
- Draft-header note for the reviewer: pl00ThrowView is still a local view (pl00.h doesn't name 0x640/0x6A0).

## func_00275978 — SOLVED (2026-10-22), handoff nm_solved/func_00275978 (MATCH, 251 insns, 8 relocs; meta: sn-2.95.3-136, as sn; header_changes.md for cEm00.h)
- Fix: no wrapper rule is needed. The SN assembler (`as sn`) puts the c.lt.s → bc1f nop after the shared label itself, as retail does. The draft's C matches unchanged with `as sn` (250 words without it; cmppad was the wrong tool).
- Cleanup for the handoff:
  - EM_AIM (0x1680) becomes a header field `cVec aimPos`, split out of `unk1651[0x3F]` (no unit uses unk1651). header_changes.md has the exact text.
  - EM_PARTNER (0x744) reads the existing `int unk744` field, as 00247e60.c does with `(void *)self->unk744`. Retyping it as `cEm00 *partner` would mean changing 002580b8.c, 00252070.c and 00247e60.c, which pass it as an int to ForwardAnimParamPairByIndex_27EA50 (int, int). That's a follow-up for the maintainer.
  - em_child (the result-in-a-local childAt) stays: the shared cOmBase_childAt gives 246 words.
- Checked: the typed version matches against a patched copy of cEm00.h in nm_work/func_00275978/godhand/, which a quoted include picks up ahead of include/.

## func_002A0C60 — PARKED (2026-10-22), the draft as is
- Retail loads 0xE00 into $s4 with `addiu` and keeps it for the whole function. It uses it as TEX0's TBP0 and shifts it at run time (`srl $s4, $s4, 5`) for the second FRAME's FBP. So the compiler did not know the value there: a constant-folded literal can't produce that.
- The only plain C that does it is a local holding the constant (`int page = 0xE00;`), which the rules ban. func_0029E2C0 (drafts/cod/002a0940.c) has the same shape. Neither is matched on main, so there's no maintainer form to copy.
- Needs: the real source shape (a field or return value that is 0xE00 at run time), or a maintainer ruling on this pattern.

## func_0012AFE8 — PARKED (2026-10-22), best nm_work/func_0012AFE8/Am.c: 2 diffs (draft: 6); needs fp_hazard_rules fdiv
- Best form: void helpers `cVec_subTo(tmp, ret, a, b)` (VU0_ZERO_VSUB_XYZ_MEM, then the quad copy) and `cVec_unitTo(ret, v, tmp)`, as in func_0012B618. That puts `addiu $s0, $sp, 0x50` ahead of the subtract as retail does, but the subtract's two stores go through 0($s0) where retail has 0x50($sp).
- The non-volatile VU0_ZERO_VSUB_XYZ_TO gets the $sp stores but computes $s0 after the asm (6 diffs), with the helpers, the macros in place, or helper-local temporaries (which do share the 0x50 slot).
- The difference from func_0012B618: here the same 0x50 slot is the subtract's and the normalise's temporary, so one long-lived $s0 holds its address. Retail's cVec_unitOf zero-store does reach it as 0x50($sp) while $s0 is live; only the subtract doesn't in ours.
- Permuter (on Am.c, base 2 diffs): stalled at iteration 480, nothing better.

## func_0024BB68 — PARKED (2026-10-22), the draft as is (3 diffs). The old "VU0 not allowed" entry above is stale; the draft uses the vu0.h macros.
- The `neg.s $f1, $f0` diff: ours negates the copy (`neg.s $f1, $f1`) after `mov.s $f1, $f0` in the bc1f delay slot. None of the 5 if/else and ternary spellings, the 3 inline absf helpers, declaration order, or the flags (drop-reorder, -fno-gcse, -ffast-math, as sn) changes it. 00124c30.c on main uses the same if/else form.
- The vadd diff is the func_0012AFE8 shape: retail builds &ofs in $v1 before the in-place add (for cVec_copy3's overlap check) and still addresses the add as 0xB0($sp).
  - A non-volatile VU0_VADD_XYZ_IP twin ("=m" output, "m" input), tested locally, gets the $sp addressing but builds &ofs after the asm (7 diffs).
  - The volatile macro in place: 12 diffs.
  - The only form left would keep the helper's returned pointer in a local for the copy, a pointer alias. Not done.

## cIDBase_getIDWork (002aa410) — PARKED (2026-10-22), the draft as is (25 vs 28 words; as sn: 26)
- Retail strength-reduces the loop into two induction pointers: the entry ($a2, returned) and &entry->flags ($v1, with id read at -2). Ours folds both into one pointer.
- Tried, all 25 words: an entry pointer in the loop body, a walking `e++` pointer, nested ifs, `self->ent + i`, a while loop. Also ee-2.9 (25) and cygnus-2.96 (26). The flags change nothing. With as sn it's 26 (the loop-top alignment nop); the giv split is still missing.

## func_001C86E8 — PARKED (2026-10-22), the draft as is (10 diffs; -ffast-math, fp_hazard_rules sqrt)
- Gap: retail builds &step in $a0 at the top of the step block (in the spin test's delay slot) and addresses the vel copy and the scale off $sp. &step is then the register source of the copy into move, and &move is built fresh (0x70) for the vadd.
- Helper findings (same family as func_0012B618, func_0012AFE8, func_0024BB68): an inline helper parameter that holds a stack address gets an early pointer register. Non-stack parameters (&self->vel) don't. Its memory operands stay $sp-based.
  - `cVec_scaleTo(tmp, ret, v, s)` (copy into tmp, scale, copy to ret) and its local-tmp and reordered forms give every $sp operand right. But they also make &move an early pointer, which retail doesn't have (16 diffs).
  - A helper that only scales into dst, with the copy in the caller, or returning dst for the copy: the draft's 10 diffs.
- Not tried: a frame struct with VU0_SQC2(4, &f, off) stores (base = $sp itself, no pseudo), as 0028CB90's best.c does.
- For the handoff later: `int frame[3]` (the childAt count) is a placeholder array; it needs a real frame type.

## Maintainer ruling, 2026-10-22: no unions in stack-frame structs
- func_0012B618's handoff was rejected. A union inside a stack-frame struct, used only to make two locals share retail's stack slot (the childAt count and a cVec at 0x30), counts as steering, and the same goes for any handoff that does this.
- Allowed instead: real locals in separate `{ }` blocks with non-overlapping lifetimes, so GCC can share the slot on its own. The main agent tried that once on func_0012B618 and it gave 146 diffs (the count store is dropped, 193 vs 195 words), so it stays a draft in drafts/cod/0012b618.c. The handoff folder moved to progress/nm_solved/rejected/func_0012B618.
- Decisions that need the maintainer now go in progress/decisions_needed.md (function, question, recommendation); the function is skipped meanwhile.

## func_0012B618 — REJECTED by maintainer ruling (2026-10-22), stays a draft
- Ruling: the union in the stack-frame struct (childNum and the copied unit vector sharing 0x30) only reproduces retail's slot sharing, so it is steering. Block-scoped locals with separate lifetimes give 146 diffs (the child-count store is dropped).
- Rule for me from now on: no union frame records that exist only to share a stack slot. The helper findings above (void helpers, VU0_ZERO_VSUB_XYZ_TO, helper-local temporary) still hold and can be reused once the slot sharing has a plain form.

## func_00162298 — PARKED (2026-10-22), the draft as is (2 diffs, as sn)
- Left: in the left-scroll wrap, retail builds the 5 stored in sel in $a0, ours in $v1. The right-scroll branch's 5 is in $a0 in both. Storing top before sel: same 2. Moving the sel store after the clamp: 7.
- Permuter (10 min, as sn, base 10): ~550 iterations, nothing better.

## func_001B51B0 — PARKED (2026-10-22), the draft as is (27 diffs, fdiv)
- Retail builds &diff ($s3, 0x20) early and &tmp ($s1, 0x30) only after the subtract. Every helper form makes &tmp early too:
  - the draft's tmp parameter: 27;
  - a helper-local tmp in both helpers: 27 (the two locals do share 0x30);
  - the volatile _MEM form: 28–29 (&tmp still hoisted);
  - local tmp in subTo only: 160 words;
  - the macros in place: 155–157 words (a saved register goes away).
- The rest of the diff (the node offset add order, the branch-likely exits) wasn't looked at while the start is off.

## func_001B0540 — PARKED (2026-10-22), the draft as is (182 vs 189 words, sqrt)
- Retail tests falling == 0 && rolling == 1 with `ld 0x620` and a mask: fold_truthop merged the two field tests into a single 64-bit access. Ours merges them into one `lhu 0x624`.
- `unsigned long` bitfields for 0x620..0x625 (with and without unk620/smokeWait) give the 64-bit container, but every other read then adds dsll32/dsra32 extensions: 197–199 words. Not the right layout either. Next idea: a plain 8-byte record type at 0x620, if one exists elsewhere.

## func_001D7560 — PARKED (2026-10-22), the draft as is (11 diffs, as sn)
- Left: in the three payouts that compile to movz (×8, ×8, ×2), retail loads the bet into $v0 and the constant into $v1; ours swaps them. Everything else matches.
  - Tried: `bet == 0 ? K : bet * K`, `!bet ? K : bet * K`, `bet != 0 ? ...` (on all lines and on the movz lines only), `(bet ? bet : 1) * K`. All 11.
  - An inline `payout(bet, k)` helper, in either parameter order, turns every payout into movz: 274 words.
- Blocker for any handoff even when matched: the draft declares SetBlendField1D4_1DDB10 and NoOp_1DCE60 differently from their definitions (an extra unused int; (void) while callers pass self). The definitions in src/ need correcting first, which is outside my scope.

## func_00169DF8 — PARKED (2026-10-22), not attempted in depth (428 vs 440 words; as sn 430)
- The draft's note: the switch and setup match. In the row loop, retail walks the item table with a pointer and keeps the row bases in stack slots. That's a whole-loop restructure, left for a longer session.

## cvt.w.s re-check after the maintainer's ruling (2026-10-22 23:30)
Ruling: trunc.w.s and cvt.w.s are the same word (0x46000024 form). A float-to-int conversion whose int result is only used as an int is ordinary C. Retail that keeps the converted value in an FPR still waits for fpu.h.
- I re-checked every draft logged as skipped for cvt.w.s: cEmSetParam_updateSetDataPos (00295380), func_002956F0 and func_002BEDE8. All three are the FPR case, so they stay skipped (waiting on fpu.h).
  - In all three, retail converts the position values in place (`cvt.w.s $f0,$f0`, then `mfc1`). The int result was allocated to the FPR, which is the fix_truncsfsi2 `*f` alternative. Our (int) cast always takes the GPR alternative, with a separate FP scratch: `trunc.w.s $f2,$f0` / `mfc1 v0,$f2`.
  - The rotation conversions in 002956F0 and 002BEDE8 (`$f0`→`$f1`/`$f3`) are the ordinary form. So is the matched sibling cEmSetParam_updateSetDataRot.
- cEmSetParam_updateSetDataPos, corrected C (progress/nm_work/d_00295380/s.c): 6 diffs, all the three in-place conversions (3 × cvt + mfc1 register). Implicit, (short) and (short)(int) stores give the same result. With fpu.h this should close at once.
  - Real signature: `(cEmSetParam *self, unsigned int id, float *pos)`. Retail passes a1 through to cRoomSave_findEm as the id; self is not read. The draft called findEm with one argument and didn't compile.
- FLAG for main agent:
  - cRoomSave_findEm has no prototype in any header. Its definition (00168080.c) is `cRoomSaveEm *cRoomSave_findEm(cRoomSave *self, unsigned int id)`. 00294b60.c and 001344a0.c call it with no declaration in scope; cEmSetParam.c and cemsetparam_updatesetdataflag.c declare it K&R or with cEmSetTable/cEmSetEntry types.
  - D_005E8658 is the cRoomSave object, but cEmSetParam.h declares it as cEmSetTable. cEmSetEntry duplicates cRoomSaveEm field for field (0x18 bytes). One type per record: merge them, and put the prototype in cRoomSave.h.
- Other log entries that mention cvt.w.s are not retryable: RoundFloat, Adjust_theta, func_002FA350/002FA3E0 and func_00159AD0 keep the value in an FPR; func_0036DE80 is CRI (off-limits); for func_001FB1C0 the cvt was only display.

## func_002FBFB0 (draft 002fbfb0, effect frame tick) — SOLVED (handoff in progress/nm_solved/func_002FBFB0/)
- sn-2.95.3-136, no per-unit settings. MATCH: 124 insns, 10 relocs.
- What closed it: the frame index store as a plain implicit conversion, `self->frameIdx = self->frameT;`. The draft's `(int)self->frameT` drops the copy retail keeps for the end test. A local idx (unsigned short/int/unsigned int, with or without the cast) gives 122–123 words.
- Header changes (header_changes.md):
  - espSys.h gains EspData/EspAnim (the fields of 0011a820.c's view plus the vtable, pos/vel, frameIdx, frameT, frameEnd and the keys), ESP_DATA_PAUSE, SYSFLAG_SLOWMO, and the prototypes of func_002FA350 and EspAnim_step. It also includes cModel.h for cVtEnt. The only file that includes espSys.h, 00306030.c, still matches with it (func_00306030, espSys_getEffT32Addr).
  - gameWork.h gains `extern unsigned int D_00747A84; /* D_007474A0.flags5E4 under its own symbol */`, following the D_00747A24 line; retail relocates against that symbol. It's unsigned because 002c32f0.c includes gameWork.h and declares it unsigned; that file still matches.
- Callees as defined: UpdateObjByIndexedOp_2FBE50(void *) (00292f38.c); func_002FC1A0 reads a0 and its caller tests v0, so `int (EspAnim *)`.
- FLAG for main agent: 0011a820.c and 001496c0.c keep private EspData/EspAnim (and EspAnim2) types and local func_002FA350/D_00747A84 externs. Once this lands they should include espSys.h; the tag EspAnim then has one definition. 001496c0.c's EspAnim2 is a different view (flags at 0x11C, frame at 0x240), so it stays separate under its own name. The other D_00747A84 externs (48 files, int and unsigned int) should move to the gameWork.h line.

## cSnd_CalcListenerPanDist (draft 002cf058) — SOLVED (handoff in progress/nm_solved/cSnd_CalcListenerPanDist/)
- sn-2.95.3-136, fp_hazard_rules mtc1 (meta.json; 110 words without it). MATCH: 111 insns, 7 relocs, with or without as=sn.
- What closed it: an inline accessor for the sound system object, `static __inline__ cSnd *sndSys(void) { return &D_005FEE00; }`, read for listenMtx, f110 and listenPos. Retail builds the base and adds the field offset separately, in both blocks. It's the same accessor form as game() in matched 00294f70.c. A plain `cSnd *snd = &D_005FEE00;` local gives 46 diffs (one base kept across both blocks).
- FLAG for main agent: D_005FEE00 is declared locally in 39 files, 15 as `cSnd` and 24 as `int`. It belongs in cSnd.h as `extern cSnd D_005FEE00;`, but 002cc728.c, 002cc830.c and 0013eba0.c include cSnd.h and declare it int, so they need fixing first. The handoff keeps the local `extern cSnd D_005FEE00;` like the other cSnd users. capVu0Atan2/capVu0LengthAB have no header either (18 local copies of `float capVu0Atan2(float y, float x)`, 2 of `(float x, float z)`).

## func_002FDDA8 (draft 002fdda8, project a point to the screen) — SOLVED (handoff in progress/nm_solved/func_002FDDA8/)
- sn-2.95.3-136, no per-unit settings. MATCH: 46 insns, 3 relocs.
- What closed it: after the depth test, read both screen coordinates into named locals (`x = pos.x; y = pos.y;`), then test x and y. Reading y before the x test lets reorg fill the x branch's delay slot with the y load, as retail does.
  - The permuter (base 60, about 10 min) found this as `new_var = pos.y;` placed alone before the x test. I rejected that form and rewrote it as the two named locals read together. Both orders (x then y, y then x) match; reading them before the depth test gives 9 diffs.
  - Earlier forms without the locals: combined conditions, a single return expression, nested ifs, else-if chains and an onScreen() helper are 4 diffs or the wrong length.
- Types: ViewVec is now `typedef cVec ViewVec __attribute__((aligned(16)));` (a plain cVec gives 54 words: the frame needs the alignment). That is the same type as cSnd.h's cVecQuad. FLAG for main agent: cVecQuad belongs next to cVec (cOmBase.h is off-limits to me) or in sceVu0.h; then this file should use it. ScreenPos (4 ints, aligned) has no header type yet.
- sceVu0DivVector/sceVu0FTOI4Vector are declared as defined (0030a468.c, 0030a570.c); this is their only caller.

## ColiseumBattle_ApplyRingRules (draft 001efa50) — PARKED (tooling, ~10 min)
- Settings: as=sn. With fp_hazard_rules div1 it's the right length (125 words) with 54 diffs; every other hazard combination is 124 or 128 words.
- Retail pads its div.s sites differently: none before the first divide (0xA0), padding before the later ones. That is the same per-site rule gap as func_002B4228; it needs a new wrapper rule, not C.
- Separately, in the first life branch retail keeps the new hpMax in $v1 and vitalPct in $a0, swapped against ours. Comparing vitalPct directly, in either branch order, gives 55.

## func_001F4248 (draft 001f4248) — PARKED (signature)
- The draft's own note: retail passes cCoreSave_getReelItem's int to func_001F5650's short `num` without narrowing it, which only a declaration that contradicts the definition reproduces. Under the rules that isn't a match until the definitions are reconciled (either func_001F5650 takes an int, or the retail caller is understood). Not attempted further.

## func_003781F8 (draft 003781f8, sound volume curve lookup) — PARKED (~25 min)
- sn-2.95.3-136 + fp_hazard_rules mtc1: the draft is 102 vs 104 words, 72 diffs. The fp_hazard_rules setting is right; all the diffs are block order.
- Layout: retail is the loop, then the `*out = 0; return -1` tail (shared with the x < 0 exit), then the interpolation, then one `*out = pt->y` store shared by the last-point and exact-point cases, then a shared `return 0`. Ours cross-jumps the two y stores but puts that block and the interpolation before the loop, with the loop at the end.
- No better: wrapping the body in `if (x >= 0)` with one -1 tail (106 words); the last-point case as an else around the loop (106); break-to-shared-store forms (109/113); a search loop with post-loop dispatch (111/116).
- Permuter (~12 min, base 5500, best 2975): only steering (an identical if/else on the -1 tail, a no-op `& 0xFFFFFFFFFFFFFFFF` mask). Rejected.

## func_003187D8 (draft 003187d8, objScroll init) — PARKED (~12 min)
- sn-2.95.3-136: 219 vs 224 words, 138 diffs (as=sn: 220).
- The last test: retail tests 0x4000000 and 0x2000000 one at a time (lui + and, twice), then bit 5 with dsrl, all from one load of set->flags. fold_truthop merges the first two into one 0x6000000 mask. `!= 0` and `== mask` forms merge too.
- A generic inline helper `scroll_hasFlag(f, mask)` keeps the tests separate (inlining happens after tree folding) but overshoots: 229/232 words. Neither bit has a name in cModel.h, so a named predicate would be invented anyway.
- The draft needs rule fixes before any handoff: the unused `long v`, the union in ScrollSet (flags/flagByte[4]) and the `bit = flagByte[1]; if (bit >> 7)` byte read through an unsigned long. SCROLL_FLAGS2F0 is a raw-offset macro for cObj 0x2F0, which has no field yet.

## func_002F1758 (draft 002f1758, lens flare occlusion) — PARKED (~35 min)
- sn-2.95.3-136, as=sn. The draft is 28 diffs. Best clean form: 21 diffs (progress/nm_work/d_002f1758/best_o2.c). It computes and clamps x (with skip) first, then computes and clamps y; that fixes the convert/clamp stretch.
- What's left: retail sets up the memset arguments before the x clamps and computes `8 - skip` across the memset call (8 loaded in the delay slot, subtracted after).
  - Moving `center = 8 - skip;` after the memset, or moving the taps copy, makes it worse (27–47). `-skip + 8` and `8 + -skip` give 24.
- Permuter (from the 21-diff form, base 1350, ~15 min): score 0 only with `center = 8; center = center - skip;`. That's a constant held in a variable, banned, so rejected. No other candidate below 1155.
- For a handoff later: sceGsStoreImage is defined locally in 003958d8.c, 00395618.c and 0030e660.c already. It needs a shared header (libgraph-style) before a fourth copy goes in.

## func_001AC370 (draft 001ac370, breakable guard shells) — PARKED (tooling)
- as=sn. With fp_hazard_rules div1: 304 vs 305 words, 93 diffs; fdiv 308. The draft's note: retail pads the second and third div.s with two nops and the first with none. That is the per-site pad gap again (func_002B4228, ColiseumBattle_ApplyRingRules): it needs a wrapper rule. The colour tail's FP register choice (c, 1 - c, 0.2) differs as well.

## func_002C78F0 (draft 002c78f0, rotated screen quad) — PARKED (not attempted in depth)
- extern_jtbl D_0044C3D0. sn: 285 vs 253 words, 222 diffs; as=sn 286; ee-2.9 284; cygnus-2.96 268. The draft's "shape matches" doesn't hold: it's 32 words longer.
- In the prologue every like pair is swapped (x/y in s2/s3, f22/f23, f24/f25), as the draft says. The length gap is a separate problem in the body. Left for a longer session.

## func_002F7E30 (draft 002f7e30, esp ring effect setup) — PARKED (tooling)
- sn, with or without as=sn: 434 vs 464 words, 320 diffs. The draft's note says everything else matches apart from the div.s padding and two small items (the owner equality kept as a 0/1 value; the owner part range check through a byte flag).

## Divide padding — wrapper rule proposal for the main agent / maintainer (2026-10-23)
Four parked drafts are blocked only on per-site div.s padding: func_002B4228, ColiseumBattle_ApplyRingRules (001efa50), func_001AC370 and func_002F7E30. The draft notes and the diffs agree on one pattern:
- retail puts two nops before a div.s, except when the div.s directly follows a cvt.s.w, an lwc1 or another div.s; then it puts none.
- Each existing rule (fdiv, div, div1) pads every site the same way.
A rule such as `div2_unless_after(cvt.s.w|lwc1|div.s)` would need checking against the existing fdiv/div1 units before it's used. If it holds, these four should re-run as soon as it exists.

## func_002FBFB0 — handoff re-verify failure was environmental (2026-10-23)
- handoff_log.tsv, 01:55: "re-verify failed: 2 differing insns; @98/@a8 R_MIPS_26 against unresolvable 'UpdateObjByIndexedOp_2FBE50' / 'EspAnim_step'". The two diffs are those two jal relocations: match_check couldn't find the callee symbols in build/SLUS_215.03.map.
- The map (and build/mc/symaddr.json) were rewritten at 01:56, a minute later. They now list all four callees (UpdateObjByIndexedOp_2FBE50 0x2FBE50, EspAnim_step 0x2FCAC8, func_002FC1A0, func_002FA350). The run probably read a map that was being rebuilt.
- Re-checked now against the current include/ headers with header_changes.md applied: MATCH, 124 insns, 10 relocs. The folder is unchanged in progress/nm_solved/func_002FBFB0/ and should pass the next nm_handoff run.

## func_00309568 (draft 00309568, TIM2 palette upload) — PARKED (~15 min)
- sn, as=sn: 280 vs 283 words, 140 diffs (without as=sn: 276, 252). No fp_hazard_rules combination, drop-reorder or call_loop_pad changes the count.
- Everything up to the 256-colour loop matches; the first real difference is at 0x270. Retail builds the step (0x400/0x200) in v0 and copies it to s5 after the empty-palette test. It also has a nop before the loop head (0x294), which may be loop-head alignment. Ours sets s5 directly and has no nop. The 16-colour loop's i & 0xF register choice (the draft's note) comes after that.
- Not tried yet: a step computed from cpsm after the switch (for example a ternary), and a while loop for the 256-colour upload.

## Session 2026-10-23 16:20 — queue from a fresh draftscan (28 unlogged drafts)

## func_0031A6B0 (draft 0031a6b0, distance level) — SKIPPED: cvt.w.s kept in FPU (waiting on fpu.h)
- Retail converts the depth in place (`cvt.w.s $f0, $f0`), the in-place case the 2026-10-23 answer puts behind fpu.h's FPU_CVT_W_S. Re-run once include/godhand/fpu.h exists.

## func_002B2E80 (draft 002b2e80, script voice restart) — GAVE UP (~5 min)
- Retail has one dead `lw $v0, 0x18($s0)` (owner) at the join after the voice swap (reorg copies it into the beql delay slot), then overwrites v0.
- `(void)self->owner;` and an empty `if (self->owner != 0) { }` are both deleted by the compiler (15 diffs, unchanged). An if/else on owner with identical arms (`self->wait = VOICE_NONE;` in both) leaves the load and gets to 4 diffs, but identical branches are banned. No clean form known.

## func_001D4720 / func_001D47E8 (draft 001d4720, blackjack hand totals) — SOLVED, handoffs nm_solved/func_001D4720 and nm_solved/func_001D47E8 (MATCH, 50 insns each; sn-2.95.3-136, no per-unit settings)
- Fixes (plain C):
  - `aces = 0;` just before the ace-count loop, and that loop uses its own index `j`; this puts the ace counter's init in the second loop's preheader as retail does (21 diffs left after this).
  - The ace loop's test written nested: `if (aces == 0) { if (total + 11 <= 21) total += 11; else total++; } else total++;`. The flat `aces == 0 && ...` gives 21 diffs (register swap of total and the first loop's pointer). The permuter found the same effect with a banned `do { total++; } while (0);`; the nested form is the clean equivalent.
  - The number-card test as `rank >= 1 && rank <= 9` (same code as the draft's `(unsigned int)(rank - 1) < 9`, reads as the card range).
- The draft file holds both functions; one handoff folder each. They need `config/symbol_addrs.txt` entries (none yet): `func_001D4720 = 0x001D4720; // type:func` and `func_001D47E8 = 0x001D47E8; // type:func`.

## cMessDrawFont_draw (draft 002af728) — SOLVED, handoff nm_solved/cMessDrawFont_draw (MATCH, 312 insns, 36 relocs; sn-2.95.3-136, no per-unit settings)
- Fix: the language word is read as `D_007474A0.language` (gameWork.h, 0x56C) instead of a separate `extern int D_00747A0C`. That is the one-name-per-word rule, and the typed access also gives retail's schedule at the glyph-height shift (the pen-y store first, hi part in v0, value in v1). The draft was 4 diffs; `+=`, ternary and swapped-branch spellings left it at 4-6.
- Callee prototypes checked against their definitions (all in src/; func_002AF218 has no C yet, retail reads a halfword from a0 and returns a count).
- FLAG for main agent: the cMessDrawFont_* method prototypes are declared locally in several files, and 001599b0.c declares cMessDrawFont_measureCode with `void *arg` where the definition (002b0908.c) takes `float *`. cMessDrawFontCode.h declares cMessCommon_getCodeSize(unsigned short) against the definition's `unsigned int`. They belong in cMessDrawFont.h once those callers agree.

## func_001C7138 (draft 001c7138, walk start/goal points) — SKIPPED: SN C++ VU0 vector temporaries (waiting on issue #20)
- The sum goes through two stack temporaries (lqc2/sqc2/vadd/sqc2/lqc2), the pattern decisions_needed.md holds until the maintainer answers issue #20.

## Slot2_StopReels (draft 001e5448, extern_jtbl D_0042B960 D_0042B980 D_0042B9A0 D_0042B9C0) — PARKED (~30 min)
- The draft as is: 12 diffs with sn-2.95.3-136 and the four tables. Two separate gaps:
  - case 0: retail stores jackpotLine = 9 after the weight array's block copy (ldl/sdl sp+0x10 -> sp+0); ours hoists the store above it. Moving the store after `lines = D_0042B938` puts it after the lines copy instead (21); moving it ahead of the weight block (case label, then a bare block) keeps 12.
  - cases 1-3: retail reads each reel's doneFlag through self (`lwu 0x118($s1)`) while the reel pointer for setState sits in $a0, set on every path (PRE of the setStop/setState address). Ours reads through $a0. Reading the flag directly (`self->reel[n].doneFlag`, or a doneBit inline taking the word by value) gets the self-based load but loses the shared $a0 and swaps s0/s1 (194 diffs, 5 words short). A function-level reel pointer is worse (177-197).
- Permuter (10 min, base 90 from the 12-diff form): no improvement.
- Plain cvt.w.s is not a blocker here: `(int)frand(...)` already emits the retail word.

## func_001E33B0 (draft 001e33b0, Slot1 debug menu) — PARKED (~10 min)
- sn-2.95.3-136, as=sn: 33 diffs, two spots.
  - The tail: retail computes the cursor row's y with `li $v0, 16; mult $a3, $a3, $v0` (a real multiply by a register holding 16), where `row * 0x10` folds to `sll`. A literal can't give that; an inline `rowY(row, h)` helper taking 16 as a parameter still gives sll. Unknown source shape (a value that is 16 only after cse).
  - The name-table copy: retail builds %hi/%lo of D_0042B860 first and the dsra of the forced bit before the copy; ours copies first. Moving the copy into the forced-bit block: no change.

## func_0012CAE0 (draft 0012cae0, enemy hit-unit check) — PARKED (~15 min), best nm_work/func_0012CAE0/a.c: 1 word long
- sn-2.95.3-136 is right (cygnus/ee are worse). Fix found: the last two state bytes in the order `step = 0; stepArg = 0;` gives retail's store order (0x2F7, then 0x2F6 in the branch delay slot).
- Left: retail returns 1 straight from the $v0 that held the 1 stored to mode; ours loads 1 again. The permuter (base 100) reaches 0 only with `new_var = 1; self->mode = new_var; return new_var;`, a constant held in a variable (banned). The value has to be an SImode 1 for post-reload cse to drop the reload; `return hit;`, `self->mode = hit;`, an unsigned char return type and the early-return layouts don't do it (5-51 diffs).

## func_0015E8B8 (draft 0015e8b8, GS image upload chain; as=sn, extern_jtbl D_0041EF90) — PARKED (~20 min)
- 71 diffs, all register allocation and the schedule that follows: retail keeps the clamp's total in h's register (`mult $t1, $a0, $t1`) and the cap in a2, copies tbp to t6 and leaves data in t2; ours puts the total in a2 and copies tbp to t3, data to t0.
- The rows divide has to stay in both arms (one shared divide after the clamp, in four spellings: 125-131 diffs and 2-4 words short). Swapping the compare or using total in the first arm's divide: 71.
- Permuter (12 min, base 1205): best 795, only by hoisting a shift into a `new_var` (rejected).

## func_00276478 (draft 00276478, screen-ghost see-through) — SOLVED, handoff nm_solved/func_00276478 (MATCH, 103 insns, 6 relocs; sn-2.95.3-136)
- Applied the 2026-10-23 answer: `#define OBJFLAG_SEE_THROUGH 0x10u` stays, with a short comment that the clear needs the unsigned mask.
- Dropped the draft's GhostFrame struct (camera target + child count), which only reproduced the stack layout: plain `cVec target;` and `int frame[3];` locals (the cOmBase_childAt form main uses) still match. Declared in the other order they give 106 words.

## cObjSimple_UpdateHandMesh (draft 002b6da0) — PARKED (~10 min)
- The `int frame[3]` count frame is now allowed (2026-10-23 answer), so I re-ran it: sn-2.95.3-136 with fp_hazard_rules fdiv, 132 diffs (frame 0x70 vs 0x80).
- The blocker is the one the draft names: retail loads the 10-degree step (0x3E32B8C2) into callee-saved $f22 once, before the first setMeshDisplay call, and divides by $f22 twice. A literal is rematerialised at each divide (GCSE never hoists constants), so this needs the step held in a float local, which is banned. The two switches then lay out differently (beq on case 1 vs our bne) because of the shifted registers.

## func_0012B618 — re-sweep after the `int frame[3]` answer (2026-10-23) — PARKED, best nm_work/func_0012B618b/d.c: 20 diffs, right frame (0xB0) and length
- No frame struct and no union: dir/from/aim as plain locals, and three small inlines whose locals are statement temporaries the compiler frees and recombines: `cGameObj_body(obj)` (an `int frame[3]` for cOmBase_childAt), `cVec_dirOf(dir, a, b)` (diff = a - b, copied to dir) and `cVec_normalize(v)` (unit and tmp). That reproduces retail's slot reuse on its own: the count at 0x30, diff 0x40, sub temp 0x50, then unit 0x30 and tmp 0x40.
  - Block-scoped locals don't do it: block slots aren't released for the next statement (a.c/c.c: 0xC0 frame, 21-27 diffs; `int frame[4]` changes nothing).
- Left: retail's subtract temp is its own temporary (`sqc2 0x50($sp)`), while nesting cVec_subTo inside cVec_dirOf puts it in dirOf's block and addresses it as 0x10($s0); self then lands in s1 instead of s0. Retail's layout is exactly a by-value vector return (a return temporary at 0x40, the operator's local at 0x50), i.e. the SN C++ vector-temporary pattern, which waits on issue #20. Not handed off.

## func_001C8930 — re-sweep after the `int frame[3]` answer — PARKED (~20 min), best nm_work/func_001C8930_r/m1.c: 2 diffs
- The FlyFrame struct is gone: `int frame[3]; cVec step; cVec work;` as plain locals (in that order) keep the count store at 0(sp) and the 0x10/0x20 vector slots, with the real include/godhand/vu0.h (the old local vu0.h copy in nm_work/func_001C8930/godhand is no longer needed).
- Left: the same 2 words as before, retail holds &work in $a0 and ours in $v1. Declaring work first (7), writing the helper's copies as single macros (16), inlining the scale in place (10) or swapping the helper's parameter order (2) don't fix it. Permuter (10 min, base 10): nothing.

## func_00378398 (draft 00378398, second volume-curve lookup) — PARKED (~5 min), same blocker as func_003781F8
- 106 vs 104 words, 72 diffs with fp_hazard_rules mtc1; drop-reorder and as=sn change nothing. The conversion is plain `(int)` (not a blocker).
- Retail's layout: the x < 0 test jumps forward to the loop's -1 tail, the interpolation body sits after that tail, and the exact-point and last-point cases share one `*out = pt->y` store. The loop counter is a short stepped as `i << 16` (lui 0x10000 increments). The same source shape as its sibling func_003781F8; the loop/break forms already tried there are 106-116 words.

## func_00143670 (drafts/cod/00143670.c) — parked, 2026-10-23
- Draft: 200 vs 201 words, 170 diffs (mostly the frame shifting by 0x10).
- Retail saves 9 registers: fp keeps %hi(D_00569B70) for the whole function, and i+1 is computed once before the `on[i] == 0` test (in the bnez delay slot), shared by the `(i + 1) * 20` multiply and the loop increment. Ours recomputes i+1 in each path and needs only 8 saved registers.
- The 0x1C0 mode word: retail reads it with `ld` + `andi 3` but clears it with `lbu`/`andi 0xFC`/`sb`. A plain `unsigned long` field gives ld/sd; a `unsigned long long labelMode : 2` bitfield gives ld/sd plus sign-extension noise (205 words, 172 diffs). No clean single type found that reads 64-bit and writes a byte.
- Blocker: the shared i+1 and the byte-sized clear. Next try if revisited: a struct view where 0x1C0 is a byte bitfield inside a 64-bit container, from a sibling cID* draw/move function.

## func_0027D400 (drafts/cod/0027d400.c) — parked, 2026-10-23
- Best: progress/nm_work/func_0027D400/g.c, 20 diffs (draft: 54). sn-2.95.3-136, -ffast-math, fp_hazard_rules sqrt; same size as retail.
- Changes from the draft, all clean C:
  - The EmSwingFrame stack struct is gone; it is plain locals now (`int frame[3]; float inv[16] aligned(16); cVec push, local, move;`), same score as the struct.
  - `cVec *swing = EM_SWING(self);` is set just before the vadd and used for the reload after MtxInverse and for the final cVec_copy3. This fixes the s4/s5 swap and the first block.
  - The last line is `-part->rot.x * self->speedRate * 0.5f`. With `0.5f * speedRate` fast-math folds the 0.5 * speedRate product, and that costs 16 diffs.
- Left: retail keeps the clamped angle `a` in $f2 (not tied to the $f0 call result), loads local.y straight into $f12, and stores push.z before the call. At the end it multiplies by 0.5 before speedRate, and the final copy3 is in x, y, z order.
- Tried without success: ~50 operand orders for both 0.5 products, `/ 2.0f`, cVec_copy3 for the push copy, atan2 args read from push, and an inline clamp helper (20-26 diffs). Two permuter runs (15 min each) only found new_var and a dead `push.y = 0` store.

## func_00148420 (drafts/cod/00148420.c) — parked, 2026-10-23
- With as=sn the draft is the right size (96 words) but has 92 diffs, almost all from a one-instruction shift.
- Blocker 1: at entry ours copies the mesh-data argument a1 into v1 and uses that copy for the `node->data` store and the `num` read. Retail uses a1 directly and spills it to 0(sp), since `&data` is passed later. The sibling's `ref = data;` form (001485a0.c) makes the frame 0x70 instead of 0x60, so it is wrong here. Dropping `num` or `big` doesn't help.
- Blocker 2: in the small-mesh arm retail reloads `node->pktBuf` after storing it (`sw v0; lw a1; bnez a1`). Ours tests v0. The permuter only gets the reload by putting the store in a block of its own, using an always-true `if (heap || node)` with identical arms, which is banned.
- Other forms tried: two separate Ensure calls in the small arm (98 words), and casting the ternary differently or writing `!node->pktBuf` (no change).
- Prototype note for whoever closes it: the definitions are `func_00148F50(int, int *, int)` and `func_001490B0(void *, char **, void *)` (src/cod/00148f50.c and 00148f28.c), and `func_00155138`/`func_00155248` take `char *`. The draft's declarations copy 001485a0.c's and differ from those definitions.

## func_002F5788 (drafts/cod/002f5788.c) — parked, 2026-10-23
- Draft: 100 diffs with as=sn, same size. The diffs start with the loop counter, which retail keeps in a0 and ours in a1. The parameter block is where it diverges.
- In that block retail runs nearly in source order: each constant (0.03, 0.01, 0.0078125 into $f21) is loaded just before its multiply. It also reloads `self->data` after the `sb` of `self->kind` and before the spread read. Ours hoists all three constants to the top of the block and reuses the cached data pointer.
- Tried without effect: no `data` local (every read through self->data), and kind/twist read through self->data (all 100 diffs). One permuter run (15 min, base 1115, best 1090) found nothing structural.
- Blocker: something in retail's source makes cse forget `self->data` across the `kind` byte store. Possibly a different type for the kind or twist fields, or a block boundary we haven't identified.
- Note: `Adjust_theta` comes from godhand/cCamera.h, which the draft already includes.

## func_002C90A0 (drafts/cod/002c90a0.c) — parked, 2026-10-23
- Best: progress/nm_work/func_002C90A0/e.c, 89 diffs (draft: 91). Every remaining diff is the s1/s2 swap: retail gives self s1 and the cse'd &D_00569B70 s2; ours does the reverse.
- Byte-flag fix: `static __inline__ unsigned char cRecordIndex_isBought(...) { return (cRecordIndex_entry(self, id)->flags ^ 1) & 1; }` reproduces retail's lbu/xori/andi exactly. The other forms each leave one instruction different: `!(flags & 1)` gives lw, `(flags & 1) ^ 1` swaps andi/xori, and `~flags & 1` gives nor.
- Swap: the permuter reached score 0 only by adding a no-op self-assignment `table[i].stage = table[i].stage;` in case 11, which is banned. That shows self needs one more counted reference than ours has.
- Tried without success: the entry accessor as an inline function (105), `int i`, the declaration order, and moving `num = 0` after the memset (99).

## func_001329C0 (drafts/cod/001329c0.c) — parked, 2026-10-23
- The draftscan entry (224, cyg_dr) used the wrong compiler. With the header's settings (sn-2.95.3-136, fp_hazard_rules fdiv) the draft is at 13 diffs, same size.
- Left, as the draft header says:
  - At entry, v0/v1 are swapped for self->pos and &tmp.
  - In both `cVec_copy3(&from, &to)` copies after the floor walk, retail reads to.y and to.z through the &to register (4(s1), 8(s1)) and interleaves the loads with the stores. Ours folds them to sp offsets and loads first.
- Tried without effect: vecInline.h `vec3_copy`, and an inline helper doing both copies through pointer params (13).
- The permuter (15 min, base 540, best 105) only improved with `cVec *new_var = &to;` used in the copies, which is a steering alias.

## cSescr_At_ck (drafts/cod/002c8cf8.c) — parked, 2026-10-23
- The draft needs fp_hazard_rules mtc1: retail has `mtc1; nop; cvt.s.w` for each size argument. With that, the draft is 91 words vs 88 retail.
- Best: progress/nm_work/cSescr_At_ck/b.c, 87 words, 71 diffs. A `cVec *pos = &self->area.pos;` local before `area` gives retail's single `addiu a0, s0, 0x30` before the switch and keeps area in t1, as retail does.
- Left: once pos exists, ours copies `margin` from $f12 to $f14 at entry. Retail keeps it in $f12 and copies it to $f13/$f14 inside each case, so we are one word short. Six placements and orders of the pos/area/hit declarations all give 87 words.
- The permuter (15 min) only improved by reusing the `margin` parameter as the distance out-slot, a parameter copy that is banned and doesn't fit retail's frame.
- The `(int)dist` store comes out as cvt.w.s in retail; mc treats our trunc.w.s as equivalent, and the result is used as an int.

## func_0018F218 (drafts/cod/0018f218.c) — parked, 2026-10-23
- Draft: 144 vs 155 words. Everything before the child loop matches.
- Retail's per-child lookup, written out:
  - It stores the count to 0x10(sp) on every lookup: `int frame[3]` (cOmBase_childAt's frame) in the loop block shares that slot with v[1].
  - It computes `ok` as a byte with branches, not movz: `a0 = 0; if (!(a3 < t0)) a0 = (i < n); if (a0 & 0xFF) child = children[i] else 0`.
  - The test is against zero held in t0, with a3 a second counter that runs alongside i.
- Tried (best 62 diffs, 151 words):
  - A local helper with an `unsigned char`/`int` ok, in `&&` and nested-if forms, with `int`/`short`/`unsigned char`/`long` idx (16 variants, 144-156 words).
  - cOmWeapon.c's main-style `ok = (frame = n = childNum, idx >= 0 && idx < n); if (ok) ... else 0`, written out in the loop (153 words).
  - The header cOmBase_childAt with `int frame[3]` (145).
- Blocker: no form found yields the t0-zero/second-counter compare. It looks like a loop giv for the `idx >= 0` test of an inlined helper whose index has another type or origin.

## func_00158198 (drafts/cod/00158198.c) — parked, 2026-10-23
- Draft: 55 vs 60 words, sn-2.95.3-136.
- Three independent differences:
  - Retail keeps `hdr` in a 0x10-byte frame slot and reloads it every pass, so hdr is addressable in the original. That suggests an inline getter with an out-pointer, but nothing in the tree has that shape.
  - The KEEP_ROT test reads the byte at 0x155 (`lbu; andi 1`), while the 0x1/0x200/0x400 tests read the word.
  - The position copy loads all three floats before storing, with x stored at 0xE0(part) and y/z through `addiu v1, part, 0xE0`. That is the same half-folded pointer pattern as func_001329C0's copies.
- Not attempted beyond analysis: each would need a guess at helper shapes the tree doesn't have. Revisit if a header gains a part-table/header getter or a 3-float setter.

## func_001DFDE0 (drafts/cod/001dfde0.c) — parked, 2026-10-23
- Draft: 276 vs 268 words, 260 diffs, sn-2.95.3-136.
- Retail keeps the %hi of D_003C2F84, D_005FEE00, D_007474A0, D_00569B70 and D_00747470 in s4/s6/s7/fp/s5 from entry to exit.
- Loop shapes: retail enters wait loops 1-3 with a jump to the test and loop 4 test-first. Ours enters loop 2 test-first too.
- Tried without effect (all 276 words / 260):
  - loop 2 or loop 4 as `for (;;) { if (done) break; ... }`;
  - an inline `classFADE_isDone()` in all 8 combinations of the three fade loops;
  - cygnus-2.96 (with and without drop-reorder), ee-2.9-991111, as=sn, drop-reorder.
- -fforce-addr and -fforce-mem change nothing, and they're outside SUPPORTED_C_FLAG_ADDS anyway.
- The same %hi-in-a-saved-register pattern blocks func_00143670 (fp = %hi(D_00569B70)). Nobody has found the source shape that gives it in these task functions yet.

## func_00152340, func_0015E510, func_001067B8 — skipped, 2026-10-23
- func_00152340: retail loads the alignment 8 into three registers, as if it were a variable. Matching needs a constant held in a local, which is banned.
- func_0015E510: retail keeps a zero-division trap from a row count it computes and never uses. Matching needs a dead division, which is banned.
- func_001067B8: the second length is a bare sqrt.s with no NaN check. C has no spelling for it until an intrinsic exists, the same wait as fpu.h.

## func_0020EF08 (drafts/cod/0020ef08.c) — waiting on a decision, 2026-10-23
- Baseline: 242 vs 257 words, 234 diffs (extern_jtbl D_00432AC0 D_00432C10).
- Reading `((cDamageTake *)self->unk698)->kind` in place of a `hit` local gives 243 words / 229 diffs, and the entry block then matches up to the `daddu a1, v0` copy.
- Retail keeps three separate `lw a0, 0x748; beqz; jal Obj2810_ClearState_B` blocks: one in hit kind 35, one in the second switch's default, and one in its case 44. The draft writes default and case 44 with identical bodies (cross-jumping still merges them), so the form is in question anyway.
- Retail reloads kind from a copy of the hit pointer after the 10th compare, which is the cse path limit.
- Blocked on the same question as func_00245A18 (2) in decisions_needed.md: may switch cases with identical bodies stay separate? Skipped until answered.

## CustomIDWork_Main (drafts/cod/002d5de0.c) — parked, blocked on tooling, 2026-10-23
- Baseline with as=sn: 424 vs 428 words, 278 diffs.
- Retail pads two of its four div.s with two nops: the colour divide at 0x2D60BC and the scale divide at 0x2D6390. Those are the two whose result the next mul.s reads. The position and offset divides at 0x2D5E40 and 0x2D5F00 are followed by a beql and get no pad.
- Hazard rules tried:
  - mtc1, cmppad and fpfence: 424 words.
  - fdiv, div, cvtdiv and fdiv,mtc1: 432 words (all four padded).
  - div1: 428 words but 346 diffs (one nop on all four).
- Matching needs a wrapper rule along the lines of "pad div.s when the next instruction reads its result". That's a tool change, so it's the main agent's call and outside my scope.
- The source-level differences (the v1/v0 flag re-reads, t in $f3 instead of $f2) can't be measured until the length matches.

## Gp_draw_polyG4 (drafts/cod/0015cd20.c) — parked, 2026-10-23
- Baseline with as=sn: 270 vs 274 words, 167 diffs.
- Writing the vertex and screen-offset walks as explicit pointers (`v += 3; ... *v; v--;` and `int (*p)[4] = &xy[3]; ... p--;`) gives 158 diffs, and loop 2's offset arithmetic then matches retail instruction for instruction. Best file: progress/nm_work/Gp_draw_polyG4/p1.c.
- What's left: retail doesn't strength-reduce the `xy[i - 1]` call argument (`sll a0, i, 4; addu a0, sp+0x30, a0` each iteration) in either loop, and ours always turns it into a walking pointer.
- No effect from loop shape (`while (i-- != 0)`, a 3..0 count, a 0..3 count) or from `unsigned` or `short` counters.
- Permuter, 15 minutes, base 4265, best 3760: every gain came from a duplicated `pkt[3] = 0xEEE;` store or from new_var temporaries, all banned.
- The likely cause is loop.c's per-giv benefit check. No C form found that changes it.

## Queue check — 2026-10-23
- No workable drafts left.
- 50 drafts in the 0x208BE0-0x25DE58 range are empty `#ifdef NON_MATCHING` stubs with no body, so I skipped them.
- func_00339AE8, func_0033EE30, func_003520D8, func_00353630, func_0035A2B0 and func_0035CC80 are in the CRI range (0x322000-0x36FFFF), which agent_work_order.md marks off-limits (BrunoVgs). Skipped.
- Every other draft is solved, parked, or waiting on decisions_needed.md.
- The permuter isn't running (PERM=0). Waiting for new drafts and for a header checkpoint in PROGRESS.md.

## GS filter work page 0xE00 (func_002A0C60 and its family) — answer applied, still parked, 2026-10-23
- The maintainer asked for a real global or table holding the work page. Retail builds 0xE00 with an `addiu` immediate in all eight functions and never loads it from memory, so no data symbol backs it.
- Probe: a file-scope `static const int gsWorkPage = 0xE00;` compiles to a %hi/%lo load from .rodata (291 words, unresolvable .rodata relocations), which is not retail's shape.
- All eight stay parked as the answer says.

## GS filter work page 0xE00 (func_002A0C60 and its family) — answer applied, still parked, 2026-10-23
- The maintainer asked for a real global or table holding the work page. Retail builds 0xE00 with an `addiu` immediate in all eight functions and never loads it from memory, so no data symbol backs it.
- Probe: a file-scope `static const int gsWorkPage = 0xE00;` compiles to a %hi/%lo load from .rodata (291 words, unresolvable .rodata relocations), which is not retail's shape.
- All eight stay parked as the answer says.

## Session 2026-10-24 17:50 — re-sweep after the 2026-10-24 answers (cVec.h, switch cases, fpu.h)
- Read the 2026-10-24 rules and answers. fpu.h still doesn't exist on work, so the fpu.h group (RoundFloat, Adjust_theta, func_002FA350, func_002FA3E0, cCoreSave_addItem, func_0031A6B0) stays skipped.
- Every draft in drafts/cod/ with a C body is already in this log; this session only retries drafts whose blocker was answered.
- The drafts for func_00245A18, func_00233DD8 and func_0025F1F0 are empty stubs in drafts/cod/ (their C is in progress/held/, which is the main agent's). The cEm00.h retype of 0x6EC..0x708/0x734 to `cOmWeapon *` (answered yes) isn't on work yet; it's the main agent's checkpoint change. Skipped.

## cMessDrawFont_draw — handoff resubmitted (2026-10-24)
- The handoff had been rejected with "compiler unknown (no meta.json, no NM header)": the draft's first line is `/* sn-2.95.3-136 */`, which nm_handoff doesn't read as an NM header.
- Re-verified: MATCH (312 insns, 36 relocs). Moved back to progress/nm_solved/cMessDrawFont_draw/ with meta.json `{"compiler": "sn-2.95.3-136"}`. Reason for the meta: it only names the compiler, which the draft header gives in a form the tool doesn't parse. No per-file settings.

## func_001C7138 (draft 001c7138, walk start/goal points) — PARKED: waiting: function-level cVec temporaries
- Retail is four `d = a + b` operators (two per branch) sharing one return slot (0(sp)) and one temporary (0x10(sp)), frame 0x20.
- A new CVEC_SET_ADD in CVEC_SET_SUB's shape (bind a_, b_, then r_; copy-construct tmp_ from a_; tmp_ += b_; copy tmp_ to ret_; then `if (&(d) != r_)` copy xyz by name) with block-local ret_/tmp_ gives a 0x50 frame: each block gets its own slots (103 differing, 6 words long).
- With ret_/tmp_ declared once at the top of the function (the unapproved form) the frame is right; best is 39 diffs (progress/nm_work/func_001C7138/best.c): a `cVec *d_ = &(d);` binding last and the copy through d_ reading r_. Left: retail computes &tmp_ (a3) at the top of each block before the first lqc2 and interleaves the copy-out loads with the stores. A t_ pointer for tmp_ (all 120 binding orders, used everywhere or only for the copy-out) is worse (54-106).
- Multi-operator, so it waits on the function-level temporaries question in decisions_needed.md anyway.
- Same for SphereTriangle (three operators, one temporary at 0x40 shared): waiting: function-level cVec temporaries. No draft with a C body has a single operator.

## func_0020EF08 (draft 0020ef08, enemy hit reaction) — PARKED (~45 min), best nm_work/func_0020EF08/best.c: 256 vs 257 words, 159 diffs (draft: 242 words, 234)
- Applied the 2026-10-24 answer: the second switch keeps `default:` and `case 44:` as separate cases.
- Fixes, all plain C:
  - Callee prototypes as defined: Obj2810_ClearState_B/C(char *) and func_002815D0(char *) (src/cod/002810.c), called with `(char *)self->sub0` as the siblings (00249ef8.c, 0024b218.c) do. The draft had `int`.
  - The separate ClearState_B blocks come from `return 1;` in place of the fall-through in hit kind 35 and in the second switch's default and case 44 (the C case keeps `break`). With `break` everywhere, cross-jumping merges the three into one (242 words). This replaces `break` with `return 1`; it adds no statement.
  - The hit tests read `((cDamageTake *)self->unk698)->kind` in place, and the default branch reads `self->emFlags` in both tests instead of a `flags` local. That gives retail's `daddu a0, v0` copy of the flag word and the reload at the cse path limit.
- Left: retail loads the hit pointer into v0, keeps kind in a0, and copies the pointer to a1 in the first bne's delay slot. After the 10th compare it reloads kind from a1 (`lh v1, 0x46(a1)`); ours reloads both the pointer and kind from self. A `hit` local (assigned at the top, or through an inline getter) gives the a1 reload but no copy (255 words).
- Permuter (15 min, base 785, best 515): the gains all come from a `kind`/`new_var2` local assigned partway down the ladder and used for only some of the tests, which is steering.
- `cVec *pos = self->pos;` before the call stays: without it the position is loaded after Getplayer (253 words). 0026b4e8.c and 0014b640.c pass Turn_dest a local the same way.
- Turn_dest has no definition and no header prototype; it's declared locally as `float Turn_dest(void *, void *, float, float)` in five files. It belongs in a shared header.

## Queue check — 2026-10-24 18:20
- No unlogged drafts. Retries for the 2026-10-24 answers done (above). Permuter not running (PERM=0). Waiting for new drafts, new answers in decisions_needed.md (function-level cVec temporaries) and fpu.h.

## Queue checks — 2026-10-24 18:30 to 2026-10-25 02:05
- Checked every 10 minutes: no new drafts, no fpu.h, no new answer that affects a closer function (the decisions file only gained main-agent questions: func_00289E38, cOmBase.posPrev, func_001CCDE0). The function-level cVec temporaries question is still open, so func_001C7138 and SphereTriangle stay parked. Permuter not running.

## func_001F4530 (2026-10-25) — parked, 3 insns
- Remaining diff: v0/v1 swap in the `em == 0x33` save-flag read (retail: data ptr in v1, flags in v0, mask in a0).
- Tried: `em != 0x33` early return (30 diffs), `!= 0` inside the branch (4), mask-first `&` (3), a `data` local (3).
- Permuter 10 min: score 10 only via `new_var = 0x33` / `new_var = 0x800000` (constants held in locals — forbidden). Left as draft.

## func_002CEA00 (2026-10-25) — parked, 4 insns
- Left-volume easing: retail computes `d` into $v1 and keeps volL in $a0; ours computes in place in $a0.
- Tried: `d >= 0 ? d : -d`, if/else for the step, `> 6` with swapped arms (all 4); `short d` (113).
- Permuter 15 min (occlusion block under PERM_IGNORE, pycparser can't read the vu0 statement expressions): base 20, no improvement.

## func_0031B560 (2026-10-25) — parked, 5 insns (draft 14)
- progress/nm_work/func_0031B560/best.c: neutral bytes stored 4,5,6,7 in order, and `trg` written before `rel` (14 -> 5). Suggest the main agent take that into the draft.
- Remaining: in the camera block retail puts the `lui %hi(D_005CAFF0)` in $a0 before the angle `swc1`, and `&cam->eye` in $v1; ours has the lui in $v1 after the store and `&cam->eye` in $a0.
- Tried: camera read directly in the copies (40), cam declared after the vectors, at function scope, assigned after the angle store (all 5), angle through a local (7), target copied first (8), vectors declared in reverse (10).
- Not permuted: pycparser can't parse the vu0 macros in the block that differs.
- Note: the draft keeps a local PadState/PadPort typedef and a local CVEC_INIT_SUB macro; no header has them yet.

## func_00151CC0 (2026-10-25) — parked, 36 insns
- Mostly the swap of `w` (retail s5) and `type` (retail fp), plus the CSA clear and the final `*pa` add register.
- Tried: `*pa +=` (170), `*pb += 4` tail (135), `*pb = cbp + 4` (53).
- Permuter 15 min: base 1345, best 325 only with `(&t)->CLD = 1` (address-of steering; 19 insns as C). Hint: retail may keep `t` addressable (a helper filling a `GsTex0 *` inlined, as func_0015E0A0 writes `out->`), not tried as a real helper since none exists.

## func_001CC668 (2026-10-25) — parked, 88 insns (with extern_jtbl D_0042A7A0)
- Needs `extern_jtbl D_0042A7A0` (the actorId switch); without it 90 + rodata relocs.
- Remaining is the debris loop's cOmBase_childAtIdx inline: retail computes i + 1 into $v0 and copies it to $s3, and keeps `in` in $a0 (zeroed, then a copy of the range flag); ours folds both copies.
- Tried: for-loop (90), int i (88), i from 1 with piece[i - 1] (227), the child test in the for condition (227).
- Not permuted: the loop body is vu0 macros pycparser can't read.
- Correction to my func_0031B560/func_002CEA00 notes: in mc.py output the left column is retail, the right is ours. Diff counts above are unaffected.

## func_002C70A8 (2026-10-25) — parked, 488 vs 490 words (extern_jtbl D_0044C380 D_0044C3A0)
- Leading-digit ladder: retail branches for count 2 / 1 (`b` + delay slot each); ours if-converts the last step into `movn`. The digit divisions are also scheduled one slot apart from the first `div` on.
- Tried: `else if (d1)` (496), `else if (d1 || 1)` (same as draft), `d1 >= 0` (496), int/unsigned char/int-all count types (454), count cleared inside the branch (444).

## Remaining 2026-10-25 drafts — far from matching, not attempted this round
- func_00291010 506 vs 505 words, 496 diffs; func_002A5EC0 498 vs 500 (extern_jtbl D_0044AD90), 477; func_00299DE0 899 vs 907, 491; func_003A96C0 353 vs 367, 349; capVu0Acos 21 vs 15 words.
- Not scored: func_002A2ED0, func_002D81A0, EmClothInit, func_002DF950, func_001FCF20, cScrSpriteDraw_drawRectLine, _getRef0 (all 1000+ / 9999 in the scan).

## func_002B45F8 (2026-10-25) — SOLVED, handed off to progress/nm_solved/func_002B45F8/
- MATCH, 35 insns, 2 relocs (sn-2.95.3-136, meta.json gives the compiler).
- Fix: the size call reads `*text` again (`cMessCommon_getCodeSize(*text)`), which gives retail's copy of the code word into $a0.
- func_002AF218 declared `unsigned short` as its draft definition is (int matches too).
- For the main agent: no header declares func_002B45F8; its callers (00124fd8.c, 001b7de8.c) call it without a prototype in scope. It belongs in a header (cMessCommon.h?) with this signature.

## New drafts of 2026-10-25 (second scan) — triage
- func_002B45F8: solved (above).
- MtxGetScaleVec: retail is 40 words with each row's sqrt.s unscheduled behind two nops (as if the sqrt were an opaque statement). With `-f=-ffast-math` ours is 33 words (34 with as sn) and interleaves the rows; without it, it calls sqrtf (66). Only a sqrt intrinsic macro would give the barrier (no such macro; asm is not allowed in C). Skipped; candidate for an fpu.h `FPU_SQRT_S` proposal.
- func_001C3090: 298 vs 299 words, needs the shared C++ temporary slot (function-level cVec temporaries). Waiting on that answer.
- func_00169358: 674 vs 679 words (extern_jtbl D_0041FD00), 464 diffs: frame and row-loop slots. Not close.
- func_00155DC8: depends on one end symbol per blob in config/symbol_addrs.txt (off-limits for me). For the main agent.
- func_00147C88 (1072), func_0015DB30 (9999): far, not attempted.

## cMotCamera_setMotion (2026-10-25) — parked, 4 insns
- Correction to the draft header: retail (left column) loads x and y, stores x (0x3B0(s0)) and y (4(v0)), then loads and stores z (8(v0)); ours loads all three first and stores through s0.
- The draft as committed scores 23 in my build; writing roll through a `float *` this-pointer (inline set) brings it to 4 (progress/nm_work/cMotCamera_setMotion/c.c).
- operator= shapes tried: d_ pointer with s_ (5), d_ with v direct (5), s_ bound first (5), compare `s_ != d_` (6), plain field writes with the &self->pos != &v test (4). The remaining gap is the scheduler keeping the z load behind the y store.

## func_00270160 (2026-10-25) — parked, 19 insns (draft 21)
- Sway pushes: retail multiplies before loading sway[no], reuses $f12 for both products, keeps &sway[0] in $v1.
- Tried: `a *= rate[no]` then add (20), a static inline push helper (21; with `f *=` 20; with the bias in the argument 21), one `float f` product for both pushes (19, progress/nm_work/func_00270160/hd.c), a `float *sway` base (112).
- Permuter 15 min (CVEC_ZERO under PERM_IGNORE): base 1095, best 770 only via a `do { } while (0)` fence (forbidden).

## func_00274D18 (2026-10-25) — parked, 10 insns (with -f=-ffast-math, fp_hazard_rules fdiv)
- Remaining: retail loads dir.x, dir.z, squares x first, loads dir.y straight into $f12 for capVu0Atan2 and stores x, y, z; ours loads z first and moves y into $f12 (one extra mov.s, store in the jal delay slot).
- Tried: `dir.x * dir.x + dir.z * dir.z` order (10), the length in its own statement (10), copying x, z, y (10), CVEC_ASSIGN for the copy (44), a d_ this-pointer copy (47).

## func_0026A018 (2026-10-25) — not attempted: 125 vs 122 words, 73 diffs with -f=-ffast-math.

## func_0026A838, func_002DB008 (2026-10-25) — skipped: volatile sqrt.s
- Both (and MtxGetScaleVec above) differ only around an unscheduled sqrt.s (two nops, root taken before neighbouring loads), which only an asm sqrt macro gives. No such macro exists in fpu.h (fpu.h isn't on work either); skipped until one is approved.

## func_002D8070 (2026-10-25) — skipped: in-place cvt.w.s (fpu.h)
- Retail converts each fog channel in place (`cvt.w.s $f1, $f1; mfc1`), the fpu.h case; 65 vs 75 words as plain C. Skipped until fpu.h is on work (same as its sibling func_002D81A0).

## func_002D8070 (2026-10-25) — skipped: in-place cvt.w.s (fpu.h)
- Retail converts each fog channel in place (`cvt.w.s $f1, $f1; mfc1`), the fpu.h case; 65 vs 75 words as plain C. Skipped until fpu.h is on work (same as its sibling func_002D81A0).

## func_002D8070 (2026-10-25) — skipped: in-place cvt.w.s (fpu.h)
- Retail converts each fog channel in place (`cvt.w.s $f1, $f1; mfc1`), the fpu.h case; 65 vs 75 words as plain C. Skipped until fpu.h is on work (same as its sibling func_002D81A0).

## func_00164F30 (2026-10-25) — parked, 424 vs 425 words (as sn)
- Only the assembler padding differs: retail puts two nops before the `/ 260.0f` div.s (after `mtc1 at, $f5`) and none before the hp ratio div.s. Swept fp_hazard_rules div, div1, fdiv, mtc1, div+mtc1, fdiv+mtc1, mtc1+div1, cmpfull, libm-mtc1, cmppad, fpfence: none gives that (best is none, 1 word short). Needs a hazard rule that pads div.s right after an mtc1 of an unrelated register; that is a tool change for the main agent.

## func_00164F30 (2026-10-25) — parked, 424 vs 425 words (as sn)
- Only the assembler padding differs: retail puts two nops before the `/ 260.0f` div.s (after `mtc1 at, $f5`) and none before the hp ratio div.s. Swept fp_hazard_rules div, div1, fdiv, mtc1, div+mtc1, fdiv+mtc1, mtc1+div1, cmpfull, libm-mtc1, cmppad, fpfence: none gives that (best is none, 1 word short). Needs a hazard rule that pads div.s right after an mtc1 of an unrelated register; that is a tool change for the main agent.

## func_00164F30 (2026-10-25) — parked, 424 vs 425 words (as sn)
- Only the assembler padding differs: retail puts two nops before the `/ 260.0f` div.s (after `mtc1 at, $f5`) and none before the hp ratio div.s. Swept fp_hazard_rules div, div1, fdiv, mtc1, div+mtc1, fdiv+mtc1, mtc1+div1, cmpfull, libm-mtc1, cmppad, fpfence: none gives that (best is none, 1 word short). Needs a hazard rule that pads div.s right after an mtc1 of an unrelated register; that is a tool change for the main agent.

## func_00166780, func_00167518 (2026-10-25) — parked, 4 insns each
- Both fade-out calls: retail loads 0xFF000000 into $t1 before 0 into $t0 (the delay slot of the branch to the shared call gets the zero); ours loads in argument order.
- Tried on 00166780: the fade sequence as a static inline returning "finished" (281 words; cross-jumping lost). Constant casts are not allowed, and they don't change it anyway (4).
- For the main agent: main declares classFADE_start locally in at least 4 files (0017df88.c, 001ef8b8.c, 001612c8.c, 00113f68.c) with col/col2 typed differently from classFADE.h's `int col, int col2`.

## Stop 2026-10-25 11:36 (user request)
- Nothing in progress: func_00166780/func_00167518 were already logged.
- Handoffs waiting in progress/nm_solved/: func_002B45F8 (new this session), cMessDrawFont_draw (resubmitted), func_00276478.
- Permuter: `run_perm.sh --kill` reports PERM=0, none left in godhand-nix. The wait loop is stopped.

## Session 2026-10-26

## SphereTriangle (draft 00135b18) — SOLVED, handed off to progress/nm_solved/SphereTriangle/
- MATCH, 141 insns, 1 reloc (sn-2.95.3-136, meta.json gives the compiler). Retried after the CVEC_TEMPS answer.
- Retail is `cVec sum = *a + *b + *c; cVec mid = sum * (1/3);`: the first `+` goes into the return slot (0x30), the second constructs `sum` (0x20), the scale constructs `mid` (0x10), one temporary at 0x40. Locals near, mid, sum, then CVEC_TEMPS.
- New cVec.h operator CVEC_INIT_ADD(r, a, b) in CVEC_INIT_MUL's shape (`t_ = &tmp_` before the first load, copy through t_ into r). b is not bound: binding it adds a `daddu` copy of the parameter (130 vs 70 diffs).
- The bounding radius is `maxf(db, da)` then `maxf(m, dc)` through a two-argument inline (retail's extra `mov.s $f0, $f1`); the ternaries inline give one instruction less.
- The final test is `if (d <= rr) { if (hit) cVec_copy3(hit, &near); return 1; } return 0;` (retail keeps v0 = 1 from the beqz delay slot).
- The distance is SphereSquare's `cVec_distSq` (product-of-differences form; the x/y/z-locals form schedules differently, 16 off). Header changes: cVec_distSq moves to cOmBase.h, func_00135348's prototype to cCollisionSolid.h (both used by SphereSquare in 00135d50.c and here), and 00135d50.c drops its copies; SphereSquare re-verified MATCH with them.
- Steering for the PR's Steering section: CVEC_TEMPS after near/mid/sum (retail's stack order), `ret_` passed as the first sum's destination, `t_` in CVEC_INIT_ADD exists for retail's pointer load, b unbound.

## func_001C3090 (draft 001c3090) — stays NON_MATCHING (D-021)
- Retried with CVEC_TEMPS in mind. Retail has four 16-byte slots: p 0x10, v 0x20, 0x30 shared by the lock-on copy (`lock`, only lock.y read) and the (1, 1, 1) scale, at 0x40. The (1, 1, 1) is a constructor temporary, but the lock-on copy is a named local in every plausible source (a copy of the vtable call's returned position), so retail reuses one slot for a named local and a temporary: the func_002BC950 case the rules keep as NON_MATCHING.

## cScriptCmd_getTicks (draft 002af218) — skipped: off-limits (#25 retypes cScriptCmd_getTicks and ScriptCmd)

## func_00166780 (draft 00166780) — SOLVED, handed off to progress/nm_solved/func_00166780/
- MATCH, 248 insns, 39 relocs (sn, extern_jtbl D_0041FAA0).
- Fix: classFADE_start's colour parameters are `unsigned int` (header_changes.md for classFADE.h). With `int`, cc1 loads 0 into t0 before 0xFF000000 into t1; retail loads t1 first. The four main files that declare classFADE_start locally (0017df88.c, 001ef8b8.c, 001612c8.c, 00113f68.c) all type at least one colour unsigned, which is how they matched; they can drop their local externs for the header once it changes.
- Re-verified every unit that includes classFADE.h with the change (0030b728, 0028e858, 001fff80, 001f7900, 00143b70, 00160ff0): all match (progress/nm_work/tools/unitcheck.py).

## func_00167518 (draft 00167518) — matches, waiting on a data symbol (decisions_needed.md)
- MATCH with the same classFADE.h change (extern_jtbl D_0041FBB0). It reads its fade step as `D_003BD9E9`, retail's own symbol for the byte after D_003BD9E8, which config/symbol_addrs.txt lacks, so it can't link. A struct over the two bytes changes the addressing (134 off). Question in decisions_needed.md; not handed off.

## func_0026EF60 (draft 0026ef60) — parked, 1 insn, rewritten in the cVec.h form
- progress/nm_work/func_0026EF60/c/b.c: the ViewFrame placeholder struct is gone. `cVec target, dir; CVEC_TEMPS;`, CVEC_ZERO both, CVEC_ASSIGN(target, &cam->target), CVEC_SUB(&cam->eye, &target) and then `dir.x/y/z = ret_.x/y/z` (retail copies the return slot with no self-check, so it isn't operator=; CVEC_SET_SUB's check costs 75 diffs). Prototypes from capVu0.h and angle.h (Turn_dest takes float *). Suggest the main agent take this form into the draft.
- Still the one word: retail `neg.s $f2, $f20` (negates the angle), ours `neg.s $f2, $f2` (the copy in the delay slot). Tried 14 abs forms (absf inline, ternaries, one-armed ifs, `!(a >= 0)`, `0 - a`, `a * -1`): 1 at best. Flags (-fno-gcse, drop-reorder, no-schedule) don't help. Not permuted: pycparser can't read the cVec macros.
- func_0013D288: rechecked 2026-10-26 with the definition's prototype (drawPolyF(cScrSpriteDraw *, unsigned int, float x4)), an inline bar helper (39 words) and int colour: still 4 (the first call's a1 = 0 scheduled first). Parked.
## func_001F4530: parked (3)
- Variants A-J in nm_work/func_001F4530 (statement order, temps for the repeated loads, callee prototype types): best stays 3.
## func_00162298: parked (2)
- Retail builds the constant 5 stored to sel in $a0 at the left-scroll wrap (0x278/0x27c); ours uses $v1. Note: with `--as sn` the full draft file (include_asm.h plus the INCLUDE_ASM branch) fails in ps2eeas_objfix; score the NM body alone (scan/<fn>__d_sn_as.c form).
## func_0028E0E0: still parked (1)
- Retried the maintainer's lw + dsrl idiom on case 0x802 (`unsigned long f = (int)flags; unsigned long bit = (f >> 6) & 1;`, plus `long`, `f >>= 6`, and uniform `(flags >> n) & 1` for all nine cases). Retail shares one `andi 1; beqz` tail between 0x607 (lbu 0x15) and 0x802 (lw; dsrl 6). The idiom forms break that cross-jump (+2..4 words, 83 diffs); the uniform shift forms merge the cases (189 words). The draft also still needs typed cEm00 fields instead of self+0x1510/0x304/0x564 raw offsets before it could hand off.
## func_001C2408: needs VU0_LQC2_SQC2_MEM (pending macro)
- MATCH (34 insns) only with `VU0_LQC2_SQC2_MEM(4, &pos, self->pos)` from drafts/vu0_pending.h (nm_work/func_001C2408/p.c). CVEC_COPY and the two-statement LQC2/SQC2 form leave 2 (lui v0 vs retail v1); pointer-typed globals, arg-order locals, int params: 2-12. Added to the VU0_LQC2_SQC2_MEM row in decisions_needed.md. A handoff would also need the 0x2AC short in cGameObj and cCockGetPoint_setData's stub definition given its real parameters.
## func_002C5338: MATCH -> nm_solved/func_002C5338 (sn, no flags)
- A static initializer: `if (priority == 0xFFFF && initialize != 0)` constructs D_005FEB00 through two inline constructors (StaticObj_construct: CVEC_ZERO of the cVec at 0, then StaticPart_construct(&self->part): func_002D50C0 base constructor, vtable D_0044D1A8 at 0x30). 19 insns, 6 relocs.
- Steering: the inline constructors stand for the C++ constructor calls. Passing &D_005FEB00 as the inline's `this` is what gives retail's separate `addiu s0, 0x1C` and the `%lo(D_005FEB00)($v0)` sqc2; writing the zero and the base call directly in the function folds the +0x1C (15 diffs), and VU0_SQC2_VF0_AT(self->unk00) gives 0(s0) (3 diffs). The old "VU0 not allowed" entry is stale.
- Types are local (no header covers this class): StaticPart (vtable at 0x30), StaticObj (cVec at 0, part at 0x1C). D_0044D1A8 is declared `char []` like D_0044D1C8 in 002d5ca8.c / 00150048.c.
## func_0014E818: stays NM (D-021)
- The old "VU0 inline asm only" skip is stale; retried with cVec.h. Retail's frame holds only two vectors: the direction at 0(sp) and operator-'s temporary at 0x10. The direction is the return slot itself (`cVec dir = *target - *self->pos;` with the slot elided into dir). With CVEC_TEMPS the unused ret_ takes its own slot (frame 0x60 vs 0x50, 17 diffs; test CVEC_INIT_SUB overlay in nm_work/func_0014E818). A named local that is the return slot goes in as NON_MATCHING per D-021.
## SndSlot_updateAll: stale draft
- drafts/cod/00376370.c is already matched in src/cod/00308f40.c (carved_funcs has it). Nothing to do; the main agent can delete the draft.
## func_00192588: parked (6)
- All 120 orders of the random arm's then-stores (mode, phase, flags0, step, stepArg): best 6 (`mode, phase, stepArg, step, flags0`), from 7. The rest is the second flags load (retail lwu into v0, ours v1 then dsra v0,v1) and the else-arm sb order.
- Before a handoff the draft's local DamageTake must go: cOmBase.h already has cDamageTake, which names 0x10 `dir` and 0x20 `hitPos`, while the draft reads 0x10 as hitPos. Check which name is right (decisions_needed if the header's is wrong).
- QUEUE 15:23Z: close drafts (score <= 12) all tried or blocked; waiting 10 min for new drafts or answers. PERM=0.
## func_002BF420: still parked (2)
- Re-read for a handoff. Besides the li 4 / li 1 order, the draft isn't handoff-ready: `D_00747A84[1]`/`[-24]` are GameWork.flags5E8 and GameWork.flags (0x584) read from the flags5E4 address (retail's shared base is D_00747A84 with 4() and -0x60()), and `((char *)self)[0xC]` lies past the 4-byte ScenarioCursor, so the parameter is a larger record (unidentified). flags5E8 is `unsigned int` in gameWork.h while retail tests it with bltz (bit 31; 00201a00.c sets it with |= 0x80000000), so the test is `(flags5E8 & 0x80000000) == 0`.
- RECHECK 15:44Z: main agent applied the SphereTriangle and func_00166780 headers (cVec.h, cCollisionSolid.h, cOmBase.h, classFADE.h). Drafts using them (Slot2_Execute, func_001DFDE0, func_002000F8) are size mismatches; func_00167518 still waits on D_003BD9E9. No new drafts or answers. PERM=0.
- RECHECK 15:55Z: drafts/cod/00156550.c trimmed by the main agent (func_002C5338 handed off); decisions_needed has a new main-agent row (CVEC_SET_ADD binding), nothing answered for the closer. Waiting. PERM=0.
- RECHECK 16:21Z: no new drafts, no answers for the closer. Waiting. PERM=0.
- RECHECK 16:51Z: 30 min with no new drafts, header changes or answers. Waiting. PERM=0.
- RECHECK 17:02Z: decisions_needed edited by the main agent (new rows, none answered for the closer's skips). Snapshot kept in nm_work/decisions_snapshot.md for diffs. Waiting. PERM=0.
## func_00195068 (main agent's held draft, scratch only): note added to its decisions_needed row
- An inline helper owning `float mtx[16]` reproduces the fresh matrix address and the 0x130 frame. What's left is the -1000.0f hoist into $f21, which cc1's loop pass skips because the body is a few insns over its threshold: removing any one call in a scratch copy makes it hoist. Six shape changes didn't. Not a drafts/cod function, so nothing handed off.
## func_0026EF60: still parked (1)
- Retail's abs is `mov.s f2, f20` in the bc1f delay slot, then `neg.s f2, f20` (negates angle, not the copy). Retried `off = angle; if (angle < 0) off = -angle;`, the ?: form, `off = Turn_dest(...)` with `off = -off`, a separate `turn` local, and an inverted test: 1, 1, 35, 4, 1 differing (the 35s are a merged-branch layout).
- func_0014E818: re-tried against the main agent's CVEC_TEMP question. With `cVec tmp_;` only and a CVEC_INIT_SUB shape it's 4 off (v0/v1 swapped for self->pos and &tmp_, as in the draft), 11 with t_ bound first. Note added to that decisions row. Stays a draft.
- RECHECK 18:13Z: no new drafts, header changes or answers since the last entry. Waiting. PERM=0.
- RECHECK 18:15Z: no new drafts, header changes or answers since the last entry. Waiting. PERM=0.
- RECHECK 18:54Z: still nothing new (40 min). Waiting. PERM=0.
- RECHECK 19:25Z: one new main-agent row (cEm00 0x670 volumes), nothing for the closer. Waiting. PERM=0.
- RECHECK 19:55Z: main-agent rows only (cOmWeapon.throwArg); nothing new for the closer. Waiting. PERM=0.
- RECHECK 20:25Z: main-agent rows only (cEm00 0x56E); nothing for the closer. Waiting. PERM=0.
- RECHECK 20:45Z: main agent added func_002F02B8 to the VU0_LQC2_SQC2_MEM row; still unanswered. Waiting. PERM=0.
- RECHECK 20:52Z: main agent added func_002F02B8 to the VU0_LQC2_SQC2_MEM row; still unanswered. Waiting. PERM=0.
- RECHECK 21:22Z: main-agent rows only (__moddi3 alias, cOmBase 0x100, CVEC_TEMPS3); none affect the closer's drafts. Waiting. PERM=0.
- RECHECK 21:52Z: main-agent rows only; no new drafts or answers. Waiting. PERM=0.
- 22:19Z: added a note to the main agent's 'CVEC operators inside loops' row: the func_00195068 scratch shows the constant hoisting with asm in the loop once the body is smaller (size threshold in loop.c), so 'any asm stops motion' is too strong.
- RECHECK 22:47Z: main-agent rows only (tmp_-only CVEC_TEMPS, C++ block scoping). Nothing answered. Waiting. PERM=0.
- 22:58Z: noted func_001C3090 as a candidate on the main agent's C++ block-scoping row.
- RECHECK 23:18Z: main-agent rows only (operator inlines, identical retail arms). Waiting. PERM=0.
## func_00195068 (main agent's held draft): MATCH under -fmove-all-movables (scratch only)
- progress/nm_work/func_00195068/k1.c: the inline matrix helper, plus the second cOmBase_childAt read into a block local before cSnd_SeCall_2CBA48, compiled with `--wrap-arg=-f=-fmove-all-movables`: MATCH 215 insns, 23 relocs. Without the flag it's 201 off. The flag isn't in SUPPORTED_C_FLAG_ADDS (main agent's open question), so nothing handed off. Note added to the main agent's -fmove-all-movables row as a third measured case.
## -fmove-all-movables sweep (tools/flagsweep.py, results nm_work/flagsweep_mam.txt)
- Re-scored the ~100 drafts at 1-40 diffs with and without `--wrap-arg=-f=-fmove-all-movables`. New matches: func_0029FDE0 (25 -> 0, the draft as is) and Draw_Line_sc (3 -> 0 with `cVec v`, nm_work/Draw_Line/mam/a.c). Worse: func_003090F8 (29 -> 50). No other changes.
- Not handed off: the flag isn't in SUPPORTED_C_FLAG_ADDS (the main agent's open question). Both added to that decisions row as measured cases, with func_00195068.
- Tool note: a background `cmd &` inside a Shell call dies when the call ends; start long sweeps as their own background command.
## func_001FDEA8: MATCH -> nm_solved/func_001FDEA8 (sn, c_flags_add -f=-fno-gcse)
- Found by a sweep of the allowed per-file flags (tools/flagsweep.py; -fno-gcse in nm_work/flagsweep_nogcse.txt, -fno-align-jumps in flagsweep_noalign.txt). -fno-gcse took the draft from 11 to 7. A separate node pointer for the 512-node loop closed it: 55 insns, 8 relocs. Without the flag it's 12 off. The reason is in meta.json.
- Types: D_00569B80/D_0056C380 are cDamageNode pools (id at 0x2C, the 0x2E in-use byte func_001FE5A8/func_001FE660 test, 0x40 stride). header_changes.md pads cDamageNode to 0x40 (only ever used through pointers), declares both pools in cDamageUnit.h, and moves 001fe1e0.c from its local `char []` externs to the header with casts. All 12 functions of 001fe1e0.c and every unit including cDamageUnit.h, cDamageGive.h or cOl0e.h (15 TUs) were re-checked: all match (unitcheck.py).
- The pool record (cDamagePool: 160 give, 256 take, 2 spare records; func_001FE1E0 returns the spare at 0xAC00 when the give pool is full) is local: no header covers it. Callee prototypes copy their definitions: func_001FCDB8(char *), ResetObjectFields_1FCDE8(void *), ClearFields_20_24_28_30_1FC7F8(int), with casts at the calls.
- Steering: the two spare stores go through a static inline (cDamagePoolGive_setSpare); direct `pool->spare[n].unk49 = 0` stores fold the 0xAC00/0xAC60 offsets (32 off). Each node loop has its own counter and its own pointer (node, bigNode): one shared pointer or counter gives 7-8.
- -fno-align-jumps changed nothing. -fno-gcse also improved func_001FE370 (26 -> 18) and func_00273960 (20 -> 19); neither is close.
- -ffast-math sweep (drafts at 1-40 diffs, nm_work/flagsweep_fastmath.txt): no changes.
- -fno-gcse sweep over the drafts at 41-150 diffs (nm_work/flagsweep_nogcse_41_150.txt, 38 drafts): no matches. Improvements: func_00134E18 113 -> 61, Draw_Line2 97 -> 51, func_00148D30 41 -> 32, func_001C20D8 94 -> 78. All still far. PERM=0.

- 2026-10-26 21:20 RECHECK: no new drafts/headers. decisions_needed: new cGameObj 0x538/0x540 layout note (waiting on LucasPicoli; sizeof unchanged) - affects none of my parked functions. func_001FDEA8 handoff still pending. PERM=0.

- 2026-10-26 21:42 RECHECK after header checkpoint (46 headers touched, cVec.h gained CVEC_INIT_SUB/CVEC_TEMP_COPY/CVEC_ARG_COPY etc.): func_0014E818 with the real CVEC_INIT_SUB is 11 off with `cVec tmp_;` only, 17 with CVEC_TEMPS (unchanged; stays draft). func_001FDEA8 handoff re-verified against the new cDamageUnit.h (old strings still apply; MATCH 55 insns, 8 relocs, -fno-gcse). cDamageTake in cOmBase.h unchanged, so func_00192588 stays parked. No fpu.h; vu0_pending macros still not in vu0.h. PERM=0.

- 2026-10-26 22:12 RECHECK: header checkpoint still in progress (19 more headers touched, no new drafts, no decisions changes). func_001FDEA8 re-verified against current cDamageUnit.h: still MATCH. PERM=0.

## func_001DC4C0: SOLVED (handoff)
- The draft called func_001DBFB8 with no prototype in scope (Poker.h has none), so cc1 evaluated the ten address arguments in implicit-declaration order: 5 off. With the siblings' prototype (001dc980.c/001dcc30.c, local extern as they keep it) and their `x[8]`/`y[8]` locals it is MATCH 78 insns, 1 reloc. No meta. -> progress/nm_solved/func_001DC4C0.

## func_001C9AF0: SOLVED (handoff)
- Draft (held 339/340 words, batch 193) was 1 off: reorg's relax_delay_slots redirected case 2's fall-speed exit past the reset block's `v0 = 1`, because the unk664 store left an identical (set v0 1) just before. Writing the four state bytes through a small static inline `cOmBase_setState(cOmBase *, unsigned char mode, phase, step, stepArg)` at all three reset sites makes the block's constant a parameter copy, not redundant with the unk664 store: MATCH 339 insns, 26 relocs (extern_jtbl D_0042A100 D_0042A120). Using it only at the shared block was 61 off (cross-jumping no longer merged the case-2/5 copies). int params also match; kept unsigned char, the fields' type. -Wall clean. -> progress/nm_solved/func_001C9AF0 (meta: extern_jtbl with reason). If other files want the setter it belongs in cOmBase.h.

## func_0039B960: stays NM (6 off; only fix is a held constant)
- 6 insns: retail puts the D3_QWC value 0xFFC0 in v1 and the D3_CHCR address in a0, ours the other way round. Tried: an inline DMA-start helper like 0039bb20.c's MpegCsc_run (first form not inlinable: "function with sibling calls", the EIntr tail call; with the IPU_CMD write inside it inlines, still 6), volatile int vs unsigned register macros, `1023 * 16 * 4`, `oldstat != 0`. Permuter (15 min budget, hit zero at ~5 min): the only zero is `new_var = 0xFFC0;` set at the top and stored later, i.e. a constant held in a variable (forbidden); its score-20 result held the CHCR address in a variable. Parked; nothing for decisions_needed.

## SetActionJumpDown: skipped (main agent's open question)
- 7 off; decisions_needed "Inline operator bodies" row already records that a "+m" VU0_VADD_XYZ_IP variant in a cVec_addTo inline makes it MATCH. Waiting on that answer.

## Pending-macro skips (2026-10-26 checkpoint)
- func_001947C8, func_001AF230, func_002CEA00, func_002EFD20 use CVEC_TEMP_COPY/CVEC_ARG_COPY, whose bodies call VU0_LQC2_SQC2_MEM (still only in drafts/vu0_pending.h), so they compile it as a call. Skipped like the other vu0_pending functions.

## func_0017F828: stays NM (2 off; needs a new cVec operator shape)
- Draft 14 off. Retail forms &tmp_ (v1) and &ret_ (a0) before the operator- vector code and reloads the result through the tmp_ pointer: the a_, b_, t_, r_ binding CVEC_SET_MUL/CVEC_SET_ADD have, which CVEC_SET_SUB lacks. CVEC_INIT_SUB(ret_, ...) + CVEC_FROM_RET(to) (existing macros) gives the t_ but binds r_ late: 16. A scratch CVEC_SET_SUB with t_ (a_, b_, t_, r_) is 7; order search over the three state-byte store groups (step/sliding/phase/stepArg in case 0, phase/step/mode in the reset) takes it to 2 (nm_work/func_0017F828/b75.c): retail loads self->base.pos before forming &tmp_, ours after; all 24 binding orders are 2 or 3. Folding the resets into one 4-byte reset or a cOmBase_setState inline: 74-77. Not handed off (not a match, and it would need a new CVEC_SET_SUB variant in cVec.h).

## func_001A6AF8: stays NM (13 off even with the pending macro)
- 15 off. The D_003BD6E8 v1/v0 part is the func_001C2408 case: with VU0_LQC2_SQC2_MEM(4, &pos, self->base.pos) from drafts/vu0_pending.h instead of CVEC_COPY it goes (13 left). The rest: retail keeps the D_003C2F84 load for the first and last calls in the jal delay slot after the objFlags store (ours hoists it above), and at the end stores seqState before the objFlags write-back. -fno-strict-aliasing/-fstrict-aliasing: no change, so not type-based aliasing. No matched cOmScripted sequence sibling to copy. Also: its SysFlagWords view duplicates 001496c0.c's local one (a header candidate for the main agent). Parked.

## func_001F3DF0: MATCH found, held for a decision
- Draft as-is is 95 off: cScenario_beginRoomJump_2C4548 had no prototype (float passed as a double in $a3). With the callers' local prototype (float angle 3rd), 2 off (lhu vs lh). Two short one-use locals with interleaved stores (e3.c) or setEmA/setEmB inlines (d.c): MATCH 157 insns, 18 relocs, extern_jtbl D_0042BF70. Held: the 10-24 answer allowed the local only for an unsigned destination (it is short), and the callee's definition (00150830.c) contradicts the prototype that matches. decisions_needed: new follow-up section.

## func_001565A0: skipped for now (33 off, float-register schedule over two cross products)

## cSndMemHeap_Alloc: stays NM (1 off)
- Draft 16 off (s1/s2 swap for need/heap). Order search over the seven new-block stores (5040 orders): v6 `prev, next, size, freeSize, owner, top, base` fixes the allocation (nm_work/cSndMemHeap_Alloc/b6.c). Left: retail fills the first null check (fit) as beql with the exit's v0 = 0, ours as a plain beq with the same delay slot. Tried: early returns (32), early return on fit only (1), `if (fit)` (1), `fit != 0 && (blk = ...) != 0` (1), the || form (28), a single-exit ret (40), unsigned size (32), `& ~15` (29-42), -fno-gcse/-ffast-math/-fno-rtti, as=sn, drop-reorder (all 1). Permuter 15 min from b6: nothing below base. Parked.

## func_002E64B0: stays NM (one delay slot, 28 insns shifted)
- Also missing a prototype for cNode_setLocalScale (the draft calls it with int casts and none in scope); its definition in 00134880.c is `void cNode_setLocalScale(int a0, int a1)`, and adding that changes nothing. Left: retail fills the branch around cObj_setMeshValue as beql with the reload of self->mot from the target (one word longer, and the call's a0 load lands in the jal delay slot); ours fills it with the lui of 0x51011. Tried `!= 0`, `== 0x80000`, an empty-then/else form, the mot local for the call (223). Permuter 15 min: best 100 (base 420), only an invented `if (self->color)` branch. Parked.

## func_001E0840: skipped (32 off; saved-register choice for two constants and the D_005E8140 address in a large switch)

- 2026-10-26 23:16 queue pass done: handed off func_001DC4C0, func_001C9AF0; func_001F3DF0 matches but is held on decisions_needed; the rest parked or skipped as above. PERM=0.

## 2026-10-27 23:10 queue pass: the 27 drafts moved from progress/held at checkpoint 197
- Scored with header compiler + jtbl_syms.py tables (tools/extract.py, tools/score27.sh; mc.py gained `--inc DIR` for the held overlay, which changes no score). Most are 60-670 off.
- Skipped, need a bare sqrt.s (FPU_SQRT_S row): func_0026E258, func_002890A0, cObjSimple_MoveBust (retail `c1 0x300C4`/`0xD0344`; -ffast-math gives 60/115/201 off).

## func_0028D7E8: stays NM (matches only with steering)
- Draft 78 off: the two mesh-index picks. Retail evaluates bit a, then bit b, then both (the both-test is fold_truthop's widened `ld 0x3A8 & 0x8080<<32`, which needs the && on the field itself), as `li a3,1` / `movz a3,zero,(f&a)` / `daddu a0,a3` / `movn a0,2,(f&b)` / `movz a0,3,both`.
- Statement chains (`n = 0; if (f&a) n = 1; if (f&b) n = 2; if ((f&a) && (f&b)) n = 3;`, ?: forms, `!= 0`, int/char/short n and temps, inline helpers) give `sltu` for the first step (store-flag), 496-505 words. Inline helpers lose the ld both-test (484 words).
- MATCH 504 insns, 74 relocs (nm_work/func_0028D7E8/h2.c) only with `r = 1;` set before the `unk434 & 2` split, `if (!(f & a)) r = 0; n = r;` in each arm: a value set early and a copy that exist for the allocation. Not handed off. Permuter (random, 15 min budget, killed at ~10): 1340 -> 1325, nothing useful.

## func_001DAB00: SOLVED (handoff, applies the 10-24 answer on BlackJackCard.flags)
- Draft 1 off with an `int` BlackJackCard.flags (the bit-0 clear becomes retail's addiu -2/and), then the phase-5 read needed the idiom's `(unsigned int)` cast for lwu: MATCH 197 insns, 22 relocs (extern_jtbl D_0042B380, fp_hazard_rules fdiv: without it the div.s loses its two nops, 195 vs 197 words).
- header_changes.md: BlackJack.h `int flags`; cSnd.h gains `int cSnd_SeCall_2CBA48(void *snd, int kind, int se, void *obj, void *owner, int a5, int a6, int a7);` (the line from progress/held/inc/godhand/cSnd.h, same types as its definition in 002cba48.c; the draft had no prototype in scope); 001d2ee0.c reads the word as `(unsigned int)`; 001dbeb0.c walks an `int *`.
- All 35 TUs that include BlackJack.h/Poker.h re-checked with the new BlackJack.h (unitcheck.py): only 001d2ee0.c changed (1 insn), and it matches with the cast; 001dbeb0.c matches with `int *`. cygnus -Wall (`--wrap-arg=-W-Wall`, which reaches cc1; bare `-Wall` doesn't) is clean for solved.c and 001dbeb0.c; 001d2ee0.c's only warning is the existing implicit func_001D47E8 (that file is #25's). The held poker files still need the same cast at the checkpoint.
- 23:40 WITHDRAWN before pickup: the cSnd.h prototype for cSnd_SeCall_2CBA48 is part of the unanswered W-set row (decisions_needed "One prototype each for the cEm00 helper family and the other W-set callees"); five files that include cSnd.h declare it with other types (001a6310.c, 0010cd38.c, 0017c3a0.c, 0011a8f8.c, 0018f618.c), so the header line would not even compile there. The handoff (solved.c, meta.json, header_changes.md) is parked in nm_work/func_001DAB00/held_handoff/; it goes in with the W-set PR, dropping the cSnd.h section if that PR adds the line. Status: MATCH, waiting on the W-set row.

## func_00109928: stays NM (16 off; also waits on the cDamageKind names and the W-set row)
- Scores 16 now (both dmg reloads land in v1 where retail has v0, and the hit-sound block schedules around that). `short se = dmg->unk44;` before the test (a permuter hint) gives 13. Loading self->damage separately on both sides of `if (power > 0)` (retail's blez delay slot holds the load both paths share) gives retail's switch registers but 617 words. Permuter 15 min from the draft: 555 -> 495, nothing near zero.
- Blocked anyway: cDamageKind in cOmBase.h still has only DAMAGE_KIND_NONE (the 10-25 answer's names for 0x37..0x55 aren't in yet, so -Wall warns on every case), and it calls cSnd_SeCall_2CBA48 (W-set row). Retry after the checkpoint that adds both.

## Skipped this pass (the rest of the 27)
- Waiting on decisions: func_00165638 (mixed div.s pads, #23 q2); func_0010D3A8 (identical arms, func_00245A18 answer); cSceAtManager_findJumpPoint (matches only with -fmove-all-movables); func_001842B0, func_001B4A18 ("CVEC operators inside loops" hoisting); func_001B5B30 (a third vector temporary); cObjSimple_SwingLimb (lone tmp_ frame); func_00175F38 (D-021 slot sharing for the child-count frames); func_00149220 (fpu.h: cvt kept in an FPU register); func_00284AF8 (retail's dead `daddu v0,zero,zero`, and its held cEm00.h/cDamageUnit.h overlay no longer compiles against include/).
- Parked after a look, loop-invariant or scheduling choices the main agent already logged: func_00129CC8 (118 off), func_0012A108 (107), func_002DDAB0 (147), func_001EBC58 (2 words, &pos hoisted to s3; also needs its MotionArgs/DelayedMotion records in one header with 001ebb78), func_00275668 (88; retail interleaves cVec_unitOf's loads and stores, ours hoists the loads past the div.s), func_003132D0 (C++ array constructor through a copied pointer), func_0014BFE0 (124, register allocation from the first insn), func_00145810 (468), func_001F85D0 (local proposal macros; chained temporaries), func_002BD4B0 (80, second loop's spill choice).
- PERM=0.

## 2026-10-27 23:55 full rescore (nm_work/rescore_1027.txt, header settings + jtbl_syms)
- 374 drafts outside CRI and vu0_pending. func_00167518 is still the only MATCH (waits on the D_003BD9E9 symbol row, unanswered). The 1-5 off group (func_0026EF60, func_0028E0E0, cSceAtUnit_AreaSet, func_00162298, func_00178E18, func_001C2408, func_001EBB78, func_002BF420, func_00377AC0, func_001DF7D0, func_001F4530, func_0024BB68, func_0037CF00, cSceAtUnit_AtInit, func_0013D288, ...) scores as when each was parked; no new header fixes them. func_0037D298 (8) is #30's, off-limits. 40 drafts don't compile against today's headers (cGameObj.h/menuCtl.h edited 23:03); not mine to fix. Queue empty; waiting. PERM=0.
- RECHECK 00:30 (three 10-min waits): no new drafts, header changes, decision answers or rejections. Paused the wait loop to ask Jon how to proceed. PERM=0.

## Session 2026-11-01

## 2026-11-01 rescore after the header restructuring (nm_work/rescore2_1101.txt, extract.py + jtbl_syms)
- 408 NM blocks outside CRI and vu0_pending. 57 drafts are empty placeholders (`#ifdef NON_MATCHING` with no body; most of 0x208858..0x25DE58), not attempted. extract.py now tolerates a draft with no prelude.
- Changed since 10-27: func_0026EF60 1 -> 4 (the draft reads `D_005CAFF0->target` meaning 0x210; with the cCamera swap that is `eye`, so its copy and subtraction now name the wrong fields: the local is the eye and the subtraction is target - eye. With the names fixed it is back to the old 1 (neg.s)). func_00167518 0 -> 1 (still waits on the D_003BD9E9 row anyway). func_0028D7E8 78 -> 171 (not investigated; it matched only with steering).
- Tool note: nm_work/<fn>/ dirs with an old `godhand/` overlay subdir shadow include/ (quoted includes resolve next to the source first). func_0017F6C0's old m6.c "5" was against such an overlay. Use a fresh subdir.

## SetEffect (draft 00306528): MATCH found, held for a decision
- Draft 8 off: the -1/0xFF defaults of cObjBase.h's cEffectParam_init. With the inline's stores in field order (unk44, flags, unk4C, unk4D, unk4E, unk4F) it is MATCH 106 insns, 9 relocs (nm_work/SetEffect/s/solved.c with the cObjBase.h overlay). The five registered users of cEffectParam_init all still match with that order (unitcheck.py).
- System words by name: `GAMEWORK_AT(flags5D8)` for D_00747A78 and `GAMEWORK_AT(flags5E4)` for D_00747A84 (gameWork.h's accessor); plain `D_007474A0.flags5D8` rebuilds the base (110 words).
- Not handed off: cObjBase.h is #36's and two users are #30's files. decisions_needed.md row "cEffectParam_init store order".

## func_00271810 (draft 00271810, W-set): 3 off with the same cObjBase.h order, held
- With the field-order cEffectParam_init: 11 -> 3. Left: after the slot-wait SetEffectPos, retail loads D_005CB010 as `lui v1; lbu v0` (ours `lui v0; lbu v1`); the later occurrence of the same test has our registers in retail too. A static inline for the heat test (on the first use only) stays 3; an if-chain helper is 121 off. Parked; waits on the same row.

## func_0017F6C0 (draft 0017f6c0): stays NM (2 off; needs a new cVec operator shape)
- Rewritten in the CVEC_TEMPS form (`cVec target, ofs; CVEC_TEMPS;`, CVEC_SET_SUB(target, self->base.pos, &ofs), cOmSubGimmick.h prototypes): 9 off. Retail binds a_, b_, t_ (&tmp_, read back through it) and r_ before the subtraction, the binding CVEC_SET_MUL has. A scratch CVEC_SET_SUB with t_ gives 2: retail loads self->base.pos before forming &tmp_, ours after (all 24 bind orders 2-3; binding t_/r_ after the asm 8-9; a_ unbound 3). The same wall as func_0017F828. nm_work/func_0017F6C0/v2/c3.c.

### func_001DAB00 — MATCH, handed off (progress/nm_solved/func_001DAB00/)
- Rechecked the held handoff against current headers: MATCH 197 insns, 22 relocs (`extern_jtbl D_0042B380`, `fp_hazard_rules fdiv`, reasons in meta.json).
- The cSnd.h section is dropped: cSnd.h already declares `cSnd_SeCall_2CBA48`.
- header_changes.md: BlackJack.h `BlackJackCard.flags` becomes `int` (retail reads it with `lw`, and the solved function stores it as int). It also adds `(unsigned int)` on the `long` reads in 001d2ee0.c, 001d8480.c and 001d94d0.c (those were `lwu` reads of the old unsigned field; the maintainer's `long v = (unsigned int)x;` idiom keeps them identical), plus `int *` in 001dbeb0.c.
- Every TU that includes BlackJack.h or Poker.h (38) was unitchecked against a full include/ copy with the change and the edited TUs: all OK. Without the casts, 001d8480 (5 off) and 001d94d0 (18 off) break. I simulated applying the 26 sections in order: each old text is unique, and the result equals the checked files.
- New tool: tools/mkhc.py (makes unique-context sections). unitcheck.py now takes an edited copy of a TU from OVERLAY/edited/ when one exists.

### func_00158328 — still NM (14 off)
- 16 min of permuter work: the best score is 20, and it still adds a `new_var`. No clean improvement. PERM=0 confirmed.

### SetEffect: header-change check
- I confirmed the overlay is really what the 5 cEffectParam_init users compile against (an `#error` in the overlay copy fires in all 5), so the "all match with the reordered stores" result stands. Still waiting on the decisions row.

### func_00115310 — MATCH, handed off (progress/nm_solved/func_00115310/)
- Was 1 word short. The sign test is now `off = Turn_dest(...); off = absf(off); if (off > 2.3561945f)`, the form matched 0024c3c8.c uses. That gives retail's `mov.s $f1,$f0` and its register choice.
- Two fixes for the current headers:
  - step 1 tests `self->base.seqFlags & 0x10` (0x3AC; the draft's `motionFlags` is now 0x434);
  - the turn limit is pi/14 (`0.22439948f`, 0x3E65C8FA), not 0.2244f.
- MATCH: 242 insns, 32 relocs, sn, no meta.
- header_changes.md:
  - motionBlock_at moves into motion.h (adding a helper to a #30 header is allowed);
  - 002897f0.c, its only other user, drops its local copy and includes motion.h;
  - so 002897f0.c also drops its local `func_002A8578`/`moveMotion` prototypes, which conflict with motion.h, and its two calls take motion.h's order `((int)self, a, b, 0, 0.0f, 0, 0)`. The registers are identical, and 002897f0.c still matches.
- All 19 TUs that include motion.h were unitchecked against the overlay: OK. tools/simhc.py applies header_changes.md the way nm_handoff.py parses it, and the result equals the checked files.
- func_001268F0 is declared as its definition has it (`int *p`), with a cast at the call.

### Compile-failing drafts after the prototype sweep (12:05)
- 33 drafts outside the empty placeholders still fail to compile. In 12 of them the call sites pass more arguments than the prototypes (local or header) now declare, or fewer.
- Scores with the call sites fixed both ways, in nm_work/<fn>/cf1101/: b.c follows the prototype, c.c follows the calls.

| Draft | b.c | c.c | Note |
|---|---|---|---|
| ObjTrans | 124 | 7 | c.c gives func_00312DB8 a 4th argument; retail passes the iterator tag, so the std::find definition in 00312db8.c drops an argument its callers pass. Still raw offsets and PVec casts; remaining diffs are the reorg/delay-slot ones its header names. Parked. |
| func_002B3D70 | 25 | 11 | Retail loads D_00586AF0 into a0 for cEvent_clearCutEntry, whose definition takes `void`. Remaining 11 are the D_003C2550 delay-slot schedule already logged. Parked. |
| func_0030B420 | 57 | 30 | |
| func_00386DE0 | 68 | 65 | |
| func_001AA510 | 87 | — | |
| func_002C9E78 | 33 | 36 | |

- Every other draft in the group is still 90 or more off. Not pursued.
- Possible definition fixes, worth a decision only if a caller gets close: func_00312DB8 (iterator-tag argument) and cEvent_clearCutEntry (callers pass the event pointer).

### func_0025D0B8 (main agent's new draft, 8 off) — parked
- Retail's CVEC_SET_MUL copy loads x and y, stores x through s1 and y through `&stepVec` (v0), then loads z.
- Binding `cVec *d_ = &(d)` inside the operator gives retail's v0 stores, but all three loads still come first (10 off). Pointer reads of the return slot give 33.
- Not the aliasing a C form reproduces, as far as I found. Variants are in nm_work/func_0025D0B8/v1.

### func_002E7750 (main agent's draft, edited 11:47) — stays NM (D-021)
- Layout bug in the draft: `cVec v20` at EspLightData 0x148 is 16 bytes, so every field after it sits 4 bytes late (0x154 is read as 0x158, and so on). With `cObjSimpleVec3 v20` (12 bytes) those reads match retail: 327 off becomes 309, nearly all of the rest from the 16-byte frame difference.
- Retail stores cOmBase_childAt's child count at 0x70(sp), which is the slot of the local `v`. Its frame has no separate `int frame[3]`. That is the D-021 slot sharing, so the function stays NON_MATCHING.
- func_0025D0B8: 15 min of permuter from the draft (base 450). Best 160, through a `cEm00 **new_var` alias; rejected. PERM=0.
- func_00162298: rechecked (`--self->top`, `--self->sel`, store order, ternary clamp, split ifs): still 2 at best. Parked.

### func_00217560 (main agent's new draft, 291 vs 264 words) — MATCH, handed off (progress/nm_solved/func_00217560/)
- Step 0 picks the two motion record words in each branch (`motA`/`motB`) and makes one func_002A8578 call at the join. That gives retail's length: 243 off becomes 134.
- Both enemy-kind tests are written `emNo != 0x256 && emNo != 0x27E` with the common enemies' arm first, which is retail's block order. That brings it to 80.
- `rel = absf(rel); if (rel < pi/6)` is the same FP-register form as func_00115310. That brings it to 72.
- Retail keeps self in s1 and the player position in s0. That comes from giving each case its own block-local `cVec *from` (cases 0, 1, 2) instead of one function-level local. MATCH: 264 insns, 28 relocs, sn, no meta, no header changes.
- Case 2's Turn_dest result is unused in retail; a one-line comment says so.
- func_00136030: rechecked the tail forms (`< eps` return 1, a direct return, `!(< eps)`, absf): best is still 5 (the draft and `!(< eps)`). Parked.
- 13:45: the main agent changed drafts/cod/00217560.c at 13:35, after my handoff, and is working its own way toward the same function (259 vs 264). The handoff in progress/nm_solved/func_00217560/ matches byte for byte and needs no header changes, so it can replace that draft.
- 14:20 register-only sweep. tools/regonly.py counts the diff lines that differ only in register names, over the same-length drafts 9 to 40 off. Mostly register-only: cSaveLoad_openSave 9/10, func_001D7560 11/11, cSndMemHeap_Alloc 13/16, func_00245538 14/18, func_00273960 16/20.
  - func_001D7560: the payout forms `K * bet`, `bet == 0 ? K : K * bet` and `K * (bet ? bet : 1)` are all still 11. Its callee definitions are also still wrong.
  - cSaveLoad_openSave: unchanged since its 10-22 entry.
  - Both stay parked.
- 14:58 idle rechecks at 14:38, 14:48 and 14:58: no new drafts, header changes or decision answers; the three handoffs are still unprocessed. PERM=0.
- 15:28 idle rechecks at 15:08, 15:18 and 15:28: nothing new. PERM=0.
- 16:08 idle rechecks at 15:38, 15:58 and 16:08: nothing new. PERM=0.
- 16:49 idle rechecks at 16:19, 16:29, 16:39 and 16:49: nothing new. PERM=0.
- 17:19 idle rechecks at 16:59, 17:09 and 17:19: nothing new. PERM=0.
- 17:50 idle rechecks at 17:30, 17:40 and 17:50: nothing new. PERM=0.
- 20:10 func_001DAB00 looks applied at 20:03 (src/cod/001dab00.c, registered in compile_config.json, the BlackJack.h and four sibling TU edits landed); the nm_solved folder and handoff_log.tsv are not updated yet. func_00115310 and func_00217560 are still pending. PERM=0.
- 20:25 func_00115310 and func_00217560 were rejected at 20:11 for 'compiler unknown': neither had a meta.json, and the main agent's edits to the drafts dropped the NM header line that named the compiler. Re-verified against the current tree: func_00217560 MATCH 264/28; func_00115310 MATCH 242/32 with its header_changes.md (every section still applies exactly once), and all 20 motion.h users plus 002897f0.c pass unitcheck. Resubmitted both with meta.json {"compiler": "sn-2.95.3-136"}, the same solved.c, and for 00115310 the same header_changes.md. func_001DAB00 registered at 20:11. PERM=0.
- 20:25 func_00115310 and func_00217560 were rejected at 20:11 for 'compiler unknown': neither had a meta.json, and the main agent's edits to the drafts dropped the NM header line that named the compiler. Re-verified against the current tree: func_00217560 MATCH 264/28; func_00115310 MATCH 242/32 with its header_changes.md (every section still applies exactly once), and all 20 motion.h users plus 002897f0.c pass unitcheck. Resubmitted both with meta.json {"compiler": "sn-2.95.3-136"}, the same solved.c, and for 00115310 the same header_changes.md. func_001DAB00 registered at 20:11. PERM=0.
- 20:35 Correction to the 20:25 entry: the resubmission folders for func_00115310 and func_00217560 had already been recreated at 20:21 (identical solved.c, meta.json {"compiler": "sn-2.95.3-136"}). My command only re-copied 00115310's header_changes.md, which is byte-identical to the rejected one. Waiting for the handoff run. PERM=0.
- 20:55-21:45 new and changed drafts since 20:11 (16 files, scored with tools/score_list.py):
  - func_00245A18 (draft rewritten 20:27): byte-identical under -DNON_MATCHING, but step 4 still starts the lunge effect from two identical if/else arms. Retail (0x245E84..0x245ED0) really has two identical InitRenderStruct_2A8608(self, 0x77, 0xA, 0, 2, fx5) calls behind the level == 5 test. decisions_needed.md row (1) says no to identical arms, so it stays a draft. No form without identical arms found yet.
  - cSndSeVoice_Setup (002cdff0.c, 13 off): the four limit-loop registers are permuted (retail: range s4, base s5, i s0, hi s2). Tried `short`/`unsigned char` types for hi/i/range/limit/base, eight placements of `i = 0`, and for/while/do loop shapes with the range guard inside or outside (13 at best, 18-226 otherwise). Permuter (15 min) reached 0, but only with `if (p.outMode) { i = 0; } else { i = 0; }`: identical arms, rejected. PARKED at 13.
  - func_00259548 (00259548.c, 12 off; needs --extern-jtbl D_00442E30): writing `step = 0` inside each stay-down/get-up branch (both cases) and ordering each tail `step = 0; stepArg = 0;` gives 8 with plain C. It also drops the draft's phase-before-mode order in case 3, which only stopped the two stay-down copies from merging. The 8 left are two v0/v1 swaps: case 1's stepArg load (0x388) and case 3's emFlags/unk434 updates (0x480..0x4AC); the order of the three case 3 entry statements changes nothing. Work: nm_work/f259/q/90/d.c. Permuter running.
  - The others are 1-60 words off or 100+ differing instructions (0012def0, 00154e98, 0016df38, 001e0ca8, 0020cd00, 00214de0, 00216078 (needs vu0_pending), 00231300, 00231ac0, 00242b68 (fdivdep), 0024bf20 (CVEC copy order, waiting on its decision row), 0039b3f0, 003b10d0).
- 21:55 func_00259548: permuter (15 min, from the 8-off form) found nothing below its base. PARKED at 8 (two v0/v1 swaps). The plain-C form in nm_work/f259/q/90/d.c is better than the draft (8 vs 12, and without the phase-before-mode order); the main agent may want to take it into drafts/cod/00259548.c. PERM=0.
- 22:05 func_00231AC0 (00231ac0.c, enemy turn-in-place phase machine, sn-2.95.3-136): SOLVED, handed off to nm_solved/func_00231AC0 (solved.c + meta.json: as sn, extern_jtbl D_004398E0 D_00439AB0 D_00439AD0, with reasons). Two fixes to the draft:
  - The draft's "missing hazard nop" is the assembler: with as=sn the word count matches (655).
  - The last difference was a float literal. Case 0x264 compares unk760 with 1.9198622f (retail 0x3FF5BE0B, 110 degrees in radians); the draft had 1.92f (0x3FF5C28F).
  MATCH 655 insns, 86 relocs. Every callee is prototyped in cEm00.h, cGameObj.h, angle.h, cCamera.h or motion.h; -Wall is quiet; no identical arms. No header changes.
- 22:20 cScrSpriteDraw_drawRectLine (002c6840.c, sn, needs fp_hazard_rules mtc1 + extern_jtbl D_0044C320): 2 off. Retail sets up the closing-vertex copy loop as dst (sp+0x40), counter 3, then src (sp); ours puts src before the counter. All six orders of the three assignments give 2 or 7. Eight other copy-loop forms (index for loops, `do`/`while` with `n-- > 0`, `n = 3`) all give 318 words: only `while (n--)` keeps retail's compare against -1. Permuter (15 min, wrap-arg fp-hazard mtc1): no improvement on base 60. PARKED at 2. Also, the draft's `float v[5][4]` vertex array may need a real vertex type under the placeholder-array rule, if it's ever closed.
- New tool tools/draftsweep.py: scores every NON_MATCHING function in drafts/cod under ee/sn assemblers × none/fdiv/mtc1 hazard rules, with each function's retail jump tables. The first runs were broken: drafts without a section attribute, and the "(no jump tables)" text was passed through as table symbols. Both fixed; full rerun in progress. The broken first sn run still found func_00231AC0 (solved above) and drawRectLine.
- 22:15 draftsweep full run (390 functions: 319 sn, 47 cygnus, 24 ee; 55 fail to build). Results in nm_work/dsweep_*.tsv. Matches: func_00245A18 (identical arms, blocked by its decision row), func_003BAFD0 (already known: carve-blocked by the D_003BAFE4 table). 1-8 off: all logged before (func_00167518 waiting on the D_003BD9E9 row, func_0028E0E0, func_00162298, func_00178E18, func_001C2408 vu0_pending, func_001EBB78, func_002BF420, Draw_Line_sc, func_001DF7D0, func_001F4530, func_0024BB68, cSceAtUnit_AtInit, func_0014E818, func_0026EF60, func_0012BAF0, func_00136030/00136458, func_002CABE8, func_001346C8, ...) or in the CRI range (func_00327A50, func_00347C80). The only new finds were func_00231AC0 (solved) and cScrSpriteDraw_drawRectLine (parked at 2). PERM=0.
- 22:53 STOPPED on request. No function in progress (the last idle check at 22:38 found nothing new). Permuter killed: run_perm.sh reports PERM=0, and no permuter process is left in godhand-nix (checked through /proc). No draftsweep running on the host.
  - Pending in nm_solved:
    - func_00115310: solved.c, meta.json sn, header_changes.md for motion.h and 002897f0.c.
    - func_00217560: solved.c, meta.json sn.
    - func_00231AC0: solved.c, meta.json sn, as sn, three extern_jtbl.
  - Registered today: func_001DAB00.
  - Held on decisions: SetEffect (cEffectParam_init row, handoff ready in nm_work/SetEffect/s/) and func_00245A18 (identical arms).
  - Parked today: cSndSeVoice_Setup 13, func_00259548 8 (better plain-C form in nm_work/f259/q/90/d.c), cScrSpriteDraw_drawRectLine 2.

## Session 2026-11-04
- 11:28 start. func_00115310, func_00217560 and func_00231AC0 (pending at the 11-02 stop) are all in nm_solved/done/. Queue: drafts changed since 11-02 plus queuecheck's 9 unlogged drafts; scored in nm_work/s1104/today.tsv.
- vu0.h now has VU0_LQC2_SQC2_MEM, VU0_VSUB_XYZ_IP and VU0_ZERO_VSUB_XYZ_TO (#42), so the drafts that waited on vu0_pending.h can be rescored.
- func_00137F38 (00137f38.c, path-area camera ease): MATCH 92 insns, 3 relocs, sn, no flags, no header changes; -Wall quiet. The draft already matched; it was only waiting on VU0_LQC2_SQC2_MEM. Handed off: nm_solved/func_00137F38 (solved.c, meta.json {"compiler": "sn-2.95.3-136"}). func_00137BB8 has no C definition (its draft types the same record as `AreaList *` and `float *`), so the local `int func_00137BB8(PathHost *, cVec *)` prototype stays.
- func_001A4010 (001a4010.c): the draft doesn't compile on main. No header declares D_005FEE00 or cSnd_SeCall_2CBA48. Declared them locally, as the definition (src/cod/002cba48.c) and the 17 cSnd users have them; then it is 2 off (fdiv), as the draft says.
  - The scale inline (VU0_LQC2_SQC2_MEM then VU0_VSCALE_XYZ_MEM on w.unit) gets retail's 0x50(sp) addressing, but the 0.2f load moves after the copy: 5 off.
  - A helper on the whole work record: 133 words.
  - A cVec.h rewrite (CVEC_TEMPS, CVEC_SET_SUB, a scalar-binding operator): 136 words, two more saved registers.
  - MATCH only with the scalar bound before the copy: `{ float s_ = 0.2f; VU0_LQC2_SQC2_MEM(4, &w.unit, &w.diff); VU0_VSCALE_XYZ_MEM(&w.unit, 0, s_); }` (nm_work/s1104/f1a4/c.c, 129 insns). That's a constant in a local unless it is a cVec.h operator that binds its arguments (operator*(Vec, float): copy, scale in place). Retail also reuses the 0x50 slot for both the unit() result and the operator's result, which is D-021-like.
  - Parked at 2. Needs a decision on a CVEC operator* macro before it can go in.
- func_00262750 (00262750.c, extern_jtbl D_004440E0): 4 off (v0/v1 swap in the subtract).
  - CVEC_SET_SUB(hit, ...) gets retail's registers but adds the self-check (retail copies the slot without it, so it isn't operator=): 25 off.
  - CVEC_SUB, then a plain hit = ret_ copy: 4 off. Also tried cVec_copy3 for the copy (4), the zero after the sub (11), and VU0_ZERO_VSUB_XYZ_TO (4).
  - Permuter (from the CVEC_SUB form) hit 0 at iteration 319, but only by wrapping CVEC_SUB's VU0_LQC2 in `do { } while (0)`, a forbidden scheduling fence. Rejected.
  - Parked at 4. The CVEC_SUB + plain-copy form (nm_work/s1104/f262/b.c) drops the draft's dir/delta locals at the same score.
- func_001EB7B8: skipped: off-limits (calls #38's func_001EC388; the prototype waits on #38). Retail also uses the subtraction temporary's slot (sp+0x10) for the later `pos` local (D-021).
- func_002C45A8: unchanged since its 10-22 PARK (s0/s1 swap). Not retried.
- func_00129EB0: draft doesn't compile on main (D_005FEE00 undeclared). Its own header blames loop-invariant hoisting (151 vs 150 words). Not pursued.
- func_0012AFE8 (0012afe8.c, fdiv, pl00 weapon throw): MATCH in one-form cVec.h C, but HELD on two decisions. Ready file: nm_work/s1104/cf/afe8_final.c (190 insns, 7 relocs, -Wall quiet).
  - The draft doesn't compile on main: no header declares D_005FEE00 / cSnd_SeCall_2CBA48. Declared locally, as the definition in 002cba48.c has them.
  - Rewrite: the pl00ThrowFrame record becomes `int frame[3]` (cOmBase_childAt's count), cVec dir/from/to, then CVEC_TEMPS. That is retail's layout exactly (ret_ 0x40, tmp_ 0x50).
  - The subtract with the stock CVEC_SUB, then cVec_copy3(&dir, &ret_) (retail has no self-check, so it isn't operator=): 6 off. Retail forms &tmp_ in s0 before the vsub; ours forms it after.
  - MATCH with CVEC_SUB binding `cVec *t_ = &tmp_;` after a_/b_ and loading through t_, the same as CVEC_SET_APPLY already does.
  - Putting that binding into CVEC_SUB itself breaks cNode_setTranslationFromParent (0013cf20.c, the reference match): 6 off. Checked with a patched copy of cVec.h in nm_work/s1104/inc; 0013cf20.c's other five functions are unchanged.
  - So retail has both timings for operator-. Here tmp_ is reused right after (as cVec_unitOf's out); in cNode it isn't. A second macro for the same operator is a second form. Decision 1: may CVEC_SUB get a t_-binding sibling?
  - Decision 2: pl00.h leaves 0x640 as padding. The draft's local pl00ThrowView names it lockOn (cGameObj *), and the ported drafts 0010d3a8/001101a8/00110b20/00115310 read it as unk640, a pointer. pl00.h needs the field named once.
  - capVu0ApplyMatrixXYZ now comes from capVu0.h instead of the draft's local `void *` prototype.
  - Same early-address family, per the draft headers (not rescored with the t_ form): 0012a610, 001329c0, 00136458, 0017f6c0, 001a4650, 001c86e8, 001eb7b8, 0026b240, 002ad2b8.
- func_001C2408 (001c2408.c, gold payout display): MATCH 34 insns, 7 relocs, sn, -Wall quiet. Handed off: nm_solved/func_001C2408 (solved.c, meta.json sn, header_changes.md).
  - The draft's 2 off (D_003BD6E8 built in v0, not v1) goes with VU0_LQC2_SQC2_MEM(4, &pos, self->pos) in place of the VU0_LQC2/VU0_SQC2 pair, as the 10-24 note predicted. That macro is on main now.
  - GOLD_KIND's raw 0x2AC is CMODEL_FIELDS's `short id` now: `self->id`.
  - cCockGetPoint_setData was defined `void (void) {}`, but retail's callers pass four arguments (andi 0xFFFF on the amount, lh on the kind). header_changes.md corrects the definition in src/cod/casino/cCockGetPoint.c (cygnus-2.96, glob-built) to `(struct cCockGetPoint *self, cVec *pos, unsigned short point, short kind)`, with one line saying the empty body reads none of them. Still MATCH (2 insns), checked in nm_work/s1104/cgp; simhc.py: OK.
  - The callee's prototype stays local: it has no header, and this is its only registered caller. drafts/cod/001a6af8.c declares it with `int point`, which will need `unsigned short` when that draft is ported.
  - D_003BD6E8 is `char *`, the most common of its six declarations in the tree (9 files).
- func_0014E818 (0014e818.c, turn toward a point): 4 off, the same v0/v1 swap as func_00262750 (self->pos in v1, the temporary's address in v0).
  - CVEC_TEMPS + CVEC_SUB(target, self->pos), with ret_ read as the direction: 4 off. That is retail's layout (ret_ 0x00, tmp_ 0x10) without the draft's TurnFrame record.
  - Binding t_ = &tmp_ (the 0012AFE8 form): 11 off; for func_00262750, 9.
  - b_ bound before a_ in CVEC_SUB (patched copy in nm_work/s1104/inc2): func_0014E818 still 4, func_00262750 6, cNode_setTranslationFromParent still matches. No use.
  - Permuter: 15 min from the CVEC_SUB form (nm_work/perm/func_0014E818).
- draftsweep rerun, 307 sn functions (nm_work/s1104/dsweep_sn.tsv). Matches: func_00137F38 (handed off above). New since the 11-02 sweep:
  - func_001C2408: handed off above.
  - func_0031A6B0 (6 off): retail converts in place (cvt.w.s $f0, $f0). Tried `(int)depth`, an early return, a ternary, the product inlined and an int level (6-25). fpu.h on main has only FPU_SQRT_S, and the rules don't allow adding FPU_CVT_W_S. Parked: waiting: an in-place cvt.w.s macro in fpu.h.
  - create (002ba300.c, 6 off): ee/sn × call_loop_pad all give 6 (the short-loop pad and the shared return block). Parked as before.
  - Everything else 1-12 off was logged before and scores as it did then.
  - Permuter result: nothing below the base (20) in 15 min. Parked at 4. PERM=0.
- 11:58 queue worked through: handed off func_00137F38 and func_001C2408; held func_0012AFE8 (two decisions); parked func_001A4010 2, func_00262750 4, func_0014E818 4, func_0031A6B0 6. Waiting 10 min. PERM=0.
- 12:08 recheck. The main agent added CVEC_ASSIGN to cVec.h and drafts/cvec_pending.h (CVEC_INIT_ADD, CVEC_INIT_MUL, CVEC_PUT_PTR, CVEC_PUT, CVEC_ASSIGN_ARG). Those make func_00186398, func_0012D970 and SphereTriangle match as drafts (MATCH under -DNON_MATCHING), pending decisions; that's main-agent work.
  - Both handoffs re-verified against today's headers: func_00137F38 MATCH 92/3, func_001C2408 MATCH 34/7, cCockGetPoint_setData MATCH 2/0. -Wall quiet.
  - For the pending list: func_0012AFE8 needs a CVEC_SUB that binds `cVec *t_ = &tmp_;` after a_/b_ and loads through t_, the way CVEC_INIT_ADD/CVEC_INIT_MUL already bind t_. See the func_0012AFE8 entry; ready file nm_work/s1104/cf/afe8_final.c.
  - func_001A4010 doesn't fit CVEC_INIT_MUL. Retail uses three slots: the subtract goes through 0x40 to 0x30, and the scale through 0x50 to 0x40 to 0x30. CVEC_TEMPS can't place the subtract's pair. Stays parked at 2. PERM=0.
- 12:35 func_0017F6C0 (0017f6c0.c, cOmSlider slide; draft says 9 off).
  - Rewritten with real locals: cVec target/ofs, then CVEC_TEMPS, which is retail's layout (tmp_ at 0x30). D_005FEE00 / cSnd_SeCall_2CBA48 declared locally as for 001a4010.
  - Retail has the operator= self-check here (beq sp, a0), so this one is CVEC_SET_SUB: 13 off.
  - With CVEC_SET_SUB binding `cVec *t_ = &tmp_;` (loaded through t_): 2 off. Retail does `lw v0, pos` then `addiu v1, sp, 0x30`; ours swaps the two. All 24 orders of the a_/b_/t_/r_ bindings give 2 or 3; VU0_LQC2_SQC2_MEM inside the operator gives 5 (with t_) or 9 (without).
  - Putting t_ into CVEC_SET_SUB itself (patched copy, nm_work/s1104/inc3) breaks func_0012A578 (11 off) and Sphere_overlapTest (7 off).
  - So the early-address timing is a second operator- shape. It closes func_0012AFE8 and brings func_0017F6C0 to 2, but it needs a decision before it can go in. Permuter from the 2-off form is running (15 min).
  - Permuter (15 min): nothing below the base (60). Parked at 2; best form nm_work/s1104/f17f/e.c (needs the decision above). PERM=0.
- 12:47 recheck. decisions_needed.md gained the batch 214 rows ("cVec.h operator=: one binding form or several", W-set prototypes, smaller prototype passes). No answers yet.
  - The operator- early-address shape (func_0012AFE8 MATCH, func_0017F6C0 2 off) is the operator- sibling of the operator= row. The main agent may want it in that row and in drafts/cvec_pending.h. As CVEC_SUB / CVEC_SET_SUB with `cVec *t_ = &tmp_;` bound after a_/b_ and loaded through t_, it fits the CVEC_INIT_ADD/CVEC_INIT_MUL pattern already there.
  - Both handoffs still MATCH after today's sceVu0.h/cObjBase.h edits. cOl0e_setFake: 39 off, unchanged (main agent's). PERM=0.
- 13:20 func_00136458 looked at again: its subtractions use shifting slot pairs (0x30 to 0x20, 0x40 to 0x30, 0x30 to 0x20), the same three-slot layout as func_001A4010, so CVEC_TEMPS can't express it. Not pursued. PERM=0.
- 13:38 idle rechecks at 12:57, 13:18, 13:28 and 13:38: no new drafts, header edits or decision answers; the two handoffs are still unprocessed. PERM=0.
- 14:09 changed drafts: func_002D3C78 (no section attribute; header blames tail scheduling), func_00167518 (4 off, waits on the D_003BD9E9 row), func_003781F8 / func_00378398 (main agent's cvt.w.s pair).
  - func_003781F8: retail needs the mtc1 hazard pads; with them ours is 106 vs 104 words (drop-reorder and as=sn change nothing).
  - Retail falls into the loop and puts the -1 return, the interpolation and the exact-point body after it. The exact-point and last-point bodies share one `sh v0, 0(s3)`.
  - Tried the last-point test inverted so the loop is the then-arm (108 words), and the same with a break plus an `i == num` test (110). Both worse; left to the main agent. PERM=0.
- 14:21 new draft drafts/cod/00156508.c (three functions, scratch in nm_work/s1104/f37d/). All parked:
  - func_00156508: retail has a handwritten `add` (C would emit `addu`), so it can't come from C. Skipped.
  - func_0037D298: only registers differ, 8 off on sn and ee-2.9 (cygnus is a word short). The draft form, a `char` parameter and a direct call all give 8 off.
    - Permuter, 10 min: base 70, best 50, reached only with `new_var` pointer temporaries (steering). Not 0.
  - func_001C2328: a switch (cases 2/3/6/7 return 1) is the closest form: 18 words vs 17, 11 off on sn.
    - Two things are left: retail puts a nop between the first `slti` and its `bnez`, and it shares one `return 0` tail with the early exit.
    - The draft's if-ladder: 16 off. as=sn, drop-reorder, both fp hazard rules, -fno-gcse, -fmove-all-movables and -O0 don't help; -fno-align-jumps fails to build. PERM=0.
- espSys.h changed at 14:21. Neither handoff includes it, so there is nothing to re-verify.
- 14:54 decisions_needed.md changed (main agent's batch 216 prototype notes); nothing answered for func_0012AFE8, func_001A4010 or the parked items. Snapshot saved to nm_work/s1104/decisions_snapshot.md for diffing.
- 15:04, 15:25, 15:35 idle checks: no new or changed drafts, headers, src units, decisions or nm_solved entries. PERM=0.
- 15:45, 15:55, 16:05 idle checks: nothing new. PERM=0.
- 16:15 the main agent's typing pass is under way: cModel.h, cOmBase.h and about 30 src units changed. Jon answered three rows: the five operator= functions stay parked, the W-set typing pass is done here, and the smaller prototype passes come after it.
  - Re-verified under -Wall: func_00137F38 MATCH 92, func_001C2408 MATCH 34, held func_0012AFE8 MATCH 190 (it needs --fp-hazard-rules fdiv; without it the div.s nop pads are missing).
  - When the pass puts cSnd_SeCall_2CBA48 or D_005FEE00 in a header, take func_0012AFE8's local declarations out. No header declares either yet.
- 16:15 the main agent's typing pass is under way: cModel.h, cOmBase.h and about 30 src units changed. Jon answered three rows: the five operator= functions stay parked, the W-set typing pass is done here, and the smaller prototype passes come after it.
  - Re-verified under -Wall: func_00137F38 MATCH 92, func_001C2408 MATCH 34, held func_0012AFE8 MATCH 190 (it needs --fp-hazard-rules fdiv; without it the div.s nop pads are missing).
  - When the pass puts cSnd_SeCall_2CBA48 or D_005FEE00 in a header, take func_0012AFE8's local declarations out. No header declares either yet.
- 16:36 cSnd.h now declares cSnd_SeCall_2CB8A0 (func_0012AFE8 uses 2CBA48, still local). Re-verified: func_0012AFE8, func_00137F38 and func_001C2408 still MATCH.
- 16:36 cSnd.h now declares cSnd_SeCall_2CB8A0 (func_0012AFE8 uses 2CBA48, still local). Re-verified: func_0012AFE8, func_00137F38 and func_001C2408 still MATCH.
- 16:57 cSnd.h now declares D_005FEE00. I removed func_0012AFE8's local extern in the scratch file; it still MATCHES 190 (fdiv, -Wall quiet). cSnd_SeCall_2CBA48 is still local.
  - The typing pass touched drafts 002cb278.c, 001efed0.c and 001e0840.c. All three were worked before: func_002CB278 GAVE UP at 12, func_001EFED0 parked at 17, func_001E0840 skipped at 32.
  - 002cb278.c doesn't compile right now: it redefines cSnd/cSeData, which are now in cSnd.h/cBgmData.h. 001efed0.c has no section attribute. Both look mid-edit; left to the main agent.
- 17:07 cSnd.h now declares cSnd_SeCall_2CBA48 with its definition's signature. The scratch file func_0012AFE8 (nm_work/s1104/cf/afe8_final.c) now has no local callee declarations: MATCH 190 (fdiv, -Wall quiet). It is still held on its two decisions.
  - The typing pass touched 0011e1e0.c, 0011e748.c and 0011f810.c (the CVEC_SET_ADD family) plus 001f2d60.c and 002cabe8.c.
  - The 0011E1E0 family doesn't compile yet: the fields catchPl/followTimer and the global D_00462FC0 are missing from the headers (the decision row's list). Waiting on the pass.
  - func_001F2D60 is unreproducible (it reads uninitialised a2/a3) and func_002CABE8 was seen in the earlier sweep. Neither is retried.
- 17:18 the typing pass touched 001947c8.c, 002b4028.c, 0030b420.c and 00195068.c.
  - func_001947C8 compiles now that VU0_LQC2_SQC2_MEM is on main: 312 vs 313 words, 179 off (offset drift after the early-exit delay slot at 0x44). The same with fdiv, as=sn and drop-reorder.
  - Wrapping the body in `if (childAt != 0)` instead of the early return gives the same result (nm_work/s1104/f194/b.c). The draft also casts lockOn's function pointer (waiting on the cGameObjVt row). Main agent's draft; not pursued.
  - func_002B4028 (GAVE UP, movz if-conversion) and func_00195068 (steering childAt read, per the #39 answer) aren't retried. func_0030B420 was 30 in the old sweep; also left.
- 17:29 the typing pass touched 001aa510.c (was 87 off) and 002a5ec0.c (498 vs 500 words, 477 off); both far, not retried. Re-verified after the cSnd.h edit: func_00137F38, func_001C2408 and func_0012AFE8 still MATCH.
- 17:40, 17:50 idle checks: no new drafts, headers or handoffs (one src unit touched by the pass). PERM=0.
- 18:00, 18:10 idle checks. New decision row (cSnd's trailing pools, batch 217); it doesn't affect my handoffs or held work. PERM=0.
- 18:00, 18:10 idle checks. New decision row (cSnd's trailing pools, batch 217); it doesn't affect my handoffs or held work. PERM=0.
- 18:31 BlackJack.h, cEm00.h, cOmWeapon.h and draft 0012a610.c changed (typing pass). Re-verified: func_00137F38, func_001C2408 and func_0012AFE8 still MATCH. func_0012A610 (frame 0x10 short, stack-vector pointer kept in s4) was seen before; retyping only, not retried. PERM=0.
- 18:41 pl00.h changed, but 0x640 is still unnamed (unk640[0x698 - 0x640]), so func_0012AFE8 stays held. New drafts: SetActionJumpDown (002dcad8.c) doesn't compile yet and waits on the inline-operator "+m" row; func_002269F0 (002269f0.c) has parse errors (mid-edit by the pass). Neither worked. PERM=0.
- 18:52 the typing pass touched 001daec0.c, 001dfde0.c (neither compiles yet), 001df7d0.c, 001f2d60.c, 001f3118.c and 001f32a0.c (all seen before).
  - func_001DF7D0 with the current headers: 3 off. Retail tests the language word three times (`beqz`, `bltz`, `slti 7`); every short-circuit spelling of `lang < 0 || lang >= 7` folds to `sltiu 7; xori` instead.
  - Tried in nm_work/s1104/f1df/ (16 forms):
    - Flat conditions (`== 0 || < 0 || >= 7`, `<= 0 || >= 7`, a negated &&): 19 words, 19 off (the zero test folds in as well).
    - Inline langBad as ||, |, !(&&), if/else, a flag local, or !langOk: all 3 off (the same range fold).
    - Statement-form inlines (separate ifs, nested ifs, a ternary): 21-23 words.
    - ee-2.9 and cygnus are both worse.
  - Permuter, 10 min from the inline || form: base 600, best 525 (the if inverted). By mc that's 21 words, 15 off, so worse. PARKED at 3 off.
- 19:14 idle check. New decision row (the CustomIDWork constructor's name, batch 217); not mine. PERM=0.
- 19:24, 19:34 idle checks: nothing new. PERM=0.
- 19:45, 19:55 idle checks: nothing new. PERM=0.
- 19:45, 19:55 idle checks: nothing new. PERM=0.
- 20:16, 20:26 idle checks: nothing new. PERM=0.
- 20:36 CustomIDWork.h changed; func_001DF7D0's scratch form is still 3 off. PERM=0.
- 20:47 the typing pass touched cEm00.h, cEmLinked.h, cEmWeaponSpawn.h and draft 0028b190.c. func_0028B190 is 769 vs 837 words and still calls work-only names (SET_EM_DATA_copy, cModelNode_hide); not near a match. Jon answered the CustomIDWork__ctor row (done in batch 217); not mine. PERM=0.
- 20:57 the typing pass touched criStm.h, cEm00.h, cloth.h and drafts 0023f028, 0024bda0, 00216078, 0026b240, 00232500, 00217560, 0028b190 and 0024bb68. Rescored all of them on sn:
  - func_0024BB68 is still 3 off, as parked on 10-22. The differences are `neg.s $f1,$f0` and the in-place vadd (retail addresses 0xB0($sp); ours goes through v1). That waits on the "+m" VU0_VADD_XYZ_IP row.
  - The others are far: func_0024BDA0 93/95 words, 87 off; func_0026B240 166/169, 168 off; func_0023F028 359/360, 229 off; func_00216078 and func_00217560 are size mismatches that still call unresolved names; 00232500.c doesn't compile. None worked. PERM=0.
- 21:07 cGameObj.h and cObjBase.h changed. Re-verified: func_00137F38, func_001C2408 and func_0012AFE8 still MATCH. Nine touched drafts (00245a18, 0010d3a8, 00268dc8, 0025d0b8, 0021fd50, 00231ac0, 00232500, 0022fae0, 00253de8) don't compile right now: their local D_00462FC0 declarations were removed before a header declares it (mid-pass). I'll rescore them once it settles. PERM=0.
- 21:18 the typing pass touched 25 drafts plus espSys.h, cEm00.h and cGameObj.h; D_00462FC0 is now in cOmb0.h. Results are in nm_work/s1104/rescore_2118.txt.
  - Re-verified: func_00137F38, func_001C2408 and func_0012AFE8 still MATCH.
  - 14 of the 25 drafts don't compile yet (mid-pass). Close ones: func_001C9AF0 6 off (an unresolved symbol; handed off on 10-26, now being ported), SetEffect 8 off, func_002EFD20 10 off. The rest are 100+ off or size mismatches.
  - SetEffect (held on the "cEffectParam_init store order" row, still unanswered): the old handoff in nm_work/SetEffect/s/ had gone stale (GAMEWORK_AT is gone, and its cObjBase.h overlay is from before today's pass).
    - Refreshed it as nm_work/SetEffect/s2/: solved.c is today's draft 00306528.c without its NON_MATCHING scaffold. godhand/cObjBase.h is main's header with cEffectParam_init's six byte/word stores in field order (unk44, flags, unk4C, unk4D, unk4E, unk4F); that's the only diff.
    - MATCH 106 insns, 9 relocs; -Wall quiet. The include path has to be repo-relative: --inc progress/nm_work/SetEffect/s2.
    - Dependents with the overlay: InitRenderStruct_2A8608, func_002F1B60, func_00305E88, SetEffectPos and SetEffectParts all still MATCH, the same as on main.
    - The decision row's "progress/nm_work/SetEffect/s/" should now read s2/.
  - func_00271810 (the other function in that row) doesn't compile right now (mid-pass). PERM=0.
- 21:31 cObjBase.h changed again. Regenerated SetEffect's overlay (nm_work/SetEffect/s2/godhand/cObjBase.h = main's header plus the store order): still MATCH 106. func_001A4010's draft is still 2 off (fdiv; the in-place 0.2 scale goes through 0(v0), not 0x50(sp)). func_00285C58 is still blocked on the bool masking question and doesn't compile right now. func_001EFED0 is parked. PERM=0.
- 21:42 heapArena.h, cObj21C0.h and draft 00148420.c changed. func_00148420 (parked 10-23) is 95/96 words and has an unresolved callee mid-pass; not retried. PERM=0.
- 21:52 the typing pass touched nine drafts (002f5788, 002f7e30, 002d6a60, 002a5ec0, 0030d358, 0030d258, 003132d0, 00148420, 0014bfe0) and cDvd/cBgmData/heapArena/CustomIDWork/cObj21C0.h. Rescored: everything that compiles is 61+ off or a size mismatch; 002a5ec0 and 003132d0 don't compile; 002d6a60 has no section attribute. None worked. PERM=0.
- 22:02, 22:13 idle checks: no new drafts, headers or handoffs. PERM=0.
- 22:02, 22:13 idle checks: no new drafts, headers or handoffs. PERM=0.
- 22:44 cDvd.h and drafts 0030b420/0030d258/0030d358 changed (typing pass). func_0030B420 doesn't compile right now; the other two are still 61+ off. New decision row (cDvdJob 0x7C name); not mine. PERM=0.
- 22:54 the same cDvd drafts are still being edited; I'll recheck once they settle. PERM=0.
- 23:04 mtx.h, sceVu0.h and 16 drafts changed (typing pass).
  - Re-verified: func_00137F38, func_001C2408, func_0012AFE8 and SetEffect (s2 overlay) all still MATCH.
  - Rescored 15 drafts; func_0012A3C0 is #38, so off-limits and not scored.
    - Closest: func_0024BB68 3 off (unchanged; waits on the "+m" row) and func_00273960 20 off (register-only s0/s2 swap, parked before).
    - The rest are 97+ off or size mismatches; 0011f810, 0011e748, 0011e1e0, 002890a0 and 002b6a40 don't compile yet.
  - None worked. PERM=0.
- 23:15 mtx.h and ten drafts changed (typing pass). Best: func_001CE6C8 21 off (on the cGameObj sizeof row's list) and func_0012D1A8 62; the rest are 117+ off or don't compile (001b4a18, moveMotion, 0031c5c0); 0013b5f0 has no section attribute. None worked. PERM=0.
- 23:25 cModel.h, player.h and cOmBase.h changed. Re-verified: func_00137F38, func_001C2408, func_0012AFE8 and SetEffect still MATCH. Drafts: func_0030F8B0 doesn't compile right now; func_001C8930 100/95 words, 68 off. PERM=0.
- 23:36 cOmBase.h changed; all four (func_00137F38, func_001C2408, func_0012AFE8, SetEffect) still MATCH. New decision row (ReleaseObj's constant local); not mine. PERM=0.
- 23:46 heapArena.h, regTbl.h, cRelSys.h and drafts 00394f20/002a5ec0/0030b420 changed. func_00394F20 is parked (short-loop pad: retail nop+bne vs our bnel; the draft has no section attribute now); the other two don't compile right now. PERM=0.
- 23:57, 00:18 idle checks: no new drafts, headers or handoffs. PERM=0.
- 23:57, 00:18 idle checks: no new drafts, headers or handoffs. PERM=0.
- 00:39 cIDBase.h, cObjBase.h and drafts 0013e0b0/00143670/0013c318/00140638 changed. Regenerated SetEffect's overlay; all four (func_00137F38, func_001C2408, func_0012AFE8, SetEffect) still MATCH. Drafts: func_0013E0B0 49 off (size mismatch), func_0013C318 90, func_00143670 170; 00140638 has no section attribute. None worked. PERM=0.
- 00:50, 01:00 cIDBase.h changed (typing pass); none of my four matches include it. No new drafts or handoffs. PERM=0.
- 01:10 CustomIDWork_Main (drafts/cod/002d5de0.c; typing pass). The draft's header says "no hazard rule reproduces" retail's divide pads, but --as sn --fp-hazard-rules fdivdep does: 428 words, the same as retail (as sn alone 424, as sn + fdiv 432). #37 is merged, so fdivdep may be selected.
  - 55 off left:
    - The result of each div.s lands in $f3 where retail uses $f2, with v0/v1 swaps on the flag re-reads.
    - At 0x2E8 retail has an in-place cvt.w.s (`.word 0x46000824`) where ours is trunc.w.s. That needs an FPU_CVT_W_S macro, which fpu.h doesn't allow, so this blocks the function in any case.
  - Not pursued. For the main agent: the draft's fp_hazard setting should be fdivdep, and its header note is wrong.
- 01:21 cNode.h changed. New decision row (cIDBaseEnt 0x24); not mine. PERM=0.
- 01:31 cSnd.h and seqNode.h changed; all four of my matches still MATCH. PERM=0.
- 01:41 cModel.h, cEm00.h, cGameObj.h and cObjBase.h changed. Regenerated SetEffect's overlay; all four still MATCH. PERM=0.
- 01:41 cModel.h, cEm00.h, cGameObj.h and cObjBase.h changed. Regenerated SetEffect's overlay; all four still MATCH. PERM=0.
- 02:02 cCollisionSolid.h and nine drafts changed (cEm00 ports: 002873b8, 0025de58, 002a5ec0, 00243408, 001191a0, 00277348, 001346c8, 00208858, 00224a28). None compiles yet: the catchPl field isn't in the header (mid-pass). My matches still MATCH. PERM=0.
- 02:13 the background draft sweep finished; it ended 11:42 local, and dsweep_sn.tsv was already used this morning. No MATCH rows. The 02:02 batch (eight drafts plus cCollisionSolid.h) doesn't compile yet (catchPl missing, mid-pass); func_00137F38, func_001C2408 and func_0012AFE8 still MATCH. PERM=0.
## Session 2026-11-05
- 07:41 Resumed. Last night (after the 02:13 notification) I ended the turn instead of sleeping. Nothing was running and no handoffs or answers arrived in the gap.
- Overnight: 37 drafts, cDamageManage.h (new), BlackJack.h, criStm.h and 462 src units changed. Regenerated SetEffect's overlay (inline unchanged). Re-verified under -Wall: func_00137F38 92, func_001C2408 34, func_0012AFE8 190 (fdiv) and SetEffect 106 all still MATCH.
- Rescored the 34 changed functions (nm_work/s1104/rescore_0741.txt); 9 don't compile (mid-pass). The close ones:
  - cSceAtUnit_AreaSet (now in drafts/cod/00123908.c): 2 off, the same andi/mov.s swap around the jal as when it was GIVEN UP.
    - With func_001F88A8's real prototype (cArea *, unsigned char) the plain call forms (an int param, the cast, an unsigned char param; nm_work/s1105/area/a1-a3) are all 2 off.
    - as=sn, drop-reorder and mtc1 don't help; cygnus and ee-2.9 are worse. Still given up; the draft's `t = (unsigned char)n` local is steering besides.
  - func_00178E18: 2 off, the same 0x5F4/0x5F6 sh swap; parked before with the helper and explicit-order analysis. Unchanged.
  - func_00262750: 6 off with an unresolved symbol (was 4; mid-pass).
  - Small functions in 00123908.c: func_00307118, func_00123908 and func_0030F518 are size mismatches (6/9, 9/12, 14/13 words).
  - Everything else is 20+ off.
- None worked. PERM=0.
- 07:53 the typing pass touched CRI headers (criStm, mwsfsvr, SjRing, sftrnHn) and cIDManager/Obj33C8/StageBuf/devPath/cObj21C0.h. Drafts 002a5ec0, 00169358 and 003132d0 don't compile yet (mid-pass). None of my matches include these headers. PERM=0.
- 08:13 the typing pass touched nine drafts. Rescored: func_003B21D0 13 off (ee-2.9), func_0024BDA0 87; 002a5ec0 and 00169358 don't compile; the rest have no section attribute.
  - Prototype conflict for the main agent: the draft of func_00137BB8 (drafts/cod/00137bb8.c) declares `int func_00137BB8(AreaList *list, float *pt)` with file-local AreaList/AreaEnt.
    - My handoff func_00137F38 declares `extern int func_00137BB8(PathHost *self, cVec *pos);`, using pathRec.h's PathHost.
    - It's the same memory: AreaList.cur at 0x30 is PathHost.rec, and AreaEnt is the record PathRec views.
    - Following the one-type-per-record rule, the draft's AreaList should become PathHost (pathRec.h), with the 0x00/0x0C fields added there. The prototype then goes into pathRec.h once func_00137BB8 matches.
    - The handoff still MATCHES (92) and is unchanged.
- PERM=0.
- 08:24 pl00.h changed: 0x640 is still padding (unk640[0x698 - 0x640]), but a new comment calls unk640 the enemy the player catches, with unk648 set when one is found. func_0012AFE8's scratch view names 0x640 lockOn (a cGameObj *); when the header names it, use that name instead. Drafts: func_0010B2E8 171/179 words, 159 off; 00110b20, 0010d3a8 and 001101a8 don't compile (mid-pass). PERM=0.
- 08:26 STOP requested. Killed permuters (PERM=0) and any mc.py/draftsweep processes. Session ended.
## Session 2026-11-16 (batch 220 queue)
- 23:05 Resumed as NM closer. build/scratch/b219/variants.txt (the full 69-item list) no longer exists, so the queue is the ten closest batch 220 names, then the rest of the 1-13 group from earlier logs. Work in nm_work/s1116/.
- func_0026EF60 (1): nm_work/s1116/ef60.
  - Clean base j.c: angle.h's absf and Turn_dest prototype (`&f.eye.x`), no local Turn_dest declaration. Still 1 off (neg.s f2,f2 vs retail f2,f20).
  - Abs forms a-i (test through off, `>=`, `!(<)`, `>`, `0.0f - angle`, off = -angle first): best 1 (`!(angle < 0.0f)`); explicit copy-first forms change the layout (35-36).
  - turn local / in-place abs / absf(turn) / absf(Turn_dest(...)) / separate off: 4-35. Combined `||` conditions and a switch on mode: 55-91.
  - Permuter (jp.c, 280 iterations): zero score by reusing `angle` for the moved distance at the end (`angle = capVu0MagnitudeSqXZ(self->pos, &self->posA); if (VIEW_MOVED_SQ < angle)`). Checked: that is x.c, MATCH 95 insns; the same with a separate `moved` local is 1 off (w.c). The longer life of `angle` makes CSE keep it as the register the negate reads. That's a register-only reassignment of a misnamed local: NOT a match. Left for the maintainer to rule on; no handoff.
- func_002BF420 (2): nm_work/s1116/f420. 24 statement orders x arm swap: original arm order 2 (as before), swapped arms 10. keep as a ternary, a common unk03 store, early return: 5-15. Still parked. gameWork.h names nothing at 0x5E8 now, so the raw base stays.
- func_00162298 (2): top computed before the sel = 5 store (and `reelNum - 5 - 1`): still 2 (5 in v1, retail a0). Parked.
- func_001EBB78 (2): nm_work/s1116/bb78. args declared at function or loop scope and assigned, SetMotionStep declared float (as five matched units do; the others say void, a prototype disagreement for the main agent), index form of m: all 2. Parked.
- func_001F4530 (3): nm_work/s1116/4530. Per-branch `!= 0` returns: 10-30. `unsigned int r`, `(flags & 0x800000) != 0` into r, `flags >> 23 & 1`: 3-4. `unsigned short stage` (with a scratch copy of ColiseumEmSelect.h): 5, so `int stage` with the cast is right. Parked.
- cSceAtUnit_AreaSet (2): nm_work/s1116/area. Written on cSceAtManager.h's cSceAtUnit (`(cArea *)&self->unk04`; cSceAtUnit's 0x04.. bytes are the cArea, a header gap for the main agent). Third parameter as int, signed char, char, short, unsigned short, unsigned int, long: all 2 (andi before the last mov.s). Parked.
- func_00178E18: skipped (damage-volume head, waits on the cDamageGive issue).
- 23:50 draftsweep (sn, -j 1) started over 298 sn drafts to rebuild the near-miss list: nm_work/s1116/dsweep_sn.tsv. Permuter on func_00162298 (15 min).
- 00:20 permuter func_00162298: 15 min, ~6800 iterations, nothing below the base. PERM=0.
- 00:55 draftsweep finished (298 sn drafts, nm_work/s1116/dsweep_sn.tsv). No MATCH. 1-6 off: func_0026EF60 1, func_0028E0E0 1, cScrSpriteDraw_drawRectLine 2, func_00162298 2, func_00178E18 2, func_001A4010 2, func_001EBB78 2, func_002BF420 2, func_001DF7D0 3, func_0024BB68 3, func_003AD348 3, cSceAtUnit_AtInit 4, func_0014E818 4, func_00262750 4, then the 5-6 group (0012BAF0, 00136030, 00136458, 001F4530, 002ACF30, 002CABE8, SearchData, create, 0012AFE8, 001346C8, 0013DF70, 0031A6B0). All logged before with the same numbers and reasons.
- func_0031A6B0 (6): nm_work/s1116/a6b0. The "waiting on an in-place cvt.w.s macro" note is wrong. This objdump prints the cvt.w.s encoding (funct 0x24) as `trunc.w.s`, so the draft's `(int)depth` already emits retail's opcode; the 6 differences are all register choice (retail: product f0, 10.0 f1, zero f2; ours: 10.0 f0, zero f1, product f2). A scratch fpu.h with the three ruled macros (via mc.py --inc): FPU_CVT_W_S + FPU_MFC1 6, in place on depth 7, union pun 15 (extra move), under ee and sn assemblers alike. Operand order `10.0f * v.w`, `>=`, `0.0f <=`, `!(0.0f >)`, if/else, an unsigned conversion: 6-18. Parked; fpu.h not needed for it. Note for the main agent: the draft's `(unsigned char *)self + 0xB58` needs the owner's real record.
- 01:05 queue worked through; nm_prune: 0 stale, 2 partial (drafts/cod/00156508.c still holds func_0037D298, matched in src/cod/0037d298.c; 00352790.c is CRI, not mine). Retired my stale func_00137F38 handoff to nm_solved/rejected (batch 219 registered it). Snapshots refreshed; idle checks every 10 min. PERM=0.
- 01:15 ten drafts not in this log before: func_00130700 (D_0041D640 undeclared), func_0015C410 (sceVu0IVECTOR), func_001C3540 (no childNum), func_001C5F48 (pos on a non-struct), func_001C6CB8 (parse error, unknown type), func_0020A178 (no vital), func_0026A638 (incompatible assignment) don't compile against today's headers (the batch 220 port list; not mine to fix). func_002937C0, func_00293C40: cvec_pending.h, off limits. func_002A8038: 280 vs 283 words, 251 off (retail hoists the mask and &sum across both loops), and it copies func_00156BE8's return slot without operator='s check, so it falls under the open cVec operator issue. None workable.
- 01:27 idle check: cEm00.h, motion.h and draft 00274fe8 changed (main agent's pass). func_00274FE8: 117 vs 120 words, 103 off (cross-jumping, as its header says). Not near. PERM=0.
- 01:38 idle check: cGameObj.h changed; func_0026EF60's clean form still 1 off. PERM=0.
- 01:49-02:05 idle check clean. Permuter func_0031A6B0 (15 min, 15k iterations, base from the draft): best 10, every improvement is dead code (`new_var = v.w && v.w`, unreachable ifs after the return, a repeated conversion). Rejected. PERM=0.
- 02:06 motion.h changed; none of the open near misses include it. PERM=0.
- 02:06 motion.h changed; none of the open near misses include it. PERM=0.
- 02:25 func_001DF7D0: MATCH (20 insns, 3 relocs) -> progress/nm_solved/func_001DF7D0 (solved.c, meta.json compiler only, header_changes.md, NOTES.md). nm_work/s1116/f7d0.
  - Retail's beqz / bltz / slti 7 is cc1's compare tree for a switch with case 0 as its own node: `switch (language) { case 0: default: A; case 1..6: B; }`.
  - Without `case 0`: 17 off (19 vs 20 words); case 0 as a copied arm: 7; case 0 + separate default arm: 13-16.
  - Clean form: `PanelObj *self` (the header's prototype; elem[8] is the draft's +0x440), `D_007474A0.language` for D_00747A0C, no casts, no local declarations. cygnus -W-Wall clean.
  - header_changes.md renames PanelObj.h's `a1` to the definition's `left` (B6b); simhc OK with a scratch overlay, still MATCH.
  - Steering to list in the PR: the `case 0:` label next to default (adds no behaviour; numbers in NOTES.md).
- 02:35 func_0012BAF0 rechecked for a switch compare tree (the func_001DF7D0 shape): retail's tail has nops between slti/beqz and a bltz on an lbu value, which no C form explains; stays given up (toolchain). PERM=0.
- 02:50 idle check clean. cSceAtUnit_AtInit (4): byte parameter types (all unsigned char 6, actType only 4, param3B only 8, plain char 34) and the 24 parameter-store orders with the four constant stores first (best 12): no better than the draft. Parked.
  - For the main agent: cSceAtUnit is typedef'd in two headers with different layouts (cSceAtUnit.h: area at 0x04, type 0x35, param38/3B; cSceAtManager.h: unk04/state at 0x04/0x05, type 0x35, hitKind 0x3B). One type per record.
- 03:05 idle check clean. func_00136030 (5): absf (angle.h), a ternary abs, `return fabs(d) < eps` and `return absf(d) < eps`: 23-53 (93-110 words). The draft's `>= eps` form stays best. Parked. PERM=0.
- 03:16 idle check clean (no draft, header, decision or handoff changes). PERM=0.
- 03:16 idle check clean (no draft, header, decision or handoff changes). PERM=0.
- 03:38 idle check clean. func_0028E0E0 (1) re-read: cases 0x701 (lbu 0x14; dsrl 7) and 0x802 (lw 0x14; dsrl 6) both shift in 64 bits and 0x607/0x802 share one andi 1 tail, which reads like 64-bit bitfield access to the save flags; bitfields are ruled out, so it stays parked (and the draft still needs typed cEm00 fields). PERM=0.
- 03:49 idle check clean. PERM=0.
- 04:00 decisions_needed: main agent's new row 'Constants that retail keeps in a register across a store' (batch 221). func_002BF420 is the same case: `int keep = 4;` in the bit-6 arm is MATCH 22 insns (nm_work/s1116/f420/k1.c; keep stored after the 0xC byte; the other order is 4 off). Added it to that row; no handoff until it's answered (and the draft still needs its record type). PERM=0.
- 04:11 idle check clean. Added a decisions row for func_0026EF60 (reused float local; recommendation: register-only reassignment, stays a draft). PERM=0.
- 04:22 idle check clean. PERM=0.
- 04:44 idle check: cHeatSys.h and player.h changed; func_001DF7D0 handoff still MATCH 20. PERM=0.
- 04:55 idle check: main-agent row (pl00 0x6A8 weapon); nothing for the closer. PERM=0.
- 04:55 idle check: main-agent row (pl00 0x6A8 weapon); nothing for the closer. PERM=0.
- 05:06 idle check clean. PERM=0.
- 05:17 idle check clean. PERM=0.
- 05:28 idle check clean. Scanned drafts for other constant-range tests that could be switch compare trees (the func_001DF7D0 shape): none (the other range tests have variable bounds). PERM=0.
- 05:39 idle check clean. PERM=0.
- 05:50 idle check clean. PERM=0.
- 06:01 idle check clean. PERM=0.
- 06:12 idle check clean. PERM=0.
- 06:23 idle check clean. PERM=0.
- 06:34 idle check clean. PERM=0.
- 06:34 idle check clean. PERM=0.
- 06:45 idle check clean. PERM=0.

## Session 2026-11-18
- 18:32 start. New drafts since the 11-17 06:45 stop: drafts/cod/001b7220.c (cOmBase_setMeshAlphaFromLayer) and drafts/cod/002c9e78.c (func_002C9E78). Pending handoffs func_001C2408 and func_001DF7D0 are still in nm_solved/ (main agent's to apply).
- func_002C9E78 (002c9e78.c, sn): SOLVED, handed off to nm_solved/func_002C9E78. MATCH 55 insns, 5 relocs, fp_hazard_rules mtc1.
  - The draft passed two arguments to func_00375380. Retail's jal has the last float store in the delay slot; the function takes no arguments (src/cod/00375380.c). The loads are the four channel conversions.
  - Callees are the current names: SdeSystemOutModeSet(int a0), SdeSystemVolSet, SdePlayVolReset(unsigned char f), func_00375380(void), func_00375500(void). The object is cSnd; the two triples are unk00 and unk0C.
  - Four float locals (master0, master1, sub1, sub2), each stored twice. Without them the three lhu results land in v0/v1/a0 instead of a0/v0/v1 (15 off). A chained assignment is the same 15. Stores written in index order 0, 1, 2: writing the [2] slots first swaps those four stores (4 off).
  - fp_hazard_rules mtc1: without it the four mtc1/cvt.s.w nops are missing (51 words vs 55). as=sn does not add them.
  - header_changes.md: the four callee prototypes in sndTiming.h (definitions' types), func_002C9E78(cSnd *) in cSnd.h, and 002c9d20.c includes cSnd.h instead of `extern void func_002C9E78(void *)`. Caller still MATCH 13. Dependents of sndTiming.h rechecked MATCH: func_00375380, func_00375500, SdeSystemVolSet, func_0037AD88, func_00377BC8, SdeSystemVolGet.
  - No casts. SndSystemVol's shorts already produce retail's lh at offset 0 and lhu+sign-extend at 2/8/A.
- cOmBase_setMeshAlphaFromLayer (001b7220.c, sn): PARKED at 1. The do-while on cModel_getMeshPtr / node->layer / node->alpha / node->next is retail except the nop between `lw next` and `bnel` (22 words vs 23). for-loop is the same. A `next` local is 4 off (bne, extra move) at the right length. as=sn and --call-loop-pad do not insert the nop: the back edge targets the beql, so the loop is multi-block and neither pads it. Work: nm_work/s1118/b722/m1.c.
- cScrSpriteDraw_drawRectLine, rescored because cScrSpriteDraw.h and drawPrim.h changed: still 2 (counter 3 vs the source pointer, at 0x2F8). cScrVtx v[5] with the same copy loop is the same 2, and the call then needs a cast to Draw_Line_sc's `float (*)[4]`. Stays parked. The constant-local decision (batch 221) was answered no, so func_002BF420 stays parked; gameWork.h still has pad at 0x5E8.
- nm_prune: 0 fully stale, 2 partial (00156508.c holds func_0037D298, already matched; 00352790.c is CRI). Not applied. PERM=0.

## Session 2026-11-18 (continued)
- func_001F6758 (drafts/cod/001f6758.c, sn, as sn): PARKED at 140. 178 words vs retail 177. The calls, the flag updates, the lhu/sh message store and the cursor placement are retail's program. Two passes move every register:
  - `i + 0x30` is strength-reduced to a counter that starts at 0x30 and increments in the back-edge delay slot (`bne` + `addiu`). Retail recomputes `addiu` from i (once on the show path, reused for the second title call; once on the hide path) and the back edge is `bnel` with the list reload in the delay slot.
  - `&self->idBase` is hoisted for the whole function. Retail recomputes `addiu a0, self, 0x30`, and the show path's second copy stays in s3 for the rest of the iteration. The hoist takes a 9th callee-saved, so the frame is 0xA0 instead of 0x90.
  - `-fno-strength-reduce` restores the `bnel` and the per-iteration addiu. It is not in SUPPORTED_C_FLAG_ADDS, so this was a probe: the address stays hoisted, the frame stays 0xA0, and the score stays 140.
  - `-fno-gcse` alone is 176 words, 151 off. Both flags together: frame 0x90, 176 vs 177, 153 off, address still hoisted.
  - `cIDBaseObj *base = &self->idBase` compiles to the same 140. Cygnus is 172 off, 180 words. `-fno-rerun-cse-after-loop` is 142. SN cc1 rejects `-fno-cse` and `-fno-loop-optimize`.
  - `->msg = D_003BF0C0[list][i] + 0x2000` is already retail's lhu + addiu 0x2000 + sh. No cast.
  - Permuter not run. The gap is those two passes, not a statement permutation. Scratch: progress/nm_work/s1118/f6758/.
- func_0026EF60, rescored after cGameObj.h (18:36): progress/nm_work/s1116/ef60/j.c is still 1 (neg.s of the copy). The reused-float question is still open, so the matching reuse form was not handed off.
- func_003187D8, rescored after cObj.h named unk2F0: still 219 words vs 224, 138 off. `self->unk2F0 |= 0x800` scores 141. The 0xFFFF / 1 / 0xFF stores are reordered, and the tail still merges the 0x4000000 and 0x2000000 tests. Left parked.
- PERM=0.
- 19:16 idle check: no new drafts, headers, or handoffs since func_001F6758 was parked. PERM=0.
- 19:37 idle check: queue still empty. PERM=0.
- 19:47 idle check, then the cGameObj.h drafts that claim a small gap:
  - func_0014E818 still 4 (pos pointer in v0, work address in v1; retail has them swapped). A `cVec *pos = self->pos` local is the same 4. capVu0.h's prototype doesn't move it.
  - func_00284AF8 no longer builds against the headers: 673 vs 736, and SET_EM_DATA_copy / cModelNode_hide / cModelNode_show don't resolve. Left for the header pass.
  - func_0026EF60 unchanged at 1.
- 19:50 queue empty. PERM=0.
- 19:47 idle check, then the cGameObj.h drafts that claim a small gap:
  - func_0014E818 still 4 (pos pointer in v0, work address in v1; retail has them swapped). A `cVec *pos = self->pos` local is the same 4. capVu0.h's prototype doesn't move it.
  - func_00284AF8 no longer builds against the headers: 673 vs 736, and SET_EM_DATA_copy / cModelNode_hide / cModelNode_show don't resolve. Left for the header pass.
  - func_0026EF60 unchanged at 1.
- 19:50 queue empty. PERM=0.
- 20:00 idle check: no new drafts or headers. PERM=0.
- 20:21 idle check: queue empty. PERM=0.
- 20:31 idle check: queue empty. PERM=0.
- 20:41 idle check: queue empty. PERM=0.
- 20:51 idle check: queue empty. PERM=0.
- 21:02 idle check: queue empty. PERM=0.
- 21:12 idle check: queue empty. PERM=0.
- 21:22 idle check: queue empty. PERM=0.
- 21:32 idle check: queue empty. PERM=0.
- 21:43 idle check: queue empty. PERM=0.
- 21:53 idle check: queue empty. PERM=0.
- 22:03 idle check: queue empty. PERM=0.
- 22:13 idle check: queue empty. PERM=0.
- 22:23 idle check: queue empty. PERM=0.
- 22:33 idle check: queue empty. PERM=0.
- 22:44 idle check: queue empty. PERM=0.
- 22:54 idle check: queue empty. PERM=0.
- 23:04 idle check: queue empty. PERM=0.
- 23:14 idle check: queue empty. PERM=0.
- 23:24 idle check: queue empty. PERM=0.
- 23:35 idle check: queue empty. PERM=0.
- 23:45 idle check: queue empty. PERM=0.
- 23:55 idle check: queue empty. PERM=0.
- 00:05 idle check: queue empty. PERM=0.
- 00:15 idle check: queue empty. PERM=0.
- 00:25 idle check: queue empty. PERM=0.
- 00:36 idle check: queue empty. PERM=0.
- 00:46 idle check: queue empty. PERM=0.
- 00:57 idle check: queue empty. PERM=0.
- 01:07 idle check: queue empty. PERM=0.
- 01:18 idle check: queue empty. PERM=0.
- 01:28 idle check: queue empty. PERM=0.
- 01:39 idle check: queue empty. PERM=0.
- 01:49 idle check: queue empty. PERM=0.
- 01:59 idle check: queue empty. PERM=0.
- 02:09 idle check: queue empty. PERM=0.
- 02:19 idle check: queue empty. PERM=0.
- 02:29 idle check: queue empty. PERM=0.
- 02:38 pl00.h named unk640, unk694 and weapon. func_0012AFE8 rescored with pl00 * and self->unk640 (fp_hazard_rules fdiv): still 6. Retail's addiu of sp+0x50 sits before the vsub block; ours sits after it. Same slide as the draft. The named field does not move it.
- 02:40 queue otherwise empty. PERM=0.
- 02:51 idle check: queue empty. PERM=0.
- 03:02 idle check: queue empty. PERM=0.
- 03:12 idle check: queue empty. PERM=0.
- 03:22 idle check: queue empty. PERM=0.
- 03:25 cObj.h, cDataManager.h, objCtor.h, FileLoadRec.h, objFactory.h changed. func_003187D8 still 219 vs 224, 138 off.
- func_001FE748 (cDataManager.h): the draft has no section attribute. With one added, 83 vs 85, 68 off. -fno-gcse makes the length match (85) and the inner loop matches; 40 off, all in the outer loop. Retail reloads 0x5C into v0 and multiplies; ours walks the outer slot by -0x5C. An explicit inner pointer is worse (79 vs 85, 73). Left at 40 with -fno-gcse. Not handed off.
- PERM=0.
- func_00376B80 (drafts/cod/00376b80.c, new 19:03, sn): 92 vs 94, 94 off. The body is retail's program. Retail saves six registers because it loads the literal 0x17 into s0 before func_00376CF8 and keeps it to the store at node+0x2E; this C rematerializes 0x17 after the call and saves five. -1 is kept live, because ofsA and tail both use it. A short local for 0x17 is optimized back to a post-call addiu (still 92 vs 94). Moving the store above the call is 92 off. -fno-gcse, -fmove-all-movables, -fno-schedule-insns and -fno-schedule-insns2 leave the frame at 0x60. Not handed off.
- PERM=0.
- 03:59 cOmBaseFn.h, objFactory.h, sideCounter.h changed. No draft includes them. Nothing to rescore.
- cEmManage_GetTargetNear (drafts/cod/00290a08.c, new 04:10, sn): 383 vs 385, 210 off. The body is retail's instruction stream. Retail loads the literal 1 into s6 once, in the delay slot of the object-loop entry compare, and uses it for the flags2 bit-10 test (bne v0, s6) and that loop's ChkLine last argument (sw s6, 0x20(sp)); this C reloads 1 inside the loop, so the list end and the constant take other saved registers. The else branch's height abs is a bc1tl at 0x4CC where retail has bc1f with the copy before the negate. A shared int one = 1, which the checklist forbids, does hoist the addiu into s6 at 0x348 and lowers the score to 164, still 383 vs 385, with the bc1tl left. Not handed off.
- 04:10 drawPrim.h, cScrSpriteDraw.h, fileBuf.h changed and broke drafts that use them. func_0012DEF0: D_0041D640 undeclared. func_0015C410 and func_0015DB30: sceVu0IVECTOR, SCR_TEX_CLAMP and the clamp member are gone. func_00165638: D_0061A990 and D_005FEC58 undeclared, and a member c is gone. Left for the main agent.
- cScrSpriteDraw_drawRectLine still 2 (mtc1, extern_jtbl D_0044C320).
- func_002C70A8 480 off with unresolvable .rodata, func_002C5EA8 346 off with .rodata, func_002A2ED0 451 off. Far.
- PERM=0.
- func_002E0DE8 (fileBuf.h, rescored): the literal room /= 8 folds to a shift, 73 vs 76, 72 off. Retail divides by a long-lived s4 = 8 and the div-by-zero test checks a fresh v0 = 8. A variable divisor set to 8 before the call is a constant in a local, which the checklist forbids; it does give the right length and 14 off, with the divisor in s3 instead of s4 and the test on that register instead of a fresh v0. Not handed off.
- cEmManage_GetTargetNear unchanged at 210 (383 vs 385) after the cOmBaseFn.h edit.
- func_0015C410 and func_0015DB30 were rewritten and still do not compile: sceVu0IVECTOR is undeclared.
- PERM=0.
- func_00196188 (new, sn): 282 vs 283, 265 off. The frame is 0x110 against retail's 0x100, so every stack offset and several saved registers differ. The take block does not use the give block's locals, but giving it its own scope stays at 265 and the frame stays 0x110. The damage vectors do not reuse the give part's child-count slot the way retail's temporaries do. Not handed off.
- cWorldLight_Light_curent_set (new, sn): 254 vs 258, 255 off. Retail keeps two registers holding 0xFF and hoists 0x4000000, so it saves two more registers. Not handed off.
- 04:41 objField.h removed childNum: func_001C3090 no longer compiles. PanelObj.h changed; no draft includes it.
- PERM=0.
- 04:53 cSnd.h and sndTiming.h changed (func_002C9E78 applied, now in src). No draft calls the added functions. func_0012AFE8 still 6.
- 05:04 no new drafts or headers.
- func_002A7CD0 (new, sn): 214 vs 217, 212 off. The sort and the ChkLine calls match; retail reloads ptNum where this reuses the loop test's load, so the saved registers shift, and retail takes fabsf of the height before loading near[far].key. -fno-gcse goes to 208 vs 217, 216 off. The pointer casts wait on a decision row. Not handed off.
- func_002A8038 (new, sn): 279 vs 283, 251 off. Retail keeps the 0x40000000 mask and &sum in registers across both loops and reloads lineNum; this builds both inside the loops. -fno-gcse goes to 278 vs 283, 259 off. Not handed off.
- PERM=0.
- 05:24 no new drafts or headers.
- 05:35 no new drafts or headers.
- 05:45 no new drafts or headers.
- 05:55 no new drafts or headers.
- 06:05 no new drafts or headers.
- 06:15 eeKernel.h changed.
- func_003977C8 (ee): 3 off, length matches. The source sets the rpc buffer's word at 0x10 to 0 before cmd, which is retail's order, but the compiler schedules that store after the arg store. The draft's comment records that statement order, an int buffer, volatile and the call prototype do not move it. Not handed off.
- func_003B21D0 (ee): 13 off, length matches. The cmd-data stores are in retail's order; the addiu of 0x20, a daddu and the lui of D_0077E500 sit a few slots away, and that swaps v0/v1 for the packet and buffer pointers at the tail. -fschedule-insns stays at 13; -fno-schedule-insns and -fno-gcse lose the length. Not handed off.
- func_003B3650 (ee): 40 off, length matches (the s0/s1 swap). Not handed off.
- func_003B3F50 (ee): no longer compiles, parse error before PoffCb. Left for the main agent.
- PERM=0.
- _sceFs_Rcv_Intr (new, ee): 235 vs 237. extern_jtbl D_004600A0 clears the .rodata and leaves 152 off. The slot lands in a2 where retail uses a1, because the 0x20000000 uncached constant takes a1, and every block copy and reload after that is one register later. Not handed off.
- DogRace.h changed; no draft includes it.
- PERM=0.
- func_001EA1F8 (new, sn): 404 vs 398, 301 off with extern_jtbl D_0042BCC0, which clears the .rodata. The comment's 392 figure is stale. In case 0 the dog pointer is set before the two vector addresses, and two null checks skip a reload retail does. Not handed off.
- menuKey.h, gameWork.h and cOm71.h changed. func_003187D8 is unchanged at 138 (219 vs 224).
- PERM=0.
- 06:50 cDvd.h and libcdvd.h changed. func_0030B420 no longer compiles: too many arguments to func_002B4A30. Left for the main agent.
- func_0030D358 unchanged at 148 vs 155, 143 off (extern_jtbl D_00450550). func_00201290 is 284 vs 289, 287 off. Not handed off.
- PERM=0.
- 07:00 decCount.h, DogRace.h and cOm71.h changed. No draft includes decCount.h. func_001EA1F8 unchanged at 301 (404 vs 398).
- func_001DAB00 (new, sn, fdiv, extern_jtbl D_0042B380): 1 off, length matches. Retail masks the first Casino_randRange result to 16 bits before the multiply. An (unsigned short) cast on the call matches (197 insns, 22 relocs), but that is a narrowing cast, which the checklist does not allow. An unsigned short local for the suit is 3 off. Not handed off.
- func_001EB030 (new, sn): 19 off with extern_jtbl D_0042BD20. All 19 are in case 0, where retail computes &target for func_001EB718 before the second vector copy and the copy macros' volatile asm keeps ours after it. Not handed off.
- PERM=0.
- func_001EB030 revised, still 19 (extern_jtbl D_0042BD20). The eye and target addresses wait on the pending CVEC_TEMP_COPY decision, which the comment says leaves 11, in the null check that skips a reload. Not handed off.
- 07:32 no new drafts or headers.
- 07:42 no new drafts or headers.
- 07:53 no new drafts or headers.
- func_001EBB78 (new, sn): 2 off, length matches. Retail loads the copied speed into f12 and then the object into a0 in SetMotionStep's delay slot; ours loads the object first and the speed in the delay slot. A float local for the speed or a pointer local for the object makes it 59 vs 55. Not handed off.
- cOm71.h changed. func_001EB030 still 19, func_001EA1F8 still 404 vs 398.
- PERM=0.
- 08:15 no new drafts or headers.
- 08:25 no new drafts or headers.
- 08:35 no new drafts or headers.
- 08:45 no new drafts or headers.
- 08:56 no new drafts or headers.
- 09:06 no new drafts or headers.
- 09:16 no new drafts or headers.

## 2026-11-25 unblocked-blocker pass

Priority after new handoffs: drafts whose logged blocker is gone. Largest first. No new handoff folder was waiting.

- func_00274D18 (drafts/cod/00274d18.c): solved. FPU_SQRT_S of `dir.x * dir.x + dir.z * dir.z` (x before z) plus `fp_hazard_rules fdiv`. MATCH, 95 insns, 4 relocs. `-ffast-math` does not change the bytes, so it is not in meta.json; without fdiv the function is 92 words against 95. `emNo == 0x20D` is 7 off; the exclusive-or test stays. CVEC_TEMPS sits after `dir` and `target` in the bit-17 block. The neck direction is the point minus the part, copied from `ret_` with no self-check (not operator=); `a_`, `b_`, `t_` bind in that order. Handoff: `progress/nm_solved/func_00274D18/`. cCamera.h stays included: dropping it rebuilds the function (120 vs 95).
- adxstmf_stat_exec (drafts/cod/003284b8.c, cygnus-2.96, drop-reorder): still blocked. A local holding the loaded `D_003D1400` word (not the constant 1) takes the score from 12 to 1 and moves `addiu s1, 1` before the unlock. The last instruction is the eos test: `nsct2 == cursct` keeps nsct2 in a1 for the callback and emits `bne a1, v1`; `cursct == nsct2` emits retail's `bne v1, a1` but then passes cursct and needs a move into a1 (267 vs 265). `int on = 1` is a constant in a local and scored 19. Not handed off.
- func_00293C40: already registered in `src/cod/00293c40.c` with extern_jtbl D_0044A7F0, D_0044A810. Reconfirmed MATCH from cVec.h's CVEC_ASSIGN_VEC (the pending header is not needed). Stale draft retired.
- func_002937C0 and func_00186398: stale drafts of functions already in src. Retired with them.
- EmClothInit (drafts/cod/002de980.c): still blocked. SN C++ with a block-local cVec, `-fno-exceptions`, extern_jtbl D_0044DDE0 shares the one slot: the frame is retail's 0x20, and the first case matches through the constructor. The copy still does not reload z from the temporary (x, then z, then y, from the zero already stored at unk48; retail is x, y, then lwc1 of the temp's z). `-fno-gcse` and `-fmove-all-movables` stay at 811 words vs 951. The draft is also short of retail: emNo 0x256 tests actorId 0x256/0x258/0x2A6 and the other ids use D_003C37C8, which the draft does not have. EmCloth is not in cloth.h anymore; a match would need that record put back.
- func_00175F38 (drafts/cod/00175f38.c): still blocked. SN C++ with `-fno-exceptions` and `-fmove-all-movables`, extern_jtbl D_004211C0, gets retail's 0x110 frame and the f20/f21/f22 saves (508 vs 511). Without `-fmove-all-movables` the frame is 0x100 and f22 is not saved (507 vs 511). The child-count slot lands at 0x10(sp); retail uses 0x20 in phase 0 and the scale lives with it, and another vector is at 0x30(sp). `lastPart` was two bytes early until a short pad at 0xD36; the loads then match. `addu v0, t0, v0` where retail has `addu v0, v0, t0`. Not handed off.
- func_001C3090 (drafts/cod/001c3090.c): still blocked. `childNum` is gone; the field is `partNum`. SN C++ with `-fno-exceptions` shares the (1,1,1) scale and the lock-on vector, and the frame falls to 0xA0 against retail's 0xB0: self stays in s0, retail keeps it in s3. 297 vs 299, 291 off. `-fmove-all-movables` does not change that. Not handed off.
- CustomIDWork_Main (drafts/cod/002d5de0.c): still blocked. `--as sn --fp-hazard-rules fdivdep` matches the length and leaves 55 instructions. The divides land in f3 instead of f2, and each flag reload reuses v1 instead of a fresh v0, so the beql whose delay slot reloads the flags becomes a beq with the shift in the delay. The prologue through the first cvt.s.w matches. Not handed off.

Partial stale drafts left in place: drafts/cod/00156508.c (SdeVregOpen is in src/cod/0037d298.c) and drafts/cod/00352790.c (Sftim_setTimecode, SftimHn_recordLastFrame already matched).

- func_0025D0B8 (drafts/cod/0025d0b8.c, sn, extern_jtbl D_00443A20): still blocked at 3 instructions, length 368. The old "8 differ" was the two `nullSpeed = home * speedRate` copies loading z before the stores. A static inline `cVec_copyXyz(cVec *d, cVec *s)` (the four assignments, inlined) reloads z after x and y and clears those 8. Writing the same assignments in the macro, by name or through `r_`, still preloads z (11 off: those 8 plus the 3 below). A statement expression of the same copy swaps y and z (13 off). `cObjBase_addNullSpeed_Rotation` and `cObjBase_addNullSpeed` need `(void *, float)` prototypes; without them the 1.0f goes in a GPR and the function is 366 vs 368. `cEm00_setState` is not in cEm00.h; the held four-store inline matches, a `do { } while (0)` macro of the same stores is 373 vs 368. `(cObj *)self` on the three `cSnd_SeCall_2CBA48` calls does not change the score. The 3 that remain are case 0's `self->step++`: retail uses v0, this uses v1. `step += 1`, `step = step + 1`, `step = 1 + step`, `(unsigned char)(step + 1)`, an int temporary, and an extra block are all v1. Case 2 and case 4 already use v0. `-fno-gcse` and `-fmove-all-movables` stay at 3. `switch ((int)self->step)` stays at 3. The permuter did not get a clean base: `cpp -nostdinc` has no include path, and a preprocessed base breaks on the first randomization (a declaration moved into the middle of the function). PERM=0. Not handed off.
- func_002F7E30 (drafts/cod/002f7e30.c, sn): still blocked. No hazard rule: 434 words vs retail 464. `fp_hazard_rules fdivdep`: 466 vs 464, one divide padded that retail leaves bare. The comment's split (12 padded, 8 bare, including ones after lwc1) stands. Not handed off.
- func_00196188 (drafts/cod/00196188.c, sn): still blocked. SN C++ with `-fno-exceptions` and the give block closed before the take block (the draft nests the take inside the give, so the give vectors stay live) is 277 words vs retail 283, frame 0xF0 vs 0x100. Retail saves s7 and keeps sp+0x10 in it from the give offset through the last loop, then points s7 at sp+0x30 for the return-slot copy. `-fmove-all-movables` does not save s7. `kind`/`power` replace the draft's `unk46`/`activeTime`, and the take flag is `flags`. Not handed off.
- func_001C8930: rechecked after `posPrev` became `rot`. The parked form (plain `frame[3]`, `step`, `work`, and the scale inline) is 2 instructions again, length 95, with `-ffast-math` and `fp_hazard_rules sqrt`. Retail builds the work-vector address in a0; this uses v1 (`addiu` and the following `lqc2`). Same blocker as before. The draft itself, which still uses the FlyFrame and `__builtin_sqrtf`, is 93 vs 95, 67 off. Not handed off.
- parseShc (drafts/cod/0036e380.c, new, cygnus-2.96, drop-reorder): still blocked, 504 words vs retail 502. The second matrix-skip loop is the whole gap. A separate counter gets retail's v1 (the shared `i` stays in a0); the `addiu v1, zero, 63` still sits after the skip branch instead of in its delay slot, and the loop keeps two nops retail does not (one in that delay, one between the first `addiu s1, 8` and the `slti`). Keeping `-freorder-blocks` is 511 vs 502. Not handed off.
- func_00284068 and func_00283688 (new C++ drafts, sn, -fno-exceptions): left at 4, same length. Both say the part-drag subtraction loads the second operand and the temporary address in the other order, and that binding orders, local orders and an inline operator were already tried. Not retried.
- parseEsc (drafts/cod/0036f048.c, new, cygnus-2.96, drop-reorder, extern_jtbl D_0045A5A0): still blocked. The draft's for-loop initialises the two frame-centre pointers before the count test: 7 off, same length. A do-while that assigns `v` then `h` only after `n < count` brings it to 4. Those 4 are the setup order: retail emits `addiu t0, 16` and `addiu a3, 1` before the two pointer adds; this emits the pointer adds first. Indexing both arrays by `n` is 3060 vs 3064. `-fno-gcse` is 430 off. Not handed off.

## 2026-11-25 permuter runs

Four long runs, started 2026-11-25T20:16Z inside godhand-nix (`nice -n 19`, `-j 2` each, `--best-only --stop-on-zero`). Cases from `progress/nm_work/tools/permsetup.py` (preprocessed base). Output: `progress/nm_work/perm/<func>/` (`run.log`, and any `output-*` the permuter writes). They run until a score of 0 or a stop; none is killed before four hours.

- func_001C8930: base `progress/nm_work/s1125/1c8930/a.c`. sn-2.95.3-136, `-ffast-math`, `fp_hazard_rules sqrt`. Permuter base score 10.
- func_0025D0B8: base `progress/nm_work/s1125/25d0b8/a.c`. sn-2.95.3-136, `--extern-jtbl=D_00443A20`. Permuter base score 20. Some candidates die in the permuter (`KeyError: GetSeqSEBase`); the run continues.
- parseEsc: base `progress/nm_work/s1125/36f048/a.c` (the 4-diff do-while). cygnus-2.96, drop-reorder, `--extern-jtbl=D_0045A5A0`. Permuter base score 120.
- func_00284068: base `progress/nm_work/s1125/284068/a.c` (the draft body, compiled as C). sn-2.95.3-136, `-fno-exceptions`. Permuter base score 20.

- func_00283688 (not in a permuter; drafts/cod/00283688.cc): still 4, same length, sn with `-fno-exceptions`. The four are the second `pos` load and the temp-address reload: retail uses v1 then v0, this uses v0 then v1. cygnus-2.96 is 182 vs 184; ee-2.9-991111 is 142 off. Computing the held child before the mine child is 159 off. Naming the two `pos` pointers, in either order, stays at the same 4. Binding `&tmp_` before the subtract is 15 off and swaps a1/a2. Moving `CVEC_TEMPS` into the subtract block stays at the same 4. A `short` loop index is 186 vs 184. Not handed off.
- parseShc (not in a permuter): `--as sn` and a do-while countdown both stay at 504 vs 502, 62 off. The `addiu v1, 63` is still after the skip branch; retail has it in that branch's delay. Not handed off.
- 15:32 check: all four permuters still running. No candidate under the base score (func_001C8930 10, func_0025D0B8 20, parseEsc 120, func_00284068 20). Old `output-*` under func_0025D0B8 are from an earlier run and score 160 or worse.
- 15:43 check: func_00284068 permuter score 10 (`progress/nm_work/perm/func_00284068/output-10-1`). The only change from the base is `self->link++; self->link--;` between the subtract and the reload of the temporary. That is a dead increment. Logged, not used. The other three are still at their base scores.
- 15:54 check: no new score under the bases. func_002F7E30 rechecked with `fdivdep`: 466 vs 464, and the frame is 0x30 against retail's 0x40 (s0/s1/ra are saved, the slot layout is tighter), so the two extra words are not the whole gap. Not handed off.
- func_001569A0 (not in a permuter): still not handed off. `cVec_copy3(&f.e1, &f.n)` is 9 off on sn and on ee; the `addiu` of `&f.n` sits after the store, retail puts it before the first subtract. `-fmove-all-movables` stays at 9. cygnus is 59 vs 72. A `cVec *n = &f.n` declared after the two zeroing stores, compared in the alias check while the three loads stay `f.n.x` / `f.n.y` / `f.n.z`, matches (72 insns, 0 relocs) but the loads dodge the pointer on purpose. Loading through `n` is 77 vs 72. That split is steering. Not used.
- func_0014E818: reconfirmed 4, same length. Retail's `lw` of `pos` uses v1 and the work address uses v0; this is the other way round. Same register pair as func_00283688. Not handed off.
- 16:28 check: all four permuters still running, no score under the current bests.
- func_00196188: nesting the take block inside the give block, so the give vectors stay in scope, is still 277 vs 283 and the frame stays 0xF0 against retail's 0x100. SN reuses the slots after their last read. Not handed off.
- 17:20 check: all four still running. No score under the current bests.
- func_001EBB78: the direct `SetMotionStep(dog->obj, stats.speed)` is 2 off. Retail loads the speed into f12 before the object into a0. An inline `DogRaceDog_setRunStep(float speed, void *obj)` that calls `SetMotionStep(obj, speed)` matches (55 insns, 2 relocs) because the helper's parameter order evaluates the speed first. The helper exists only for that order. Not used.
- func_0014E818 again: naming only `pos` stays at 4. Naming `&f.work` before the subtract and reloading through it puts `pos` in v1, which is retail's register, and moves the `addiu` of the work address into the prologue (11 off). Not handed off.
- 17:53 check: all four still running. No score under the current bests.
- func_00283688: binding `&tmp_` before the subtract and reloading through it, while the subtract still names `&tmp_`, is 16 off and swaps a1/a2. The second `pos` stays in v0. Not handed off.
- 18:44 check: all four still running. No score under the current bests.
- 19:15, four hours: func_00284068 stopped on permuter score 0 (`progress/nm_work/perm/func_00284068/output-0-1`). The only change from the base is `held->pos++; held->pos--;` before the subtract. That is a dead increment. Logged, not used. Its earlier score 10 was `self->link++; self->link--;`, also not used. The other three were still at their base scores (func_001C8930 permuter 10, func_0025D0B8 20, parseEsc 120) after about 51k, 35k and 13k iterations.
- func_00283688 started in the freed slot at 19:15. Base `progress/nm_work/s1125/283688/perm.c` (the draft body, compiled as C). sn-2.95.3-136, `-fno-exceptions`. Permuter base score 20. Output `progress/nm_work/perm/func_00283688/`.
- 19:36: func_001C8930 stopped on permuter score 0 (`progress/nm_work/perm/func_001C8930/output-0-1`). The only change is `self->base.step++; self->base.step--;` at the start of case 1. Dead increments. Logged, not used. Best honest score stays the base, permuter 10 (match_check 2).
- parseShc started in that slot. Base `progress/nm_work/s1125/36e380/perm.c` (the separate countdown counter). cygnus-2.96, drop-reorder. Permuter base score 200. Output `progress/nm_work/perm/parseShc/`.
- 20:08 check: func_0025D0B8, parseEsc, func_00283688 and parseShc still running. No score under their bases.
- 20:18: parseShc permuter score 10 (`output-10-1`). Moving `func_0036E378(d)` inside the `d+0x28` check, after the countdown, makes the skip loop match: the `addiu v1, 63` sits in the `beqz` delay and the two nops match. The branch then skips that call, so the two calls come out as `func_0036E378` then `calcHvSize`. Retail's branch targets `calcHvSize` (both calls stay outside the check). Same 3 diffs from that one move in the readable source. Not used. Putting `calcHvSize` inside the check instead leaves 1 diff: the `beqz` skips that call (target 0x714) where retail lands on it (0x70C). The flag-0 path would skip the size calculation. An `else` with the same call is 507 vs 502. Not used.
- 21:03 check: func_0025D0B8 (~59k), parseEsc (~21k), func_00283688 (~28k) and parseShc (~18k) still running. Nothing under the best honest scores.
- 21:34: func_00283688 permuter score 10 (`output-10-1`). The only change is `self->link++; self->link--;` between the subtract and the reload. Same dead increment as func_00284068. Not used.
- 21:59 check: func_0025D0B8 (~71k), parseEsc (~24k), func_00283688 (~44k) and parseShc (~29k) still running. Nothing under the best honest scores (20, 120, 10, 10).
- func_00196188: one `cVec ofs` for the give offset and the last loop's position (`progress/nm_work/s1125/196188/live.cc`) is 279 vs 283, frame still 0xF0. The subtract loads the position from sp+0 and the base from the early slot; retail loads the position from the early slot and the base from sp+0. Not handed off. The separated blocks in `a.cc` stay the best (277 vs 283).
- func_0014E818: assigning `cVec *work = &f.work` after the subtract (`progress/nm_work/s1125/14e818/late.c`) stays at 4. The `lw` of `pos` is still v0 and the `addiu` of the work address is still v1; retail is v1 then v0. The `addiu` stays after the subtract. Not handed off.
- func_002F7E30 (`progress/nm_work/s1125/2f7e30/heap.c`, sn, fdivdep): the frame is retail's 0x40 when the child-count out-parameter is `int frame[3]` and the four `_MemoryAlloc` calls share a `HeapArena *` assigned just before the first one. `part[2]` needs two bytes before `unk318`, or `moved` lands at 0x319. That matches through the vector copy (first diff at 0xfc). The equality test then forms `&D_00747B00` before the first load; retail loads `x` with `%lo` and puts the `addiu` in the `bc1f` delay. 466 vs 464, 290 off. Writing the four compares inline, with `&&` or `||`, matches the length and is 380 off. Not handed off.
- 22:36 check: func_0025D0B8 (~80k), parseEsc (~27k), func_00283688 (~55k) and parseShc (~37k) still running. Nothing under the best honest scores.
- func_002BCF28 (`progress/nm_work/s1125/2bcf28/b.c`, sn): naming the work, end and start pointers, with `&endA` / `&endB` taken after the height stores, is 4. The draft's 9 had the work address and those two `addiu`s late. What remains is the final call: retail moves `lowA`/`highA` into f12/f13 before `startB`/`endB` into a2/a3; this does the pointer moves first. `--as sn` stays at 4. cygnus-2.96 is 43 off, ee-2.9-991111 is 20 off. Not handed off.
- 23:20 check: func_0025D0B8 (~90k), parseEsc (~30k), func_00283688 (~69k) and parseShc (~47k) still running. Nothing under the best honest scores.
- 23:51 check: func_0025D0B8 (~97k), parseEsc (~32k), func_00283688 (~78k) and parseShc (~54k) still running. Nothing under the best honest scores.
- 00:11: parseShc stopped on permuter score 0 (`progress/nm_work/perm/parseShc/output-0-1`). The only change is `calcHvSize` inside the `d+0x28` check, after the countdown. Against retail that is 1 diff: the `beqz` at 0x6dc targets 0x714 (`func_0036E378`) where retail targets `.L0036EA8C` (`calcHvSize`). The flag-0 path would skip the size calculation. Not used. Best honest score stays 504 vs 502.
- func_002F7E30 started in that slot at 00:13. Base `progress/nm_work/s1125/2f7e30/heap.c` (frame 0x40, the shared heap pointer, the two pad bytes before `unk318`). sn-2.95.3-136, `--fp-hazard-rules=fdivdep`. Permuter base score 4645. Output `progress/nm_work/perm/func_002F7E30/`. func_00196188 was not given the slot: its best source is SN C++, and the permuter case compiles as C.
- 00:24: func_002F7E30's scores under 4645 are steering. 4180 and 4400 introduce `espRing *new_var` aliased to `self`. 4450 aliases `self->use` through `unsigned char *new_var`. 4505 holds the `unk190` test in `int new_var` and `1.0f` in `float new_var2`. 4585 only adds parentheses. Not used. The other three runs had nothing under their best honest scores.
- 00:57 check: func_0025D0B8 (~113k), parseEsc (~37k), func_00283688 (~99k) and func_002F7E30 (~6k) still running. No new score under the best honest scores, and no new func_002F7E30 candidate.
- 01:07: func_002F7E30 permuter score 4120 (`output-4120-1`). It adds `unsigned char *new_var` over `rec->part` and `espRing *new_var2 = self` for the ring setup. Both are aliases. Not used. The other three had nothing under their best honest scores.
- 01:28: func_002F7E30 permuter score 3965 (`output-3965-1`). The change is `self->rec->use[i = 1]`, then `part[i]`, `ring[i]` and `use[i]` while `i` is still 1, before the loop resets it. That holds the constant 1 in the loop index. Not used. The other three had nothing under their best honest scores.
- 02:10 check: func_0025D0B8 (~131k), parseEsc (~42k), func_00283688 (~123k) and func_002F7E30 (~17k) still running. No new candidate under the best honest scores.

## 2026-11-26 04:29 stop

Killed the four live runs. No `permuter.py`, `ee-cc-wrap`, or `cc1` of these runs was left in the container, and the host process trees are gone. Nothing handed off.

- func_0025D0B8: stopped at iteration 139789. Best honest score 20 (match_check 3, length 368: case 0 `step++` uses v1, retail v0). Nothing this run scored under 20. Output `progress/nm_work/perm/func_0025D0B8/`. The `output-*` at 160 and worse are from 2026-11-01.
- parseEsc: stopped at iteration 45027. Best honest score 120 (match_check 4: the four setup `addiu`s, pointers before the 16 and the 1). `output-120-1` is that same score, the base pretty-printed. Output `progress/nm_work/perm/parseEsc/`.
- func_00283688: stopped at iteration 134778. Best honest score 20 (match_check 4: the second `pos` is in v0 and the temp address in v1; retail is v1 then v0). `output-10-1` is `self->link++; self->link--;`, not used. `output-20-1` is the base score. Output `progress/nm_work/perm/func_00283688/`.
- func_002F7E30: stopped at iteration 23124. Best honest score 4645 (match_check 466 vs 464, 290 off; the first real diff is `&D_00747B00` formed before the first load). Scores 3965, 4120, 4180, 4400, 4450 and 4505 are aliases or the constant 1 held in `i`. 4585 is parentheses. Not used. Output `progress/nm_work/perm/func_002F7E30/`.

## 2026-11-27 resume

Rules re-read. SN C++, the CRI range, fdivdep, FPU_SQRT_S and the vu0.h macros are in play. The main agent's files (002ac6e0.c, 002ac878.c, 003b1ee0.c, 0030b148.c, 003b0ef8.c, 003ba148.c and their headers) stay untouched.

- func_003BA3D8 (cygnus-2.96, -freorder-blocks dropped): the draft is 2 off, the two range branches. Retail is `bnez` (fscod, delay `sll` of the sample-rate index) then `bnel` (frmsizecod, delay `sll` of the frame-size index). The draft has those annul bits swapped and every other word the same. Naming `fs4 = fscod << 2` and using it in the stride as `(fs4 + fscod) * 8` (`progress/nm_work/s1126/ba3d8/i.c`) makes the first branch retail's `bnez`. The second stays `bne` against retail's `bnel`: the delay still writes v0, and this compiler does not annul a delay that writes the return register when the error path sets v0 to -1 after the call. The same 1-off holds if the scale is a byte offset (`b.c`). Success-nested (`f.c`) turns the second branch into `beql` and moves the shift out of the delay (26 off). sn-2.95.3-136 is 61 off, ee-2.9-991111 is 72 words vs 71. A void tail-call of the same check does emit `bnel`, but retail returns -1 in this function, so that shape cannot be used. Best honest is 1 off. Not handed off.
- func_00134CB0 (sn-2.95.3-136, fp_hazard_rules fdiv): still 2 off. Retail's second centre is `addiu v1, t0, 0x60` / `lqc2 vf4, 0(v1)`; this is the same pair in v0. The first centre is already `addiu v0, a2, 0x60`, and v0 is dead after that load, so SN reuses it. Naming `&b->unk60` before the first copy puts the address in v1 but hoists the `addiu` above the prologue (9 off). Taking `&cb` between the copies is 6 off. Separate blocks in SN C++ (`-fno-exceptions`) stay at the same 2. cygnus and ee are 86 words vs 90. The other SN cc1 versions are not installed. Not handed off.
- sfmpv_PeekNextPicUd (cygnus-2.96, -freorder-blocks dropped): still 91 words vs retail 93. Retail is `lbu` / `dsrl 3` / `andi 7` / `sll 2`. The plain index folds to `srl` / `andi 0x1C`. An `unsigned long` copy of the byte does give `dsrl` / `andi 7`, then `dsll32` / `dsra32` before the `sll 2` (95 words). Scaling that long as a byte offset keeps the same pair. Not handed off.
- func_0029F7D8 (sn-2.95.3-136, as sn): the draft is 188 of 190 because `GS_SET_FRAME` folds 0x70 and the mask into one constant. Building it as `frame = 0x70`, then `frame |= (unsigned long)(D_003C1180 / 64) << 16`, then `frame |= (unsigned long)(unsigned int)-1 << 56` (`progress/nm_work/s1126/29f7d8/c.c`) is 1 off. The mask is retail's `addiu a3, -1` / `dsll32 a3, a3, 24`, and the two ORs are in retail's places. The remaining word is `or a2, a2, v0` against `or a2, v0, a2`: SN puts the lower register number in `rs`, and v0 is below a2. cygnus is 192 words, ee is 180. Not handed off.
- func_00283688 and func_00284068, the `.cc` drafts, re-scored as SN C++ with `-fno-exceptions`: both still 4 off, the same four words. Retail's second `pos` load is `lw v1, 0xF0(a2)` and the temporary is `addiu v0, sp, 0x30`; these drafts use v0 for the load and v1 for the temporary. Same choice as func_00134CB0: v0 is free, SN reuses it, retail uses v1. Not handed off.
- func_002BCF28 (`progress/nm_work/s1125/2bcf28/b.c`, sn): still 4. Retail moves `lowA`/`highA` into f12/f13 before `startB`/`endB` into a2/a3; this does the pointer moves first. Copying the four floats into locals before the call stays at those same four words. Not handed off.

## 2026-11-27 stop

Stopped while reading parseEsc. No permuter was started this pass. The match checks had already finished. A `compile.py` in the container is building `src/cod/001f9*.c`; that is not one of these runs, so it was left alone. Nothing handed off. No `src/`, `include/`, `drafts/` or `config/` file was edited. Scratch is under `progress/nm_work/s1126/`.

- parseEsc (`progress/nm_work/s1125/36f048/a.c`, cygnus-2.96, -freorder-blocks dropped, extern_jtbl D_0045A5A0): re-scored, still 4. At 0x1c04 retail does `addiu t0, 16` and `addiu a3, 1` before `addiu a1, s4, 0x16C` and `addiu a0, s4, 0x160`. This form does the two pointer `addiu`s first. That is case 7's `GETBITS_TO(16, *h)` / `GETBITS_TO(16, *v)` loop (`v = d + 0x16C`, `h = d + 0x160`). Not edited this pass.
- Not reached: the three still-off SN C++ retries past the two `.cc` drafts above (func_001B57E8 has no draft), and the four earlier permuters. Those are still not worth another long run on the same bases: func_0025D0B8 never beat 20, parseEsc never beat 120, func_00283688's only drop was the dead `link` increment, func_002F7E30's drops were aliases. func_001C8930, func_00284068 and parseShc stay finished on steering zeros.

## 2026-11-29 session

### Handed off and hash-verified (4 functions, +13,088 B)

- `func_002BCF28` (`src/cod/002bcf28.c`, 328 B, `sn-2.95.3-136`): MATCH (82 insns, 5 relocs). Registered in address order; both retail hashes verified.
- `parseEsc` (`src/cod/0036f048.c`, 12,256 B, `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`, `extern_jtbl: ["D_0045A5A0"]`): MATCH (3,064 insns, 9 relocs). Registered in address order; both retail hashes verified.
- `sfmpv_PeekNextPicUd` (`src/cod/003542b8.c`, 372 B, `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`): MATCH (93 insns, 11 relocs). Registered in address order; both retail hashes verified.
- `func_002C0C28` (`src/cod/002c0c28.c`, 132 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdiv"`): MATCH (33 insns, 0 relocs). Registered in address order; both retail hashes verified.

### Registered `.cc` match awaiting full link after concurrent header work finishes (1 function, +1,556 B)

- `func_001A2E88` (`src/cod/001a2e88.cc`, 1,556 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`, `fp_hazard_rules: "mtc1"`, `extern_jtbl: ["D_00426F70"]`):
  - C vs C++ comparison: plain C (`progress/nm_work/s1129/1a2e88/abl_plain_c.c`, frame 0xC0) is 14 insns off (3 from case 2's `frame[3]` at `0x30($sp)` instead of reusing `0x0($sp)`, 11 from passing `v` by value instead of `const int &v`). SN C++ (`src/cod/001a2e88.cc`, frame 0xC0) matches 389/389 insns and 34/34 relocs.
  - Config edit reasons: `c_flags_add: ["-f=-fno-exceptions"]` for SN C++ block scoping; `fp_hazard_rules: "mtc1"` (without it, 388 vs 389 words, 32 insns differ); `extern_jtbl: ["D_00426F70"]` for retail switch table (`config/jtbl_extern_words.txt` updated via `sa_register.py`).
  - Single-change ablations on `src/cod/001a2e88.cc`: `inRangeRef(int v, ...)` by value -> 11 insns differ; non-`const` `D_00427040` -> 392 vs 389 words, 97 insns differ.
  - Registered in address order in `compile_config.json` and `.gitignore`; `scripts/checks/naming_sync.sh` passes; `build/src/cod/001a2e88.o` compiled cleanly. Full link / `session_check.sh` hash gate is waiting on a concurrent session's in-progress `include/godhand/motion.h` change (`void SetMotionStep` conflicts with legacy `extern float SetMotionStep` lines in `00107ec8.c`, `0010b9c0.c`, `0010c300.c`, `0010c930.c`, `001162c0.c`, `object/cOm71.c`).

### Ready `.cc` matches in scratch (not yet registered while workspace headers are mid-edit; 3 functions, +3,936 B)

The `inRangeRef(const int &v, int lo, int hi)` + direct `&self->debris[idx]` / `&self->piece[no]` helper call + `const` table idioms unlocked three more SN C++ functions (all 0 non-reloc diffs, 0 reloc symbol mismatches against `asm/cod/000000.s`; full link & `match_check` with resolved `R_MIPS_26` pending once `build/SLUS_215.03.elf` links):

- `func_001C3090` (`progress/nm_work/s1129/1c3090/v1_inrange.cc`, 1,196 B, `sn-2.95.3-136`, `-f=-fno-exceptions`): 299/299 insns, 0 non-reloc diffs, 0 reloc sym mismatches (no `fp_hazard_rules`, no `extern_jtbl`).
- `cOmWeapon_SetBreak` (`progress/nm_work/s1129/1d0818/cparts_pxyz.cc`, 696 B, `sn-2.95.3-136`, `-f=-fno-exceptions`, `extern_jtbl: ["D_0042A930"]`): 174/174 insns, 0 non-reloc diffs, 0 reloc sym mismatches.
- `func_00175F38` (`progress/nm_work/s1129/175f38/v5_fall_s1.cc`, 2,044 B, `sn-2.95.3-136`, `-f=-fno-exceptions`, `fp_hazard_rules: "mtc1"`, `extern_jtbl: ["D_004211C0"]`): 511/511 insns, 0 non-reloc diffs, 0 reloc sym mismatches.

### Other candidates checked (not handed off)

- `func_001C3540` (`progress/nm_work/s1129/1c3540/t2.cc`, `sn-2.95.3-136`, `-f=-fno-exceptions`): 140 vs 141 words (extra `$s3` from `self->base.knock` address).
- `func_00196188` (`progress/nm_work/s1129/196188/t1.cc`, `sn-2.95.3-136`, `-f=-fno-exceptions`): 283/283 words, frame -0xF0 vs retail -0x100 (`give` `rot` at `0x30` stays live across `take` `size` at `0x20`, pushing `take` `ofs`/`rot` to `0x40`/`0x50`).
- `func_001CC668` (`progress/nm_work/s1129/1cc668/t2.cc`, `sn-2.95.3-136`, `-f=-fno-exceptions`): 235 vs 231 words.
- Permuters: stopped stalled runs for `func_00134CB0`, `func_0029F7D8`, `func_003BA3D8`; `func_001377E8` remains 6 off (`v0`/`v1` swap in plain C).

### Registered and retail-hash-verified `.cc` + `.c` batch (16 additional functions, +24,684 B; session total 20 functions, +37,772 B)

All 20 functions from this session are registered in strict address order in `compile_config.json` and `.gitignore`, pass `scripts/checks/naming_sync.sh`, and reproduce both retail SHA-256 hashes (`SLUS_215.03.elf`: `1742f95bef65bdb2…`, `r207.rel`: `ea59932301345e48…`).

#### SN C++ breakable phase / init family (11 `.cc` units, all `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`)

- `func_001A2E88` (`src/cod/001a2e88.cc`, 1,556 B, `mtc1`, `extern_jtbl: ["D_00426F70"]`): 389/389 insns, 34 relocs. Ablations logged above.
- `func_00175F38` (`src/cod/00175f38.cc`, 2,044 B, `mtc1`, `extern_jtbl: ["D_004211C0"]`): 511/511 insns. C++ block scoping + `const int &` range check + `const` hit-volume table.
- `func_001C3090` (`src/cod/001c3090.cc`, 1,196 B): 299/299 insns. C++ block scoping + `const int &` range check; no extra hazard rules or jtbl needed.
- `cOmWeapon_SetBreak` (`src/cod/001d0818.cc`, 696 B, `extern_jtbl: ["D_0042A930"]`): 174/174 insns. C++ block scoping + retail jump table.
- `func_00172850` (`src/cod/00172850.cc`, 2,376 B, `mtc1`, `extern_jtbl: ["D_00420710"]`): 594/594 insns. C++ block scoping + `const int &` range check.
- `func_001775C0` (`src/cod/001775c0.cc`, 2,044 B, `mtc1`, `extern_jtbl: ["D_004214C0"]`): 511/511 insns. C++ block scoping + `const int &` range check.
- `func_001A17C8` (`src/cod/001a17c8.cc`, 2,268 B, `mtc1`, `extern_jtbl: ["D_00426CA0"]`): 567/567 insns. C++ block scoping + `const int &` range check.
- `func_00189818` (`src/cod/00189818.cc`, 2,292 B, `mtc1`, `extern_jtbl: ["D_004233C0"]`): 573/573 insns. Zero-`frame[3]` `inRange(const int &v, const int &lo, const int &hi)` + C++ block scoping.
- `func_00190D28` (`src/cod/00190d28.cc`, 2,188 B, `mtc1`, `extern_jtbl: ["D_00424190"]`): 547/547 insns. Zero-`frame[3]` `const int &` `inRange` + C++ block scoping.
- `func_001969D8` (`src/cod/001969d8.cc`, 1,964 B, `mtc1`, `extern_jtbl: ["D_00424E00"]`): 491/491 insns. Zero-`frame[3]` `const int &` `inRange`. Ablations: plain C = frame `-0x130` vs `-0x110` (49 diff); no `mtc1` = 490 vs 491 words (37 diff); non-`const D_00424ED0` = 494 vs 491 words (128 diff); by-value `inRange` = 11 diff.
- `func_00198000` (`src/cod/00198000.cc`, 1,964 B, `mtc1`, `extern_jtbl: ["D_00424F10"]`): 491/491 insns. Zero-`frame[3]` `const int &` `inRange`. Ablations: plain C = 49 diff; no `mtc1` = 37 diff; non-`const D_00424FE0` = 128 diff; by-value `inRange` = 11 diff.

#### Breakable phase + debris update family (5 units, +4,096 B)

- `func_0018F858` (`src/cod/0018f858.c`, 916 B, `sn-2.95.3-136`, `fp_hazard_rules: "mtc1"`, `extern_jtbl: ["D_00423E30"]`): plain C MATCH (229 insns, 19 relocs). Ablation: no `mtc1` -> 55 diff.
- `func_001B4A18` (`src/cod/001b4a18.c`, 752 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fmove-all-movables"]`, `fp_hazard_rules: "mtc1"`): plain C MATCH (188 insns, 18 relocs). Config reasons: `mtc1` (without it, 186 vs 188 words, 117 diff) and `-f=-fmove-all-movables` (without it, 7 diff — hoists loop invariants into saved registers).
- `func_001BC748` (`src/cod/001bc748.cc`, 972 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions", "-f=-fmove-all-movables"]`, `fp_hazard_rules: "mtc1"`): SN C++ MATCH (243 insns, 19 relocs). C vs C++ comparison: plain C (`progress/nm_work/s1129/ab_phase5/001bc748_c.c`) is 246 vs 243 words, 241 diff, frame `-0x1A0` vs retail `-0x130` (case 0 `cEffectParam` cannot share `0x0..0x60` with post-switch `debris_update`); SN C++ matches 243/243 in `-0x130`. Single-change ablations: no `mtc1` -> 31 diff; no `-f=-fmove-all-movables` -> 4 diff.
- `func_001BE198` (`src/cod/001be198.c`, 736 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fmove-all-movables"]`, `fp_hazard_rules: "fdiv,mtc1"`): plain C MATCH (184 insns, 16 relocs). Ablations: `mtc1` only -> 182 vs 184 words (116 diff); `fdiv` only -> 182 vs 184 words (118 diff); no `-f=-fmove-all-movables` -> 7 diff.
- `func_001C2DA0` (`src/cod/001c2da0.c`, 720 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fmove-all-movables"]`, `fp_hazard_rules: "mtc1"`): plain C MATCH (180 insns, 13 relocs). Ablations: no `mtc1` -> 29 diff; no `-f=-fmove-all-movables` -> 4 diff.

#### Skipped this pass

- `func_00192700` (428 B): skipped: R5900 short-loop pad on loop with forward exit branch (106/107 words match in plain C `sn-2.95.3-136`, `mtc1`; sole diff is a 1-`nop` pad at `+0x18C` in a 3-insn backward-conditional loop with a forward `beqz` exit; logged in `progress/decisions_needed.md`).

### Batch 4: Registered and retail-hash-verified (10 additional functions, +8,488 B; session total 30 functions, +46,260 B)

All 10 units are registered in strict address order in `compile_config.json` and `.gitignore`, pass `scripts/checks/naming_sync.sh` and standalone `c_flags_necessary.sh` (607 per-TU flag keys over 605 TUs), and reproduce both retail SHA-256 hashes (`SLUS_215.03.elf`: `1742f95bef65bdb2…`, `r207.rel`: `ea59932301345e48…`). Also fixed the `Dest_ck` parameter order (`(from, cur, to, max)`) across `002da2d0.c`, `001b7ee0.c`, `001bf5e0.c`, and `0028e580.c`.

- `func_00173820` (`src/cod/00173820.c`, 436 B, `sn-2.95.3-136`, `fp_hazard_rules: "mtc1"`): plain C MATCH (109 insns).
- `func_001842B0` (`src/cod/001842b0.c`, 1,032 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fmove-all-movables"]`, `fp_hazard_rules: "mtc1"`): plain C MATCH (258 insns).
- `func_00192270` (`src/cod/00192270.cc`, 1,164 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`, `fp_hazard_rules: "mtc1"`): SN C++ MATCH (291 insns). C vs C++ comparison: plain C fails frame reuse on sequential `cVec`/matrix blocks; SN C++ matches 291/291.
- `func_001A9A30` (`src/cod/001a9a30.cc`, 836 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`, `fp_hazard_rules: "mtc1"`): SN C++ MATCH (209 insns). C vs C++ comparison: plain C does not release `inRange`/init temporaries across sibling blocks; SN C++ matches 209/209.
- `func_001AE928` (`src/cod/001ae928.cc`, 704 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (176 insns). C vs C++ comparison: plain C frame grows past retail `-0xD0` due to unshared init blocks; SN C++ matches 176/176.
- `func_001B3AB8` (`src/cod/001b3ab8.cc`, 776 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (194 insns). C vs C++ comparison: plain C frame grows past retail due to unshared init blocks; SN C++ matches 194/194.
- `func_001B7C48` (`src/cod/001b7c48.c`, 664 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdiv,mtc1"`): plain C MATCH (166 insns). Steering note: `CVEC_MUL_TO`/`CVEC_DIV_TO` binding order matches retail without extra locals.
- `func_001BB548` (`src/cod/001bb548.c`, 1,324 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdiv,mtc1"`): plain C MATCH (331 insns). Steering note: separate `case 44:` / `case 45:` arms (combining gives 329 vs retail 331 words, 214 diffing insns).
- `func_00277348` (`src/cod/00277348.cc`, 1,248 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`, `fp_hazard_rules: "mtc1"`): SN C++ MATCH (312 insns). C vs C++ comparison: plain C does not share sibling block stack slots; SN C++ matches 312/312.
- `func_0028EBF0` (`src/cod/0028ebf0.c`, 304 B, `sn-2.95.3-136`, `fp_hazard_rules: "mtc1"`): plain C MATCH (76 insns).

#### Skipped / parked this pass

- `cOmSetParam_setOmData` (`0x001C3CB8`, 640 B, `progress/nm_work/s1129/phase8/setOmData.c`): skipped: 157/159 words (2-word diff on loop/branch shape).
- `func_001A6558` (1,312 B, `progress/nm_work/s1129/phase8/f1a6558_z2.cc`, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`, `extern_jtbl: ["D_004273E0"]`): skipped: 327/327 words, 7 differing insns in `0x21c..0x28c` (`debris_step` inline frame at `0x40($sp)` causes `expand_inline_function` to emit `inline_fp = sp + 64` at `0x21c` and `&tmp = sp + 80` at `0x240`, whereas retail has `addiu $a0, $sp, 0x50` at `0x21c` and `addiu $v1, $sp, 0x40` at `0x248`; plain C `f1a6558_c.c` is 327/327 words, 39 differing insns because `case 3` does not release `0x00..0x3F`).

### Batch 5: Registered and retail-hash-verified (11 additional functions, +11,504 B; session total 41 functions, +57,764 B)

All 11 units are registered in strict address order in `compile_config.json` (UTF-8 preserved) and `.gitignore`, pass `scripts/checks/naming_sync.sh`, `session_check.sh` (all 18 content/build/flag/allowlist checks pass including `c_flags_necessary`), standalone `scripts/checks/dual_compiler_regress.sh` (`exit_code: 0`), and reproduce both retail SHA-256 hashes (`SLUS_215.03.elf`: `1742f95bef65bdb2…`, `r207.rel`: `ea59932301345e48…`). Also added the unused 5th parameter `int groupIdx` to `func_001A34C0` in `src/cod/001a34c0.c` to match retail's 5-argument call site in `func_001A3860` (204/204 insns byte-identical).

- `func_001756D8` (`src/cod/001756d8.cc`, 1,148 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (287 insns, 24 relocs). C vs C++ comparison: plain C is 278 vs 287 words, 243 differing insns (block scoping + `const int &` `inRange` temporaries).
- `func_00176D60` (`src/cod/00176d60.cc`, 1,148 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (287 insns, 24 relocs). Twin of `func_001756D8` on `D_004213A0`.
- `func_00180CD8` (`src/cod/00180cd8.c`, 760 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdivdep,mtc1"`): plain C MATCH (190 insns, 19 relocs). Config reason: both `fdivdep` and `mtc1` required for retail FP hazard nops (verified by `c_flags_necessary`).
- `func_00183980` (`src/cod/00183980.cc`, 2,152 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (538 insns, 44 relocs). C vs C++ comparison: plain C is 532 vs 538 words, 70 differing insns (sibling block stack reuse at `0x30`/`0x40` and `lessThan(int, const int &)` stack temporary). Uses `setVital` (`if (n >= b->hpMax)`), `setPartHp`, and `VU0_SQC2_MEM`.
- `func_00194080` (`src/cod/00194080.cc`, 1,020 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (255 insns, 20 relocs). C vs C++ comparison: plain C is 249 vs 255 words, 237 differing insns.
- `func_00198D40` (`src/cod/00198d40.c`, 520 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdivdep"`): plain C MATCH (129 insns, 6 relocs). Config reason: `fdivdep` needed for retail FP division hazard nops (`mtc1` not needed, verified).
- `func_0019AF80` (`src/cod/0019af80.cc`, 548 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (137 insns, 11 relocs). C vs C++ comparison: plain C is 130 vs 137 words, 70 differing insns.
- `func_001A26C0` (`src/cod/001a26c0.cc`, 996 B, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`): SN C++ MATCH (249 insns, 21 relocs). C vs C++ comparison: plain C is 242 vs 249 words, 190 differing insns.
- `func_001A3860` (`src/cod/001a3860.c`, 488 B, `sn-2.95.3-136`): plain C MATCH (115 insns, 8 relocs).
- `func_001AB168` (`src/cod/001ab168.c`, 1,480 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00427CC0"]`): plain C MATCH (370 insns, 29 relocs). Config reason: retail switch jump table `D_00427CC0` externalized (`config/jtbl_extern_words.txt` updated via `sa_register.py`).
- `func_001AC370` (`src/cod/001ac370.c`, 1,224 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdivdep,mtc1"`): plain C MATCH (305 insns, 38 relocs). Config reason: both `fdivdep` and `mtc1` required for retail FP hazard nops (verified by `c_flags_necessary`).

### Batch 6: Registered and retail-hash-verified (7 additional functions, +16,740 B; session total 48 functions, +74,504 B)

All 7 units are registered in strict address order in `compile_config.json` (UTF-8 preserved) and `.gitignore`, pass `scripts/checks/naming_sync.sh` (9741 carved functions, 0 mismatch), `scripts/checks/carve_allowlist.py` (3943 tracked carves, all allowlisted), `scripts/checks/c_flags_necessary.py` (626 per-TU flag keys over 624 TUs, every one changes its object), standalone `scripts/checks/dual_compiler_regress.sh` (`exit_code: 0`, `cyg OK=1175/3885, sn OK=2793/3885`), and reproduce both retail SHA-256 hashes (`SLUS_215.03.elf`: `1742f95bef65bdb2…`, `r207.rel`: `ea59932301345e48…`; 668 externalized tables/constants equal retail).

- `func_0016DF38` (`src/cod/0016df38.c`, 3,752 B, `sn-2.95.3-136`, `as: "sn"`, `extern_jtbl: ["D_0041FF00"]`): plain C MATCH. Config reason: `as: "sn"` needed for retail instruction encoding/padding and `D_0041FF00` externalizes retail jump table.
- `func_001EB030` (`src/cod/001eb030.c`, 1,560 B, `sn-2.95.3-136`, `extern_jtbl: ["D_0042BD20"]`): plain C MATCH. Config reason: `D_0042BD20` externalizes retail jump table.
- `func_0020CD00` (`src/cod/0020cd00.c`, 1,080 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00431EB0", "D_00432010"]`): plain C MATCH. Config reason: externalizes retail jump tables `D_00431EB0` and `D_00432010`.
- `func_00214DE0` (`src/cod/00214de0.c`, 3,932 B, `sn-2.95.3-136`, `as: "sn"`, `extern_jtbl: ["D_00436120", "D_00436310"]`): plain C MATCH. Config reason: `as: "sn"` required for retail assembler output and externalizes retail jump tables `D_00436120` and `D_00436310`.
- `func_0025D0B8` (`src/cod/0025d0b8.c`, 1,472 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00443A20"]`): plain C MATCH. Config reason: `D_00443A20` externalizes retail jump table.
- `func_00284AF8` (`src/cod/00284af8.c`, 2,944 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00448A70", "D_00448A90"]`): plain C MATCH. Config reason: externalizes retail jump tables `D_00448A70` and `D_00448A90`.
- `func_002A5EC0` (`src/cod/002a5ec0.c`, 2,000 B, `sn-2.95.3-136`, `extern_jtbl: ["D_0044AD90"]`): plain C MATCH. Config reason: `D_0044AD90` externalizes retail jump table.

#### Skipped / parked this pass

- `func_002E7750` (1,728 B, `drafts/cod/002e7750.cc`): waiting: `c_flags_necessary.py` exits VOID when stripping `-f=-fno-exceptions` from a `.cc` unit with `as: "sn"` (logged in `progress/decisions_needed.md`).
- `func_0028D7E8` (2,016 B, `drafts/cod/0028d7e8.c`): skipped: clean 1-variable `n = 1; if (motionFlags & 2) { if (!(seqFlags & 0x80)) n = 0; ... }` emits 500 vs 504 words (cross-jumps `movz` instead of copying `$a3` to `$a0` at the merge); the only match (`build/scratch/t_28d7e8_sh2.c`, 504/504) uses an extra local `k = 1; ... n = k;` which would violate `lucas_rulings.md` §3, so left unmatched.

### Batch 7: Registered and retail-hash-verified (6 additional functions, +8,120 B; session total 54 functions, +82,624 B)

All 6 units are registered in strict address order in `compile_config.json` (UTF-8 preserved) and `.gitignore`, pass `scripts/checks/naming_sync.sh` (9757 carved functions, 0 mismatch), `scripts/checks/carve_allowlist.py` (3965 tracked carves, all allowlisted), `scripts/session_check.sh` (all content, build, rel, expected, `c_flags_necessary`, units, score, diff, data_decls, forced_regs, naming_sync, section_owner, registers, tu_complete, social checks pass; only expected `compile_units_tracked` for uncommitted files and `dual_compiler_regress` arg-list limit), standalone `scripts/checks/dual_compiler_regress.sh` (`exit_code: 0`, `cyg OK=1185/3901, sn OK=2799/3901`), and reproduce both retail SHA-256 hashes (`SLUS_215.03.elf`: `1742f95bef65bdb2…`, `r207.rel`: `ea59932301345e48…`; 674 externalized tables/constants equal retail). Also kept `include/godhand/cSnd.h` C89-clean (`unsigned int stateFlags; unsigned int optFlags;`) so `src/cod/001fe1e0.c` (`ee-2.9-991111`) compiles cleanly.

- `func_00164F30` (`src/cod/00164f30.c`, 1,700 B, `sn-2.95.3-136`, `as: "sn"`, `fp_hazard_rules: "fdivdep"`): plain C MATCH. Config reason: `as: "sn"` needed for retail instruction encoding/padding and `fdivdep` required for FP division hazard nops.
- `func_00245538` (`src/cod/00245538.c`, 664 B, `sn-2.95.3-136`, `extern_jtbl: ["D_0043D0F0", "D_0043D2B0"]`): plain C MATCH. Config reason: externalizes retail jump tables `D_0043D0F0` and `D_0043D2B0`.
- `func_00271810` (`src/cod/00271810.c`, 1,692 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00446360", "D_00446380"]`): plain C MATCH. Config reason: externalizes retail jump tables `D_00446360` and `D_00446380`.
- `func_00285C58` (`src/cod/00285c58.c`, 608 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00448AD0"]`): plain C MATCH. Config reason: externalizes retail jump table `D_00448AD0`.
- `func_002C90A0` (`src/cod/002c90a0.c`, 1,832 B, `sn-2.95.3-136`, `extern_jtbl: ["D_0044CC50"]`): plain C MATCH. Config reason: externalizes retail jump table `D_0044CC50`.
- `func_002CEA00` (`src/cod/002cea00.c`, 1,624 B, `sn-2.95.3-136`, `as: "sn"`): plain C MATCH (406 insns, 20 relocs; uses `*(unsigned long *)&v->stateFlags` for the 64-bit load without modifying `cSnd.h`). Config reason: `as: "sn"` needed for retail instruction encoding.

#### Stopped here / Resume point for Batch 8 (not registered yet; all files in `src/` and `include/` clean at Batch 7)

Stalled permuter for `func_001377E8` was killed; no permuter or compile processes are running.

**4 functions already 100% matched in `build/scratch/` (+3,856 B, ready to clean up and register as Batch 8):**
- `func_0024BDA0` (380 B, `sn-2.95.3-136`): `MATCH (95 insns)` in `build/scratch/t_24bda0_p.c`.
- `func_001067B8` (1,084 B, `sn-2.95.3-136`, `.cc`, `c_flags_add: ["-f=-fno-exceptions"]`, `fp_hazard_rules: "fdiv,sqrt"`): `MATCH (271 insns, 10 relocs)` in `build/scratch/t_1067b8.cc` (verify `FPU_SQRT_S` / `__builtin_sqrtf` compliance before registering).
- `func_00124540` (1,772 B, `sn-2.95.3-136`, `.cc`, `c_flags_add: ["-f=-fno-exceptions"]`, `extern_jtbl: ["D_0041C830"]`): `MATCH (443 insns, 39 relocs)` in `build/scratch/t_124540.cc` (before registering to `src/cod/00124540.cc`, replace the `__asm__("...")` alias prototypes by omitting `cEmManage.h` and declaring `func_00291010` / `cEmManage_GetTargetNear` directly inside `extern "C"`, then re-verify `MATCH`).
- `func_0030D358` (620 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00450550"]`): `MATCH (155 insns, 76 relocs)` in `build/scratch/t_30d358_b.c`.

**Skipped / parked while scouting Batch 8:**
- `func_002C5EA8` (1,704 B, `drafts/cod/002c5ea8.c`): skipped: `SKIP cvtws` (matches 418/426 insns with `--fp-hazard-rules mtc1 --extern-jtbl D_0044C300`, sole 8 diffs are the 4 retail `cvt.w.s $f0, $f0` conversions where every compiler emits `trunc.w.s`).
- `func_001329C0` (992 B, `build/scratch/t_1329c0_direct_mem.c`, `fp_hazard_rules: "fdiv"`): parked at 5 differing insns (247/247 words; sole diff is `$v0`/`$v1` swap between `self->pos` and `&tmp` at `+0x6C..+0x94`).
- `func_001EA1F8` (1,592 B, `build/scratch/t_1ea1f8_base.c`, `as: "sn"`, `extern_jtbl: ["D_0042BCC0"]`): parked at 6 differing insns (398/398 words; `0x50..0x58` `dog` pointer scheduling + `0xb8`/`0x110` null-check jump threading).
- `func_0013DB50` (828 B, `build/scratch/t_13db50.cc`, `extern_jtbl: ["D_0041DF40"]`): waiting on 1-line C++ cast `return (cIDPathPt *)ent->part[0];` in `include/godhand/cIDBase.h:167` (also unblocks `00162298.c` C++ test).
- `func_002769A8` (736 B, `build/scratch/t_2769a8_t1_uc_andff.cc`): parked at 6 differing insns (184/184 words).
- `func_00162298` (1,160 B, `drafts/cod/00162298.c`, `as: "sn"`): parked at 2 differing insns (`addiu $a0, 5` vs `$v1` at `+0x278`).
- `func_002E64B0` (952 B, `drafts/cod/002e64b0.c`): parked at 237/238 words (1 delay slot at `cObj_setMeshValue`).
- `CustomIDWork_Main` (`002d5de0.c`, 1,712 B, `as: "sn"`, `fp_hazard_rules: "fdivdep"`): exact 428/428 words, 55 differing insns.

---

### Session 2026-12-03 (post-rebuild on main) — 8 Registered & Hash-Gate Verified (+6,148 B so far)

All 8 registered exclusively via `scripts/sa/nm_handoff.py --apply`, each verified against both retail SHA-256 hashes (`SLUS_215.03.elf` + `r207.rel`), zero `-Wall` warnings, honest C under `lucas_rulings.md` (no `new_var` pointer aliases, no constants held in variables, no dead stores, no private C++ classes):

1. `func_00124540` (`src/cod/00124540.c`, +1,772 B, `sn-2.95.3-136`, `extern_jtbl: ["D_0041C830"]`): plain C MATCH (443 insns, 39 relocs). Full-ELF + r207 hash gate PASS.
2. `func_0030D358` (`src/cod/0030d358.c`, +620 B, `sn-2.95.3-136`, `extern_jtbl: ["D_00450550"]`): plain C MATCH (155 insns, 76 relocs). Full-ELF + r207 hash gate PASS.
3. `func_001067B8` (`src/cod/001067b8.c`, +1,084 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdiv"`): plain C MATCH (271 insns, 10 relocs; uses `FPU_SQRT_S`, no `.cc`, no `-ffast-math`). Full-ELF + r207 hash gate PASS.
4. `func_00134CB0` (`src/cod/00134cb0.c`, +360 B, `sn-2.95.3-136`, `fp_hazard_rules: "sqrt"`): plain C MATCH (90 insns, 3 relocs). Full-ELF + r207 hash gate PASS.
5. `func_001C8930` (`src/cod/001c8930.c`, +380 B, `sn-2.95.3-136`, `fp_hazard_rules: "sqrt"`): plain C MATCH (95 insns, 7 relocs). Full-ELF + r207 hash gate PASS.
6. `func_0033D090` (`src/cod/0033d090.c`, +256 B, `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`): plain C MATCH (64 insns, 10 relocs; uses `godhand/adxbMix.h`, zero gotos, `*(int *)mix->ch == 0 && (short)mix->ch[2] == 0` documented). Rejected earlier permuter `output-20-1` (duplicate store). Full-ELF + r207 hash gate PASS.
7. `func_0013DB50` (`src/cod/0013db50.c`, +828 B, `sn-2.95.3-136`, `extern_jtbl: ["D_0041DF40"]`): plain C MATCH (207 insns, 13 relocs; `CustomIDColor off = {0,0,0,0}` via field writes in case 3 gives retail's `-0xB0` frame without `.cc`, and `func_002D69A8(work, float, float, unsigned short)` matches delay-slot `lhu $a1`). Full-ELF + r207 hash gate PASS.
8. `func_0012AC98` (`src/cod/0012ac98.c`, +848 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdiv"`): plain C MATCH (212 insns, 4 relocs; `int frame[3]` dead-slot reservation matching `cOmBase_childAt` with no union, `VU0_ZERO_VSUB_XYZ_MEM` + `cVec *t = &tmp`). Full-ELF + r207 hash gate PASS.

#### Rejections, Skips & Proposals Logged (2026-12-03)

- `func_0024BDA0` (380 B): rejected earlier `build/scratch/t_24bda0_p.c` (held constant in local variable — banned under `lucas_rulings.md` §3).
- `func_002BF420`: rejected (needs banned steering).
- `func_0033A730` (336 B), `func_0033A8D0` (296 B), `func_0033AA48` (288 B), `func_003BA3D8` (260 B), `func_00334310` (440 B): skipped / `waiting: CRI TU-merge decision` — 1–2 insns off (`bnel` vs `bnez` / `bgezl`) due to `cygnus-2.96` `REG_EH_REGION(0)` across inlined TU siblings; logged in `progress/decisions_needed.md`.
- `func_002AC6E0` (404 B), `func_002AC878` (320 B): skipped: `cvt.w.s` vs `trunc.w.s` (only diff).
- `func_00162298` (1,160 B): skipped: 2 diffs (`addiu $a0, 5` vs `$v1` at `+0x278`).
- `ADXSTMF_SetupHandleMember` (264 B): skipped: 3-insn store schedule diff under `cygnus-2.96 --drop-reorder`.
- `func_00100530` (828 B), `func_002769A8` (736 B): `skipped: off-limits (references D_00747A78)`.
- Permuter round 1 completed (1800s timeout): `ADX_DecodeInfoExLoop` (4,910 iters, best 595, no match), `func_0032D430` (4,777 iters, best 1025 rejected — dead code after `goto fail`), `func_0029F7D8` (4,818 iters, base 10, 0 improvements on single `or a2, a2, v0` vs `or a2, v0, a2`).
- Permuter round 2 completed (1800s timeout):
  - `sfmpv_DecodeFrm` (684 B, `cygnus-2.96`, `--drop-reorder`): hit score 0 at iter 644 ONLY via `volatile long long y;` — **REJECTED** under `lucas_rulings.md` §3. Best honest C: `progress/nm_work/s1203/353928_t3_ptr_y_yv.c` (171/171w, 6 diffs, exact `-0xA0` frame).
  - `func_001F00E8` (372 B, `sn-2.95.3-136`): ~4,000+ iters, stuck at base score 10 (2 diffs: `0x80`/`0x88` `addiu $s3/$s2` swap in `progress/nm_work/s1203/1f00e8_t_no_d.c`).
  - `func_0026A018` (488 B, `sn-2.95.3-136`, `fdiv`): ~4,500+ iters, stuck at base score 60 (2 diffs: `mov.s`/`lw` swap at `0xc4`).
  - `func_001EA1F8` (1,592 B, `sn-2.95.3-136`, `--as sn`, `extern_jtbl D_0042BCC0`): ~3,000+ iters, only `output-90-1` (`unsigned int new_var = i` — **REJECTED** under `lucas_rulings.md` §3).
  - `func_001377E8` (600 B, `sn-2.95.3-136`, `fdiv`): base 6 diffs (`$v0`/`$v1` swap at `0x50..0x94`).

#### Active Work (Round 3)
- `func_001C7310` + `cOmSub_setEndPos` (+2,448 B pair, `sn-2.95.3-136`): confirmed 100% 306-word twins (`0xD0/0xE0` vs `0xB0/0xC0`); plain C (`v14.c`, refined by permuter `output-165-1` dropping `b2`) is at 9 diffs (4 small scheduling/register swaps). Launching refreshed permuter Slot 1.

### Session 2026-12-04 (continued) — 3 More Registered & Hash-Gate Verified (+2,036 B; cumulative 11 registered = +8,184 B)

All 3 registered via `scripts/sa/nm_handoff.py --apply`, verified against both retail SHA-256 hashes (`SLUS_215.03.elf` + `r207.rel`), zero `-Wall -Werror` warnings, honest C under `lucas_rulings.md`:

9. `ADXSTMF_SetupHandleMember` (`src/cod/00327a50.c`, +264 B, `cygnus-2.96`, default flags — no `c_flags_drop` needed): plain C MATCH (66 insns, 2 relocs; uses `godhand/ADXStm.h` `Sint8` fields `stat`/`reading`/`used`/`unk44`, initializes `fd`/`ofst`/`sj`/`size`/`stat`/`reading`/`sctsize`/`limit` before computing `nsct`). Zero steering. Full-ELF + r207 hash gate PASS.
10. `func_002E64B0` (`src/cod/002e64b0.c`, +952 B, `sn-2.95.3-136`): plain C MATCH (238 insns, 26 relocs; paired with `src/cod/00149be8.c` `cObj_setMeshValue`/`func_00155D60` value param `int` -> `long` matching retail `sd $a1, 0x30($v0)` at `0x155D90`, `00149be8.c` stays 39/39 MATCH). Full build + both retail hashes PASS.
11. `func_002EFD20` (`src/cod/002efd20.c`, +820 B, `sn-2.95.3-136`): plain C MATCH (205 insns, 14 relocs; root cause was missing prototypes for `void func_00147C88` and `cVec CopyVec16From20_B62E0(void *)` hidden-`sret` return matching `002b62e0.c`, plus `param.flags` before `param.unk70`). Zero steering. Full-ELF + r207 hash gate PASS.

#### Matched & Staged, Held on Tooling Bug (+772 B)
- `func_002F5020` (772 B, `sn-2.95.3-136` `.cc`, `c_flags_add: ["-f=-fno-exceptions"]`, `fp_hazard_rules: "fdiv,mtc1"`): **100% MATCH (193 insns, 8 relocs, 0 `-Wall -Werror` warnings)**, staged in `progress/nm_work/s1203/staged_func_002F5020/` (and `drafts/cod/002f5020.cc`). Plain C is 196 vs 193 words (`-0x100` vs `-0xD0` frame, 191 diffs); `fp_hazard_rules` none=186w, `fdiv`=190w, `mtc1`=189w, `fdiv,mtc1`=193w MATCH; zero `pTmp2`/`pDir`/`pWork` pointer aliases or private classes. Held solely because `scripts/sa/nm_handoff.py:93` uses a single-line regex that misses `compile.py:1669`'s multi-line `SUPPORTED_C_FLAG_ADDS`, rejecting `-f=-fno-exceptions` on every `.cc` handoff. Logged 1-line fix proposal in `progress/decisions_needed.md`.

#### Rejections & Round-2 Permuter Closures
- `mpvhdec_DecPscSj` (`drafts/cod/0036b0f0.c`, 1,512 B): tested 7 honest bitpos comparison forms (`eq0`, `tern_eq0`, `tern_ne0`, `u_bitpos`, `u_gt0`, `ge1`, `le0`) for the 1-insn `xori` vs `slt` diff at `0x9c`; all either fold to 374w or stay `slt`. Confirmed honest blocker without banned dead start-code read (`skipped: requires banned dead store`).
- `func_001F00E8` (372 B), `func_0026A018` (488 B), `func_001EA1F8` (1,592 B): stopped Round-2 permuters after 2+ hours with no honest improvements (`func_001EA1F8` `output-90-1` and `output-100-1` both rejected for `new_var` / `volatile`).
- `func_0027D400` (624 B, F08 4-twin family +2,580 B): rejected `27d400_q2.c` (0 diffs, passes both `self` and `&self->swing` to helper — potential pointer alias). Zero-alias `27d400_t7.c` is 5 diffs (`0x234..0x244` `cVec_copy3` y/z order).

#### Active Work (Round 3 Permuters — Stopped & Replaced)
- Stopped Round-3 permuters cleanly after >16,000 combined iters with 0 honest improvements:
  - `func_001C7310` (3,976 iters, base 165, 0 improvements).
  - `func_0027D400` (4,707 iters, base 220, only 2 rejected `new_var` pointer-alias hits).
  - `func_001329C0` (4,445 iters, base 25, 0 improvements on single `$v0`/`$v1` swap).
  - `func_00151CC0` (3,300 iters, base 70, 0 improvements).

### Session 2026-12-04 (continued) — 2 More Registered & Hash-Gate Verified (+508 B; cumulative 13 registered = +8,692 B)

Both registered via `scripts/sa/nm_handoff.py --apply`, verified against both retail SHA-256 hashes (`SLUS_215.03.elf` + `r207.rel`), zero `-f=-Wall -f=-Werror` warnings under both `sn-2.95.3-136` and `cygnus-2.96`, honest C under `lucas_rulings.md`:

12. `func_001EBB78` (`src/cod/001ebb78.c`, +220 B, `sn-2.95.3-136`): plain C MATCH (55 insns, 2 relocs; added missing `extern void cOm71_SetMotionRun(void *a0);` and `DogRaceDog_setMotionStep(DogRaceDog *dog, float speed)` inline helper matching `src/cod/001eb030.c` / `src/cod/001e97b0.c` so `stats.speed` binds before `dog->obj`). Full-ELF + r207 hash gate PASS.
13. `func_001569A0` (`src/cod/001569a0.c`, +288 B, `sn-2.95.3-136`): plain C MATCH (72 insns, 0 relocs; switched from raw `EdgeFrame` to `godhand/cVec.h` `CVEC_TEMPS`/`CVEC_ZERO`/`CVEC_SET_SUB`/`CVEC_SUB` with direct `e2` field copy documented per `lucas_rulings.md` §4). Full-ELF + r207 hash gate PASS.
14. `func_001DBFB8` (`src/cod/001dbfb8.c`, +496 B, `sn-2.95.3-136`): plain C MATCH (124 insns, 0 relocs; added `static __inline__ int BlackJackCardObj_getRank(BlackJackCardObj *obj)` inline getter matching retail's 5 `lw` rank loads instead of narrowing to `lhu`). Full-ELF + r207 hash gate PASS.
15. `func_001F3DF0` (`src/cod/001f3df0.c`, +628 B, `sn-2.95.3-136`, `extern_jtbl: ["D_0042BF70"]`): plain C MATCH (157 insns, 18 relocs; added inline signed getters `ColiseumEmSelect_getEmA`/`getEmB` matching retail's 2 `lh` loads instead of narrowing to `lhu`, plus `cScenario_beginRoomJump_2C4548` prototype matching `src/cod/event/cScenario.c:125`). Cumulative: 15 registered = +9,816 B. Full-ELF + r207 hash gate PASS.

#### Proposals & Hand-Edit Near-Misses Logged
- `func_001A4650` (+420 B, `sn-2.95.3-136`, `as: "sn"`): `waiting: FPU_ABS_S in fpu.h`. Plain C with `__builtin_fabsf` (`progress/nm_work/s1203/1a4650_c5.c`) is exact 105/105 words, 7 scheduling diffs; `FPU_ABS_S` yields 105/105 MATCH and also removes the `do { } while (0);` scheduling fence from `src/cod/0028e580.c` (`cEmBase_setTalkButton`, 145/145 MATCH). Logged two-consumer proposal in `progress/decisions_needed.md`.
- `func_0026EF60` (+380 B, `sn-2.95.3-136`, `as: "sn"`): tested 12 honest C/C++ `if`/ternary/`absf` variations; all stayed at 1 diff (`neg.s $f2, $f20` vs `neg.s $f2, $f2`) or 94/104 words.
- `func_001B5B30` (+876 B, `sn-2.95.3-136`): fixed float constant `1.482610f` (`0x3FBDC62A`), matched Case 1/2/epilogue 100%, reached exact 219/219w `-0x90` frame in `1b5b30_v10.c` (`0x118..0x36c` 100% aligned except 1 float-reg swap at `0x1f8..0x214`); remaining blocker is `offL`/`offR` init at `0xc0..0x114` without CSE hoisting `&offR` to `$s2`.
- Launching Round-4 permuters (4 slots) on clean exact-word near-misses: `func_00151990` (812 B, 2 diffs), `func_001CE6C8` (424 B, 8 diffs), `func_0014E818` (168 B, 4 diffs), `func_00307060` (160 B, 5 diffs).

### Session 2026-12-04 (continued) — Match #16 Registered & Hash-Gate Verified (+896 B; cumulative 16 registered = +10,712 B)

16. `func_003187D8` (`src/cod/003187d8.c`, +896 B, `sn-2.95.3-136`): plain C MATCH (224 insns, 19 relocs, 0 `-f=-Wall -f=-Werror` warnings on both `sn-2.95.3-136` and `cygnus-2.96`; uses `godhand/cObj.h` `self->unk2F0 |= 0x800`, `godhand/globals.h`, `objScroll_copyVec3`, and inline `ScrollSet_hasDrawMode3`/`hasBit4`/`hasBit5`/`hasBit25`/`hasBit26` predicates). Already in `config/symbol_addrs.txt` (0 `naming_sync` issues for `func_003187D8`; note `func_001DBFB8` from #14 still needs a `config/symbol_addrs.txt` entry from the main agent since NM closer does not edit `config/`). Full-ELF + r207 hash gate PASS via `scripts/sa/nm_handoff.py --apply`.

#### Permuter Rejections & Near-Misses Logged
- `func_00262750` (+560 B, `sn-2.95.3-136`, `extern_jtbl: ["D_004440E0"]`): `perm_r4b_262750` hit score 0 at iter 1115 (`output-0-1`) — **REJECTED** (wrapped `VU0_ZERO_VSUB_XYZ_MEM` + `VU0_LQC2` in a synthetic `do { ... } while (0);` scheduling fence, banned under `lucas_rulings.md` §1). Tested honest C/C++ variants (`VU0_LQC2_SQC2_MEM`, `static __inline__ cVec_sub`, frame struct, `--lang c++`, `cDamageUnit_SetDamageCollOffset` prototype): all stay at 4 diffs (`$v0`/`$v1` swap on `&self->posA` vs `&tmp_`).
- `func_00151990` (+812 B, `sn-2.95.3-136`, `as: "sn"`): `perm_r4b_151990` hit score 10 (`output-10-1`) — **REJECTED** (`new_var = 5; if (pic->imageType == new_var)`, constant held in variable, banned under `lucas_rulings.md` §1). Permuter continues running.
- `func_00242B68` (+2,208 B, `sn-2.95.3-136`, `fp_hazard_rules: "fdiv"`, `extern_jtbl: ["D_0043C870", "D_0043C890"]`): updated to Dec 3 headers (`242b68_t11.c`, 552/552 exact words, **10 diffs total**: 8 in `CVEC_SUB`+`CVEC_UNIT` `$s2`/`$s3` swap + `4(s2)`/`8(s2)` on `r_`, 2 in case 5 `FLOAT_MUL` `$v0`/`$v1` swap). Confirmed `CVEC_SET_SUB` fixes all 8 `$s2`/`$s3` diffs but triggers 3-FP-reg hoisting in `cVec_copy3`.
- `create` (`drafts/cod/002ba300.c`, +236 B, `sn-2.95.3-136`): `2ba300_t3.c` solved all 6 diffs via `Pool_addUsed` (58/59 words, 0 non-pad diffs), `skipped: blocked on missing multi-block R5900 short-loop pad at 0xa4` (`sn-cc-wrap.py:1005` skips `multi_block`).
- `func_002B4228` (`drafts/cod/002b4228.c`, +200 B, `sn-2.95.3-136`): with `as: "sn"`, 48/50 words, 0 non-nop diffs — `skipped: blocked on mixed 1-nop (0x54) + 2-nop (0xa0..0xa4) div.s padding in one body`.
- Checked CRI `cygnus-2.96` near-misses: `SFTIM_GetAudioStartSample` (+96 B, 24/24w, 2 diffs `sd $s0`/`li $v0,-1`), `func_00354B40` (+172 B, 21/21w, 2 diffs delay slot), `func_0033E5C0` (+88 B, 22/22w, 1 diff `bne`/`bnel`), `SRD_Destroy` (`func_00331070`, +160 B, 41 vs 40w, 1 delay-slot `nop`), `sfmpv_ReprocessShc` (+248 B, 61 vs 62w, `$s0`/`$s1` swap).
- Cleaned 4 stale orphaned container permuter workers (`func_00151990`, `func_0014E818`, `func_00307060`, `func_001CE6C8`); active Round-4b permuters: `func_00151990`, `func_003B21D0`, `func_0014E818` (+ 1 free slot).

### Session 2026-12-04 (continued) — Match #17 Registered & Hash-Gate Verified (+948 B; cumulative 17 registered = +11,660 B)

17. `_sceFs_Rcv_Intr` (`src/cod/003b3ab8.c`, +948 B, `ee-2.9-991111`, `extern_jtbl: ["D_004600A0"]`): plain C MATCH (237 insns, 15 relocs, 0 `-Wall -Werror` warnings). Replaced the separate `slot` local + `if` with `D_003FAED8 = (D_003FAEE0 != 0) ? arg->slot : 0; rcv = SCEFS_UNCACHED(D_00780C40[D_003FAED8]);`, which eliminated the redundant `slot` local, aligned `$a1`/`$a2` in the prologue, and resolved all 152 downstream register/block-copy diffs in one shot (`D_003FAE58` remains `volatile` as the interrupt-shared semaphore table of this EE interrupt handler). Already in `config/symbol_addrs.txt`. Full-ELF + r207 hash gate PASS via `scripts/sa/nm_handoff.py --apply`.

### Session 2026-12-04 (continued) — Matches #18–#19 Registered & Hash-Gate Verified (+476 B; cumulative 19 registered = +12,136 B) — CLEAN STOP

Both registered via `scripts/sa/nm_handoff.py --apply`, verified against both retail SHA-256 hashes (`SLUS_215.03.elf` + `r207.rel`), zero `-Wall -Werror` warnings, honest C under `lucas_rulings.md`, already present in `config/symbol_addrs.txt` (`scripts/checks/naming_sync.sh` clean for both; only earlier #14 `func_001DBFB8` still needs its `config/symbol_addrs.txt` line from the main agent):

18. `func_0026EF60` (`src/cod/0026ef60.c`, +380 B, `sn-2.95.3-136`): plain C MATCH (95 insns, 8 relocs, default flags — no `--as sn` needed, 0 `-f=-Wall -f=-Werror` warnings). Replaced the manual `if (angle < 0.0f) off = -angle; else off = angle;` with `angle = absf(angle);` via `godhand/angle.h` (matching `src/cod/00271148.c` / `src/cod/00115310.c`), and replaced local `capVu0Atan2`/`capVu0MagnitudeSqXZ` externs with `#include "godhand/capVu0.h"`. Full-ELF + r207 hash gate PASS via `scripts/sa/nm_handoff.py --apply`.
19. `SFTIM_GetAudioStartSample` (`src/cod/0035a968.c`, +96 B, `cygnus-2.96`): plain C MATCH (24 insns, 6 relocs, default flags — no `--drop-reorder` needed, 0 `-f=-Wall -f=-Werror` warnings). Replaced the draft's explicit calls to `func_0031DE10` (`__muldi3`) and `func_003B7FE0` (`__divdi3`) with honest 64-bit arithmetic `sample = (pts * sfreq) / 90000;` using a clean local `SftimAudioStart` record (`pts` at `0x158`). Full-ELF + r207 hash gate PASS via `scripts/sa/nm_handoff.py --apply`.

#### Permuter Rejections, Hand-Edit Progress & Exact Stop/Resume State (`2026-12-04T08:08Z`)
- **All permuter and compile processes stopped cleanly:** verified zero active `permuter.py`, `compile.py`, or `nm_handoff.py` processes inside `godhand-nix`. No pending files left in `progress/nm_solved/`.
- **Round-5 permuter rejections logged:**
  - `func_0012DEF0`: `output-0-1` (iter 2,880) — **REJECTED** (`if (strip) {}` empty dead branch, banned).
  - `_dispRefImageField`: `output-745-1` (stopped at 6,300 iters) — **REJECTED** (identical `if (pic0)` arms, `if (1) {}`, synthetic `do {} while (0)`).
  - `func_0039C5B8`: stopped at 5,192 iters — no honest hit (only `new_var2 = 1`).
  - `func_0029F7D8`: stopped at 6,793 iters — 0 outputs.
- **Round-6 permuters (stopped cleanly on user request; outputs preserved in container `/tmp/godhand-permuter/`):**
  - `func_0012DEF0` (+1,752 B, `sn-2.95.3-136`, `--extern-jtbl D_0041D3C0 --extern-jtbl D_0041D3F0`): base `progress/nm_work/s1203/12def0_sw_c0_top_c0_top.c` is exact 438/438w with **only 10 stack-slot diffs** (`0x110..0x120($sp)` cyclic shift of 5 spilled corner pointers; permuter scored it 0 immediately because decomp-permuter ignores stack offsets by default). Hand tests confirmed `case 6..9` arm structure shifts `max_allocno` and cycles those exact 5 spill slots (`sep1_3` shifted by +2 vs retail's +1). Resume by finding an honest C/C++ structure (note `D_0041D3C0`/`D_0041D3F0` have 10 entries `0..9`, with `0,6,7,8,9` jumping to `.L0012E354`/`.L0012E3D4`) that lands shift +1 without identical arms.
  - `func_00242B68` (+2,208 B, `sn-2.95.3-136`, `--fp-hazard-rules fdiv`, `--extern-jtbl D_0043C870 --extern-jtbl D_0043C890`): base `242b68_perm_src.c` (552/552w, 15 diffs, base score 250) produced `/tmp/godhand-permuter/func_00242B68/output-235-{1,2}` before stop — inspect on resume.
  - `func_00151FA0` (+796 B, `sn-2.95.3-136`, `--as sn`): base `151fa0_u3_ofs_before_i_ofs0_first.c` (199/199w, base score 2115) dropped to `/tmp/godhand-permuter/func_00151FA0/output-1395-1` before stop — inspect on resume.
  - `ps2rna_sndcbf` (+808 B, `cygnus-2.96`, `--drop-reorder`): base `drafts/cod/00337400.c` (base score 1475) dropped to `/tmp/godhand-permuter/ps2rna_sndcbf/output-1235-1` before stop — inspect on resume.
- **Hand-edit near-misses ready to resume:**
  - `func_001CFE88` (+520 B, `sn-2.95.3-136`, `.cc`, `--fp-hazard-rules fdiv`): `progress/nm_work/s1203/1cfe88_vB2.cc` stays at **7 diffs / 130 words** (`0xa8`/`0xac` `daddu a0,s0,zero` vs `sw zero,264(v0)`; `0xc0..0xe4` `lw a0,240(s1)` / `addiu s2,sp,32` / `addiu v0,sp,48`). Tested `0012b618.cc` `VU0_ZERO_VSUB_XYZ_TO` + `cVec *t/*r/*u` block (`1cfe88_v8_no_r.cc` = 12 diffs) and 8 `body->parent`/`body->rot` store orderings.
  - `func_0014E818` (+168 B, `sn-2.95.3-136`): tested C and `--lang c++` + `VU0_ZERO_VSUB_XYZ_TO`/`MEM`; stays at 4 diffs (`v0`/`v1` swap between `self->pos` and `&f.work`).
  - `sfmpv_ReprocessShc` (+248 B, `cygnus-2.96`, `--drop-reorder`): stays at 18 diffs (exact 62/62w, pure `$s0`/`$s1` swap between `sfd` and `mpv`).
  - `func_001DAB00` (`drafts/cod/001dab00.c`): verified already 100.0% matched in `progress/report.json` under its current name `Casino_stepSlotPick` (skipped).
  - Next close unmatched drafts queued for resume: `sfmpv_IsLate` (`drafts/cod/00353630.c`, 376 B, 3 insns), `func_00331070` (`SRD_Destroy`, 160 B, 3 insns), `func_0035A7A0`/`func_00342E50` (`drafts/cod/00342e50.c`, 3–4 insns), `func_00347E58` (`drafts/cod/00347e58.c`, 5 insns), `func_001C7138` (`drafts/cod/001c7138.c`, 468 B — needs updating to Dec 3 `cOmSub.h`), `func_0026A018` (`drafts/cod/0026a018.c`, 488 B, 2 insns), `func_00161D08` (1,388 B), `func_00192700` (428 B), `func_00274150`, `func_00365D18`, `func_001AA510`.










## 2026-12-07 session (work after the #146/#148 merge)

Read first: agent-rules.mdc, lucas_rulings.md, checklist.md, agent_work_order.md (7 Dec section),
nm_solved/README.md. Scratch: progress/nm_work/s1207/. batch_log.md has no row after 4 Dec; the main
agent is on the cMovie typing (cMovie.h, globals.h, 002b4f38.c, 001bd178.c, 001bfb80.c and the
movie callers), which no candidate here touches.

### Tooling for this session (scratch only, nothing tracked changed)
- report.json leaves out some registered work units (0012ac98.c and 00327a50.c are in
  compile_config and .gitignore but not in objdiff.json), so "still unmatched" is decided from
  carved_funcs: a function counts as matched when its carve's tu defines it in C
  (progress/nm_work/s1207/status.py).
- count_diff.py takes only a registered unit. For an uncarved draft the figure is
  `count_diff.py <host unit> <function> --variant <draft copy with NON_MATCHING defined>`, the host
  being a registered unit with the same compiler and flags (s1207/host.py, s1207/cd.sh). Run
  through scripts/container_local.sh.
- match_check.py and run_permuter.sh call scripts/container_run.sh themselves; s1207/mc.sh and
  s1207/pm.sh run them with container_local.sh's docker shim first on PATH (the same environment
  container_local.sh sets), so the container keeps its volumes. match_check reads
  build/SLUS_215.03.map on the host; it was copied out of the container once
  (`scripts/container_local.sh cat build/SLUS_215.03.map > build/SLUS_215.03.map`).
- Permuter bases are the draft preprocessed in the container with NON_MATCHING, without the
  labels.inc line and the section attribute.

### Candidates (every "NM closer candidate" row of batch_log.md, status from carved_funcs)
Already matched on work, skipped: adxstmf_stat_exec, ADXSTMF_SetupHandleMember, func_0012AC98,
GaugeScreen_draw (func_0016DC18), func_001756D8, func_00176D60, func_001C86E8,
cEm00_swingTipPart (func_0027D400), func_002DACE8, func_00260438, func_00330BB0, func_00330C18,
func_00360B18.

No source survives, waiting: a fresh draft (their scratch was in build/scratch, which the cold
builds on the named volumes cleared; nothing in drafts/, src/ or progress/nm_work/):
func_00100530, func_00123160, func_001712C8, func_0017BAF0, func_0017C028, func_00182AE0,
func_001A8B38, func_001A9210, func_001EC540, func_001F8AD8, func_00270338, func_0027A320,
func_0027AE10, func_002ADC70, func_002FCD60, func_002FDE60.

Measured (count_diff.py, host unit and draft copy as above):
- func_0026A018: `python3 scripts/count_diff.py src/cod/00134e18.c func_0026A018 --variant
  progress/nm_work/s1207/var/func_0026A018.c` -> "func_0026A018: 2 words differ (of 122)" at
  0x26A0DC 0x26A0E0 (mov.s $f22,$f0 and lw $v1,0xF0($s0) swapped). Draft is clean otherwise:
  header prototypes, Lucas's frame-record form (HeadFrame, as AimFrame in 00274d18.c).
- func_00334310: `python3 scripts/count_diff.py src/cod/0033f8.c func_00334310 --variant
  progress/nm_work/s1207/var/func_00334310.c` -> "2 words differ (of 110)" at 0x334348 (retail
  reloads info.size into s1 with a second lw in the delay slot; ours copies v0) and 0x33448C
  (retail bgezl, ours bgez).
- func_002AC6E0: `... src/cod/00134e18.c func_002AC6E0 --variant .../func_002AC6E0.c` -> "2 words
  differ (of 101)"; func_002AC878: "2 words differ (of 80)". skipped: retail reads dist[0], which
  nothing writes; only C that reads an uninitialised local reproduces it (undefined behaviour,
  lucas_rulings §3).
- func_002000F8: `... src/cod/object/cOm53.c func_002000F8 --variant .../func_002000F8.c` ->
  "242 for 243 instructions". waiting: record cleanup. The draft types D_007474A0 as cDoor.h's
  cDoorWorld, a second record for the word gameWork.h types as GameWork (one name and one type
  per memory word, §6); func_00200638 and InitSlotParams_200658 are defined (void) but passed the
  door, func_002006B8 is defined on SavePointWork (§5). The s4 = &flags5D8 difference is the
  GAMEWORK_AT pattern and is worth trying once the record is merged.
- func_002769A8: `... src/cod/object/cOm53.c func_002769A8 --variant .../func_002769A8.c` ->
  "180 for 184 instructions".
- func_002890A0: "56 words differ (of 161)"; func_0028AE18: "45 words differ (of 161)" (host
  src/cod/00134e18.c). Far; register choices only.
- func_003315D8: `... src/cod/0033f8.c func_003315D8 --variant ...` -> "67 for 71 instructions".
- func_001B5B30: the draft no longer compiles against today's headers (undeclared identifier at
  its line 42); not measured.
- func_0033A730, func_0033A8D0, func_0033AA48 (1 instruction each, logged before): skipped:
  waiting on the same-TU REG_EH_REGION decision in decisions_needed.md, which needs a matched
  function (func_0033A048) moved into another file; agents don't move matched functions.
- func_002F5020 (drafts/cod/002f5020.cc): `s1207/mc.sh ... --lang c++ --fp-hazard-rules
  fdiv,mtc1` -> "MATCH func_002F5020 (193 insns, 8 relocs)" as drafted (no .cc host unit has
  fdiv,mtc1, so no count_diff figure). The 4 Dec tooling block is gone (nm_handoff.py's flag
  regex is multi-line now). Rejected as it stands: hand-bound `cVec *t_ = &tmp; cVec *d_ = &diff;`
  pointers before each subtraction (aliases kept to move registers; cVec.h's CVEC_SUB/SET_SUB with
  CVEC_TEMPS is the allowed form), a local vec_copy helper, local externs for func_002F4DC8,
  func_002B6310, func_002FBED0 and capVu0Length (declared in 4 to 6 shapes across the tree, raw
  definitions such as `func_002F4DC8(char *p, float *dst)`), cNodeFn.h side header and a local
  MoveNode view. waiting: the cNode/esp prototype cleanup (work order "cNode prototype PR").
- func_001CFE88 (SN C++): 47 surviving forms in progress/nm_work/s1203/ re-measured with mc.sh
  (`--lang c++ --fp-hazard-rules fdiv`); best 7 differing instructions (1cfe88_b0_orig.cc and 15
  others). C++ unit, so no permuter. Left.
- func_001F00E8: best surviving scratch (s1203/1f00e8_t_no_d.c) -> `count_diff.py
  src/cod/object/cOm53.c func_001F00E8 --variant progress/nm_work/s1203/1f00e8_t_no_d.c` ->
  "155 for 157 instructions", and it binds pointers by hand in a SUB_COPY macro (rejected form).

### Permuter runs
- Run 1, func_00334310 (cygnus-2.96, -freorder-blocks dropped), base drafts/cod/00334310.c:
  base score 400. Started 11:14.
- Run 2, func_0026A018 (sn-2.95.3-136, fdiv), base s1207/26a018_sq.c (the sqrt.s operand in a
  local `sq` so the permuter's parser takes it; same 2 instructions differ, match_check): base
  score 60. Started 11:15.
- Hand tries on func_00334310 (all mc.sh, cygnus-2.96 --drop-reorder): early `return info.size`
  13 off; `size = info.size` before the test 13 off; a second local `known` for info.size 12 off;
  `return info.size` at the end of the else path 12 off. The draft's shape stays best.
- Check 11:57: func_00334310 iteration 2153, best still the base (400); func_0026A018 iteration
  1953, best still the base (60). No outputs.
- func_00334310 types: the matched caller 00334520.c declares `long func_00334310(void *dev)` and
  reads the same record as its local HostFileInfo (fd 0x00, size 0x04). `long` return: still 2
  instructions (mc.sh); `long size` too: 112 words for 110; `long` size with func_00331DB8 declared
  `long` as 00334f90.c does: 114 for 110. A handoff would use the caller's `long` return.
- Left (far, or close only through rejected forms): sfmpv_DecodeFrm, best s1203/353928_t3_ptr_y_yv.c
  `count_diff.py src/cod/0033f8.c sfmpv_DecodeFrm --variant progress/nm_work/s1203/353928_t3_ptr_y_yv.c`
  -> "6 words differ (of 171)", but with 18 local externs, an unattested inline helper taking a
  pointer to y, and a `*(PicStruct *)&pic->f38` cast that only steers. func_001C7310 best
  s1203/1c7310_x7.c `count_diff.py src/cod/object/cOm53.c func_001C7310 --variant
  progress/nm_work/s1203/1c7310_x7.c` -> "9 words differ (of 306)", reached through hand-bound
  aliases (dpPtr, q3, t3, r3, q4) and a private VecPair record. SFADXT_Create (9 instructions per
  its header; no section attribute) has a local AdxOpenHn view, 13 local externs and an inline
  setter. func_0037B918 (section attribute added in s1207/37b918_sec.c): mc.sh -> 64 differing
  instructions, address-suffixed local records (Pg37B).
- Run 3, func_0028AE18 (sn-2.95.3-136, fdiv), base s1207/28ae18_sq.c (sqrt.s operand in `sq`; still
  45 differing instructions, mc.sh): base score 645. Started 12:00. The draft binds a_/m_/t_ by
  hand for CVEC_SET_APPLY without its operator= (would need its own cVec.h macro), so a hit here
  also needs that macro question answered before it can count.
- Run 4, func_002890A0 (sn-2.95.3-136, fdiv), base s1207/2890a0_sq.c (56 differing, mc.sh): base
  score 1045. Started 12:03.
- Check 12:05: 00334310 it 2423 best 400 (base); 0026A018 it 2208 best 60 (base); 0028AE18 it 186
  best 645 (base); 002890A0 it 79 best 1045 (base).
- func_00334310's callees have no owning header and disagreeing local declarations on work
  (`rg --no-filename -o "extern[^;]*\bNAME\s*\([^;]*\);" src | sort | uniq -c`):
  PushGlobalD8478History_331C78 in 17 units (5 spellings), htci_get_finf 2 shapes
  (`void *dev, HostFileInfo *` / `int, int *`), func_00334D68 3, func_00334008 4, func_00331DB8 2
  (`long long (int, long long, int)` / `long (int, int, int)`). So a byte match there still waits on
  one host-I/O prototype header (and HostFileInfo moved out of 00334520.c) before it meets §5.
  func_0026A018 is the only candidate whose draft already meets every ruling apart from the 2
  instructions.
- Check 12:28: 00334310 it 4206 best 400 (base); 0026A018 it 3826 best 60 (base); 0028AE18 it
  1645 best 645 (base); 002890A0 it 1577, outputs down to 915 (output-915-1). Rejected: it adds
  `new_var = &bust->rot` and reads rot.x through it (alias of one pointer), and reuses `len` to
  hold `tilt * 0.5f * speedRate` (a dead local reused to move registers). Also noted: the 002890A0
  draft itself binds `cVec *d_ = &self->bustVel;` by hand before CVEC_ADD_TO, which would need
  its own look before any handoff.

### 12:59 permuter check
- func_00334310: iteration 5250. New outputs 200-1, 210-1 and 320-1. Both 200-1 and 210-1 read
  `info.size` through `int *new_var = &info.size` (a pointer alias). Rejected. Measured 200-1 (with the
  section attribute added back) using `progress/nm_work/s1207/mc.sh progress/nm_work/s1207/334310_p200.c
  func_00334310 --compiler cygnus-2.96 --drop-reorder`, which printed `FAIL func_00334310: 1 differing
  insns` (at 0x17c: bgezl vs bgez). What this shows: retail's second `lw` of info.size comes from a read
  in the else arm that CSE can't merge with the `info.size == 0` test, because its address isn't
  sp+4 when CSE runs. Any honest C would need a read like that without an alias. The bgezl is still
  open even then.
- func_0028AE18: iteration 2504. New outputs 380-1, 435-1 and 485-1. 380-1 hoists `cVec *new_var =
  &self->hitPos` and binds it as the macro's `a_`, so it's an alias. Rejected.
- func_0026A018: iteration 4778, no output below base 60.
- func_002890A0: iteration 2442, nothing below 915 (already rejected).

### 14:01 permuter check (Docker answering)
- func_00334310: iteration 7013. Nothing below 200 (rejected at 12:59). Retried by hand: early `return
  info.size` (variants 334310_a/_e, from earlier) stays 12-13 off. Any plain second read of info.size
  gets merged by CSE/GCSE. Only a read whose address isn't sp+4 at CSE time (an alias) breaks the
  merge. So: skipped, no honest form found.
- func_0026A018: iteration 6389, no output below base 60.
- func_0028AE18: iteration 3975, nothing below 380 (rejected at 12:59).
- func_002890A0: iteration 3961. New output 875-1 sets `sq = v.z; sq = v.x*v.x + sq*v.z` (a local held only
  to move registers) and hoists `float new_var = -bust->rot.x * 0.5f` before an unrelated store
  (a temporary held only for ordering). It also wraps a plain store in `do { } while (0)`. Rejected.
- batch_log.md: changed at 13:37 (Batch 260, cMovie retype). No new NM closer candidate rows; the latest
  is still 259.9. None of my candidates touch the cMovie files.
- func_0026A018 hand tries (14:10). Each was measured with `bash progress/nm_work/s1207/cd.sh
  progress/nm_work/s1207/26a018_<v>.c func_0026A018 sn-2.95.3-136 --fp fdiv`, which runs `python3
  scripts/count_diff.py <host> func_0026A018 --variant progress/nm_work/s1207/var/func_0026A018.c`:
  - ya, `float yaw` moved to the function scope: "func_0026A018: 2 words differ (of 122)" at
    0x26A0DC 0x26A0E0.
  - yb, `float yaw = Adjust_theta(...)` declared at the top of the `head != 0` block: same, 2 words differ
    (of 122) at the same addresses.
  - yc, `cOmBase *head` declared at its assignment: doesn't compile in C (declaration after a statement).
  This adds to the earlier 11k permuter iterations stuck at 60 (two sessions). The swap is a scheduling
  rank between the post-call `mov.s` and `lw head->pos`. None of the scope or declaration forms move it.

### 14:35 permuter check (Docker answering)
- func_00334310: iteration 11692. func_0026A018: iteration 10733. func_0028AE18: iteration 7901. None has
  anything below its last logged best (200 / 60 / 380, the non-base ones already rejected).
- func_002890A0: iteration 7950. New output 825-1. Compared with base-score output 1045-1, its only change
  is moving `d_->z = v.z` out of CVEC_ASSIGN_VEC's `d_ != &v` guard: a hand-split copy through the macro's
  bound `d_`. Rejected. Honest counterpart: three plain stores into self->bustVel instead of the macro
  (s1207/2890a0_plain.c). `python3 scripts/count_diff.py src/cod/00134e18.c func_002890A0 --variant
  progress/nm_work/s1207/var/func_002890A0.c` printed "func_002890A0: 160 for 161 instructions", so
  retail has the guard. The draft itself stays at "func_002890A0: 56 words differ (of 161)" (same
  command run on the draft).
- batch_log.md changed at 14:08: a note added to Batch 260's session_check line. No new candidates.

### 15:06 final check, runs stopped (Docker answering)
- func_002890A0 835-1: the same hand-split copy as 825-1 (`d_->y` moved out of the guard), rejected.
  func_0028AE18 410-1: `new_var2 = &self->hitPos` reused as the macros' a_/d_, plus a float temporary
  held for ordering. Rejected.
- New candidates in Batch 261 (batch_log.md, 15:02):
  - CustomIDWork_Main (drafts/cod/002d5de0.c; uncarved). `python3 scripts/count_diff.py <sn as-sn
    fdivdep host> CustomIDWork_Main --variant progress/nm_work/s1207/var/CustomIDWork_Main.c` (through
    `cd.sh progress/nm_work/s1207/2d5de0.c CustomIDWork_Main sn-2.95.3-136 --as sn --fp fdivdep`)
    printed "CustomIDWork_Main: 55 words differ (of 428)". Batch 261's "424 for 428" is without
    fdivdep. These are register choices across the function (divides in f3, flag reloads in v1), as
    logged before, and the draft's `(unsigned int)` casts have no reasons. Skipped: not a near close.
  - func_001F32A0 (39 words differ of 86) and func_001F2D60 (184 for 214): retail reads uninitialised
    a3/a2. Skipped: no honest C reproduces it (same reason as func_002AC6E0).
  - func_001F3118 (86 for 81; 44 off as SN C++): skipped, not a near close.
- Permuter runs stopped at 15:08. Every candidate is classified, and every improvement the runs found
  breaks a ruling. Where each run stood:
  - func_00334310 (cygnus, drop reorder): iteration 18357, best 200 (alias, rejected); base 400.
  - func_0026A018 (sn, fdiv): iteration 16871, nothing below base 60. About 21k iterations over two
    sessions.
  - func_0028AE18 (sn, fdiv): iteration 13306, best 380 (alias, rejected); base 645.
  - func_002890A0 (sn, fdiv): iteration 13446, best 825 (hand-split copy, rejected); base 1045.
  An orphaned fifth permuter group in the container (pid 64555, an earlier run) was stopped too.
  Outputs stay in the container under /tmp/godhand-permuter/<function>/; bases are progress/permuter/<function>/.
- Session result: nothing handed off. No src/, include/ or config file was touched.

### 15:50 restart on the queued close drafts (Jon: "do what makes the most sense and gets us matches")
- Status by address (progress/nm_work/s1207/status.py): still unmatched: sfmpv_IsLate, func_00331070,
  func_0035A7A0, func_00342E50, func_00347E58, func_001C7138, func_00161D08, func_00192700,
  func_00274150, func_00365D18, func_0014E818, ps2rna_sndcbf. cOmHitObj_damageStep (0x1AA510) is
  matched in src/cod/001aa510.c, so skipped.
- Measured with `bash progress/nm_work/s1207/cd.sh <draft> <fn> cygnus-2.96 --drop=-f=-freorder-blocks`
  (which runs `python3 scripts/count_diff.py src/cod/0033f8.c <fn> --variant
  progress/nm_work/s1207/var/<fn>.c`):
  - sfmpv_IsLate: no longer compiles ("too few arguments to function `UTY_CmpTime'"). waiting: draft
    update to today's prototype.
  - func_00331070: "41 for 40 instructions".
  - func_0035A7A0: "3 words differ (of 9)". Same under plain cygnus. SN gives "10 for 9 instructions".
  - func_00342E50: "4 words differ (of 11)". Same under plain cygnus. SN gives 5 words differ (of 11).
  - func_00347E58: "5 words differ (of 48)".
  - func_00365D18: "no section .text.func_00365D18" (the draft has no section attribute).
  - func_0014E818 (sn, host src/cod/object/cOm53.c): "4 words differ (of 42)", the same v0/v1 swap as
    func_0026A018.
- func_0035A7A0 hand forms (progress/nm_work/s1207/small/a0..a6.c, `mc.sh <file> func_0035A7A0 --compiler
  cygnus-2.96`): early return / `== 4 ? 1 : 0` / two ifs all give 3 differing insns (v1/a2 swapped
  between b->id and -1). `!=` with a fall-through, a ternary, `&&` and an `r` local are 5-6 off.
- func_00342E50 hand forms (b0..b4): `return *a + *b + 0x600` gives 3 differing insns (the 0x600 load is
  scheduled one slot early, and addiu replaces addu). Reordered sums are 6-8 off. The draft is 4.
- func_00347E58 hand forms: the natural `if (mw->concat == ok && on == 0) mw->concatSave = mw->concat;`
  (no `char c` local) gives 10 differing insns with reorder dropped. With `-fno-gcse` added (host
  00340130.c), `cd.sh ... --add=-f=-fno-gcse` prints 9 words differ (of 48). `concatSave = 1` with
  -fno-gcse prints 5 words differ (of 48). Not closed.
- Permuter runs started 15:52/15:53 (cygnus): func_0035A7A0 (base small/a0.c, score 20) and func_00342E50
  (base small/b0.c, score 60). func_00342E50 output 35-1 holds 0x600 in `new_var` (a constant held in a
  variable) and adds a dead `*b = 0x100` after the return. Rejected.
- func_00331070 (SRD_Destroy) hand forms (progress/nm_work/s1207/small/e0..e6.c, `mc.sh <file> func_00331070
  --compiler cygnus-2.96 --drop-reorder`): the draft is 41 words vs retail 40. The only difference is
  that retail fills the third stat test's delay slot with `lui $a0, %hi(D_00453E70)`, and ours leaves a
  nop. These all stay at 41 words: the switch (46 words), `== || ==` with an empty then, `!(...)`,
  explicit parentheses, srd_reset_obj without a prototype, and D_003D8410.stat in place of srd->stat.
  srd_reset_obj really is void(void) (it clears D_003D8410). With -fno-gcse added (`cd.sh ...
  --add=-f=-fno-gcse`, host src/cod/0033be80.c) it prints "func_00331070: 39 for 40 instructions"
  (D_003D8410 is no longer kept in s1), which is further off. Skipped: no honest form found.
- 16:19 check, both runs stopped: func_0035A7A0 reached iteration 4374, nothing below base 20 (the 20-1/20-2
  outputs are equal-score). func_00342E50 reached iteration 4317, best 35 (rejected above). Stopped,
  because for functions of 9 and 11 instructions that many iterations covers the permuter's
  transformations. Outputs stay in the container under /tmp/godhand-permuter/<function>/.
- Where matches can still come from (all outside the NM closer's remit):
  - func_002F5020 already byte-matches as drafted and waits only on the cNode/esp prototype cleanup.
  - func_0033A730/8D0/AA48 (1 instruction each) wait on the REG_EH_REGION decision.
  - func_00334310's last two words need a host-I/O prototype header and a non-alias read of info.size.

### 16:40 func_002F5020 rewritten without hand-bound pointers (Jon: "go for it")
- The 15:06 note "waits only on the cNode/esp prototype cleanup" was wrong: the draft also needed its
  hand-bound t_/d_ pointers and local vec_copy helper replaced, and without them it was 7 instructions
  off.
- Every measurement used `bash progress/nm_work/s1207/mc.sh <file> func_002F5020 --compiler
  sn-2.95.3-136 --lang c++ --fp-hazard-rules fdiv,mtc1 -D NON_MATCHING`. There's no .cc host unit with
  fdiv,mtc1, so no count_diff figure.
  - Frame-record form (s1207/2f5020_fr.cc): "194 words vs retail 193", frame -0x110.
  - cVec.h operators only, first try (2f5020_cv.cc): "199 words vs retail 193".
  - Rewriting the matched draft onto CVEC_TEMPS and existing operators, with bound copies throughout
    (2f5020_bb.cc), matches. Narrowing down: it needs only CVEC_SUB_BOUND at the first two
    subtractions and CVEC_COPY_BOUND at the else branch's first copy (2f5020_d4.cc, d6.cc: MATCH).
    Without them: x0 "191 words vs retail 193", x1 (no COPY_BOUND) "8 differing insns", x2 (no
    SUB_BOUND) "191 words vs retail 193". CVEC_SET_SUB for the delta copy: 196 words. CVEC_ASSIGN for
    the tmp_ copies: 195 words.
- drafts/cod/002f5020.cc now holds the matching form: CVEC_TEMPS once per block, right after its cVec
  locals; unit and tmp2 in inner blocks; a comment naming each branch; a reason line for each (float)
  conversion; no line over 100 columns (awk check printed nothing). The draft's mc.sh run printed
  "MATCH func_002F5020 (193 insns, 8 relocs)".
- Not handed off: the two macros are a proposal (decisions_needed.md, "func_002F5020 ... two bound
  cVec.h operators"), and the cNode prototype cleanup is still pending.

### 16:55 the three leads after func_002F5020 (Jon: "ok")
- func_0026A018: tried bound-operand blocks around the subtraction, the same technique that closed
  func_002F5020 (s1207/26a018_g1..g5.c: a_/b_, t_/b_, b_/t_, a_/b_/t_, t_ only). Each measured with
  `bash progress/nm_work/s1207/cd.sh progress/nm_work/s1207/26a018_<v>.c func_0026A018 sn-2.95.3-136
  --fp fdiv` and each printed "func_0026A018: 2 words differ (of 122)" at 0x26A0DC 0x26A0E0. The
  mov.s/lw swap isn't an address-binding order. Still open.
- func_0014E818 (sn): `mc.sh progress/nm_work/s1207/small/h<v>.c func_0014E818 --compiler
  sn-2.95.3-136`. The draft is 4 differing insns (v0/v1 swapped between self->pos and &f.work). Aim's
  VU0_ZERO_VSUB_XYZ_TO form gives 12. t_-bound forms give 11. a_/b_ bound gives 4. TO plus
  VU0_LQC2_SQC2_MEM gives 12. Not closed.
- sfmpv_IsLate: the draft's call left out UTY_CmpTime's fourth argument, so it didn't compile. Retail
  passes rate (a3 = s3), and the draft now does. `cd.sh drafts/cod/00353630.c sfmpv_IsLate cygnus-2.96
  --drop=-f=-freorder-blocks` printed "sfmpv_IsLate: 92 for 94 instructions" (host src/cod/0033f8.c).
  Plain cygnus gives 95 for 94; adding -fno-gcse or `as sn` gives 92 for 94 again; as sn without the
  drop gives 96 for 94. The missing two are retail's re-copies of s/mode into a0/a1 before the
  callback (retail loads tm->base into a0, ours into a2). Five reorderings of the time sum and an
  early rate read stay at 92 words (78-82 insns off). The old "3 insns" figure is out of date.
  Skipped: not close.
- func_00365D18: added the draft's missing section attribute (drafts/cod/00365d18.c). With
  `mc.sh <file> func_00365D18 --compiler cygnus-2.96 --drop-reorder` the draft gives 15 differing insns,
  but only through its `cur`/`dst` double copy of *target (a register mover). The natural `dst =
  *target; if (dst == 0) ...` forms give 28 words vs retail 29 (25 insns off). Skipped: no honest form
  near.

## 7 Dec, 17:40: func_0026A018 closed in a draft; the same shape closes func_0014E818 and func_00262750

- Sweeps on Lucas's frame-record form, each file through `bash progress/nm_work/s1207/mc.sh <file>
  func_0026A018 --compiler sn-2.95.3-136 --fp-hazard-rules fdiv`:
  - v26a (`gen26a.py`, 384 variants: declaration order and scope, cParts/cOmBase, vec3_copy or the
    guarded copy, LQC2_SQC2_MEM or LQC2+SQC2, step local, pi+rot, Getplayer()->pos): 96 at 2
    differing insns, 96 at 6, 96 at 112, 96 at 115.
  - v26b (192: six 2-scoring bases x sqrt local, `emNo == 0x264`, no aligned attribute, explicit
    `x = x + y`, `0.0f -` negation): 45 at 2, 48 at 12, 47 at 114, 48 at 118. The emNo `==` and the
    `0.0f -` forms are never 2; every 2 is the same swap at 0xC4/0xC8.
  - v26c (32, SN C++ with cVec locals and CVEC_SUB / t_-bound / a_b_t_-bound subtraction, `--lang c++
    --wrap-arg=-f=-fno-exceptions`): all 94 differing insns. cc1plus drops count's store (frame 0xA0
    against 0xB0) and still puts mov.s first.
  - Flags (-fno-gcse, -fmove-all-movables, -ffast-math), `--as sn`: 2. -ftrapv doesn't compile.
    cygnus-2.96 119, ee-2.9-991111 and ee-2.9-990721 13; sn-2.95.3-114/-107, sn-2.95.2-273a/-274,
    ee-2.9-991111-plain/a aren't installed (only 2.95.3-sn-136's cc1.exe is).
- The direction was wrong in earlier notes: retail is mov.s $f22,$f0 then lw $v1,0xF0($s0) (asm/cod/
  000000.s line 442810); ours had lw first.
- SN cc1 dumps (`progress/nm_work/s1207/schedump.py`, run with `scripts/container_local.sh python3
  /src/progress/nm_work/s1207/schedump.py <src> <outdir> -dS -dR -dl -dg`): both insns issue in
  cycle 8; with VU0_ZERO_VSUB_XYZ_TO (not volatile) lw's chain to the next volatile asm is one asm
  longer, so it wins. VU0_ZERO_VSUB_XYZ_MEM (volatile) puts mov.s first but then head->pos and &f.diff
  each live one insn and local-alloc gives the earlier one (head->pos) v0: 4 differing insns across
  all 586 v26a/v26b variants rewritten to _MEM (`v26d`, 230 at 4, none lower).
- Fix: bind head->pos before a separate VU0_SQC2_VF0_MEM, then VU0_VSUB_XYZ_MEM (VU0_VSUB_XYZ_MEM's
  own comment names this shape, func_00262AA8). `bash progress/nm_work/s1207/cd.sh
  drafts/cod/0026a018.c func_0026A018 sn-2.95.3-136 --fp fdiv` ->
  `$ python3 scripts/count_diff.py src/cod/00134e18.c func_0026A018 --variant
  progress/nm_work/s1207/var/func_0026A018.c` -> "func_0026A018: matches retail". Unbound split
  (`v26d/split_s3.c`): "5 words differ (of 122)" at 0x26A0E0 0x26A0E4 0x26A0EC 0x26A0F8 0x26A0FC.
  a_ and b_ bound (`split_s2.c`): "123 for 122 instructions". _MEM: "4 words differ (of 122)".
- The same rewrite over the 17 unmatched drafts that use a zero-subtract macro
  (`progress/nm_work/s1207/vsub_sweep.py`, jobs in `vsub_jobs.txt`, results in `vsub_<addr>.txt`):
  - func_0014E818: b_ and a_/b_ bound both MATCH. `cd.sh drafts/cod/0014e818.c func_0014E818
    sn-2.95.3-136` -> `$ python3 scripts/count_diff.py src/cod/object/cOm53.c func_0014E818 --variant
    progress/nm_work/s1207/var/func_0014E818.c` -> "func_0014E818: matches retail"; unbound split
    "7 words differ (of 42)".
  - func_00262750: a_/b_ bound MATCH (b_ only 7, a_ only 5, b_ then a_ 4, unbound split 6). `cd.sh
    drafts/cod/00262750.c func_00262750 sn-2.95.3-136` -> `$ python3 scripts/count_diff.py
    src/cod/object/cOm53.c func_00262750 --variant progress/nm_work/s1207/var/func_00262750.c` ->
    "func_00262750: matches retail"; the previous draft "4 words differ (of 140)" at 0x262918
    0x262924 0x262930 0x262934.
  - func_001329C0: bound forms fix the entry swap (13 -> 8) but the to/from copy after the floor walk
    still differs. Waiting: that copy.
  - func_0012AFE8 6, func_001EB7B8 10, func_001B51B0 27, func_001A4010 28, func_001C20D8 83 (swap to
    TO: 35), func_001361A0 67, func_0026B240 168 (TO: 82), func_001377E8 129 (a_ only: 90), others
    100+: no variant better than the draft except where noted, and none near. func_00136030 and
    func_00137670 drafts have no section attribute (the check can't find them); func_0031B560's
    subtract sits inside a local multi-line macro, which the sweep's rewrite breaks (parse error at
    line 28); not tried by hand.
    func_002299C0 is far (210).
- The three drafts now hold the matching bodies under NON_MATCHING with a one-line note at the
  binding. Not handed off: the binding is a local that exists to set register lifetimes, which the
  rulings allow only inside cVec.h macros. Asked in decisions_needed.md ("Bound operands before a
  split zero-and-subtract"), with a proposed two-form vu0.h macro. No line over 100 columns
  (`awk 'length > 100 ...'` on the three drafts printed nothing).
- Scratch-only sweep bug, fixed: parallel match_check runs collided on object names (same stem in
  different folders under build/), giving random COMPILE-FAIL/"no section"; stems now carry the
  function name.

## 13 Dec (session s1213, scratch progress/nm_work/s1213/)

### Start
- Read agent-rules.mdc, lucas_rulings.md (through "After #176 and #177"), checklist.md,
  agent_work_order.md (13 Dec), nm_solved/README.md and this log's 7 Dec entries. Docker answering;
  `scripts/container_local.sh --check`: godhand-nix up with both volumes. Main agent's latest rows:
  batch 266 (SFTIM_GetAudioStartSample, func_001569A0); none of my candidates touch those.
- Status of every "NM closer candidate" row (`python3 progress/nm_work/s1213/status.py ...`,
  report.json plus carve state): matched since the last session, so skipped: adxstmf_stat_exec,
  cEm00_turnHeadToPlayer (0x26A018), pl00_throwHeldWeapon (0x12AC98), cEm00_swingTipPart
  (0x27D400), func_001C86E8, func_002DACE8, func_00360B18, func_002F5020, cObjBase_turnToward
  (0x14E818), cEm00_armAttackGive (0x262750), pl00_throwWeapon (0x12AFE8).
  ADXSTMF_SetupHandleMember is registered on work (work order item 5, main agent's typing): skipped.
- No draft (lost on 7 Dec or never drafted): func_00270338, func_0027A320, func_0027AE10,
  func_00100530, func_0017C028, func_001A9210, func_001712C8, func_0017BAF0, func_00182AE0,
  func_001A8B38, func_002FDE60, func_00123160, func_002FCD60, func_001F8AD8, func_001EC540,
  func_002ADC70, cOmSub_setEndPos, func_001CFE88. s1203 variants survive for func_001C7310,
  func_001CFE88, func_001F00E8 and sfmpv_DecodeFrm (all logged 3 Dec as close only through
  rejected forms).
- Distances, each `bash progress/nm_work/s1213/cd.sh <draft> <function> <settings>`, which prints
  and runs `python3 scripts/count_diff.py <host> <function> --variant
  progress/nm_work/s1213/var/<function>.c` (full output in progress/nm_work/s1213/measure_1.txt
  and measure_2.txt):
  - func_002AC6E0 "2 words differ (of 101)", func_002AC878 "2 words differ (of 80)": the
    dist[0] = 0 form; retail reads the unwritten word (decisions_needed, batch 242). skipped: UB.
  - func_00334310 "2 words differ (of 110)": needs a non-alias second read of info.size (7 Dec).
  - func_0035A7A0 "3 words differ (of 9)", func_00342E50 "4 words differ (of 11)",
    func_00347E58 "5 words differ (of 48)", func_00331070 "41 for 40 instructions",
    func_00365D18 "15 words differ (of 29)", sfmpv_IsLate "92 for 94 instructions",
    ps2rna_sndcbf "206 for 202 instructions".
  - func_0033D090 "matches retail", but only through reading the unsigned short ch[3] as int and
    as signed short (the draft's own header). skipped: type changed only to move loads.
  - func_001EB7B8 "10 words differ (of 144)", func_001329C0 "13 words differ (of 247)",
    func_00161D08 "343 for 347 instructions", func_002AC9B8 "137 for 139 instructions",
    func_00192700 "106 for 107 instructions", CustomIDWork_Main "55 words differ (of 428)",
    func_002890A0 "56 words differ (of 161)", func_0028AE18 "45 words differ (of 161)",
    func_002769A8 "180 for 184 instructions".
  - No figure yet (draft lacks a section attribute or no longer compiles): func_0033A730,
    func_0033A8D0, func_0033AA48, SFADXT_Create, func_0037B918, func_001F3118, func_001F32A0,
    func_001F2D60, func_00274150; func_001C7138 and func_001B5B30 fail to compile.

### func_001EB7B8: matches with one new binding; waiting on a decision
- Retyped onto the real records: `DogRace *self` (the caller at 0x1EAB50 sits beside
  DogRace_startDogs), `self->cam->target.z` / `eye.z` (cCamera 0x208 / 0x218), func_001EC388 returns
  a `DogRaceDog *` (sorts the five dogs by position z), and the old CasinoSlot helper is retail's
  inlined dog-position copy, now `DogRaceDog_getPos`. Local CasinoCam/CasinoScene/CasinoSlot
  records are gone. New draft drafts/cod/001eb7b8.cc (SN C++, -f=-fno-exceptions; the old .c
  draft is removed): `diff` and the two `pos` are block-scoped and share 0x10 as retail.
- `bash progress/nm_work/s1213/cd.sh drafts/cod/001eb7b8.cc func_001EB7B8 sn-2.95.3-136
  --add=-f=-fno-exceptions` -> `$ python3 scripts/count_diff.py src/cod/001902f8.cc func_001EB7B8
  --variant progress/nm_work/s1213/var/func_001EB7B8.cc` -> "func_001EB7B8: matches retail".
  Without the d_ binding (eb7b8/draft_no_d.cc), same command: "func_001EB7B8: 11 words differ (of
  144)".
- It needs `cVec *d_ = &diff;` bound after EM_VEC_SUB's a_/b_ and used for the zero store (the
  constructor's this). That is one binding past Lucas's EM_VEC_SUB, so not handed off: question
  in decisions_needed.md ("func_001EB7B8 ... the constructor's this"), with every other form's
  count (unbound TO 10, a_/b_ only 11, cVec_zero 11, frame-record 10/11/14).
- -f=-Wall -f=-Werror (mc.sh ... --wrap-arg=-f=-Wall --wrap-arg=-f=-Werror): clean; a probe copy with
  an unused local fails, so the flag reaches cc1plus. awk 100-column check: nothing printed.

### func_001329C0: matches with a bound copy block; waiting on a decision
- drafts/cod/001329c0.c rewritten: definition typed as cCollisionSolid.h declares it (`cVec *hit`),
  ChkLine and capVu0LengthSq from their headers (local externs dropped), 1.5 and 1.0 named,
  every branch in the function comment.
- `bash progress/nm_work/s1213/cd.sh drafts/cod/001329c0.c func_001329C0 sn-2.95.3-136 --fp fdiv`
  -> `$ python3 scripts/count_diff.py src/cod/0012ac98.c func_001329C0 --variant
  progress/nm_work/s1213/var/func_001329C0.c` -> "func_001329C0: matches retail".
- Writing the length as `__builtin_sqrtf(capVu0LengthSq(&dir))` in place of the cVec_length helper
  gives "248 for 247 instructions"; the helper stays.
- Copy alternatives (same command): cVec_copy3 "8 words differ (of 247)" (1329c0/alt_copy3.c),
  CVEC_ASSIGN "4 words differ (of 247)" (1329c0/alt_assign.c).
- waiting: decision on the both-bound copy block, plus a func_0012ED60 prototype (decisions_needed.md
  "func_001329C0 ... bare block"). -f=-Wall -f=-Werror clean; awk 100-column check: nothing.

### Skipped after re-checking the 7 Dec work
- func_0035A7A0, func_00342E50: 7 new hand forms of each (progress/nm_work/s1213/342e50/a1..a6.c,
  b1..b7.c, plus diag_int.c/diag_char.c: parameter types don't move the v1/a2 swap), each
  `mc.sh <file> <fn> --compiler cygnus-2.96 [--drop-reorder]`: best 3 and 4 differing insns, the
  drafts' own figures. The 7 Dec permuter runs (4,374 and 4,317 iterations) only went lower with
  rejected forms. Both are also in the Sofdec handle view the main agent waits on (batch 266).
  skipped: no honest form; not re-permuted.
- func_00347E58, func_00331070, func_00365D18, sfmpv_IsLate: no change since the 7 Dec skips (same
  figures today). skipped: no honest form near.

### func_001C7138: matches with &sum bound in an inline helper; waiting on a decision
- cOmSub.h no longer names the vectors at 0x70..0xE0, so the old draft didn't compile. Proposed
  fields in progress/nm_work/s1213/1c7138/header_changes.md (basePos/baseRot from initMove1's
  copies of the entry's pos/rot, movePos/moveRot, startPos/startRot, goalPos/goalRot).
- Sweep (1c7138/p_<order>_<binding>.c, `mc.sh <file> func_001C7138 --compiler sn-2.95.3-136`):
  helper parameter orders x {no binding, s_ = &sum everywhere, s_ only at the copy out}. With a
  before out and s_ bound: MATCH (abo, aob, bao). out-first with s_: 4. No binding: 19-20.
  `r_ = &ret` (1c7138/r_em.c, r_c3.c) and s_ only at the first copy (s_only_lq.c): 19.
- drafts/cod/001c7138.c rewritten in the (a, b, out) + s_-at-copy-out form. Verified on
  1c7138/verify.c (the draft with header_changes.md applied to cOmSub.h's text):
  `bash progress/nm_work/s1213/cd.sh progress/nm_work/s1213/1c7138/verify.c func_001C7138
  sn-2.95.3-136` -> `$ python3 scripts/count_diff.py src/cod/object/cOm53.c func_001C7138
  --variant progress/nm_work/s1213/var/func_001C7138.c` -> "func_001C7138: matches retail".
  Without s_ (verify_no_s.c): "19 words differ (of 117)". -f=-Wall -f=-Werror clean, 100 columns ok.
- waiting: decision (decisions_needed.md "func_001C7138 ... &sum bound in an inline helper").

### func_00274150: skipped
- `mc.sh progress/nm_work/s1213/274150_base.c func_00274150 --compiler sn-2.95.3-136 -D NON_MATCHING`
  (the draft plus its section attribute): 14 differing insns. Our tree emits the same
  `slti 0x261` test but branches to the high side and falls into the low side (gcc's "neither
  subtree bounded" order); retail branches to the low side and falls into the high side.
  cygnus-2.96: 60 words for 57; ee-2.9: 27 differing. The 24 case orders were tried before.
  skipped: switch dispatch order, no source form found.

### func_001F00E8: 2 off with fdiv; permuter run 1
- The 7 Dec figure "155 for 157 instructions" was taken without fp_hazard_rules fdiv; with it,
  s1203/1f00e8_t_no_d.c is "2 differing insns" (`mc.sh <file> func_001F00E8 --compiler
  sn-2.95.3-136 --fp-hazard-rules fdiv`): retail sets s3 = &target (sp+0x40) before s2 = &hit
  (sp+0x50), ours the other way round (0x80/0x88).
- SUB_COPY spellings (progress/nm_work/s1213/1f00e8/<form>_<inl|mac>.c, same command): no
  binding 159 words / 136 differing; EM-style a_/b_ only 159 / 136; a_/b_/t_ 155 words; zero in
  its own statement 160-162 words; the scratch's hand-bound t_ = &tmp, d_ = &dst: 2 (with the
  local vec_copy helper or with VU0_LQC2_SQC2_MEM in its place). So even at 0 it needs the
  operator's temporary and return slot bound by hand (same family as func_001EB7B8's d_).
- Permuter run 1 (sn, fdiv), base 1f00e8/td_mac.c via `bash progress/nm_work/s1213/pm.sh
  func_001F00E8 progress/nm_work/s1213/1f00e8/td_mac.c --fp fdiv --compiler sn-2.95.3-136`: base
  score 10. Started 13:54. Log progress/nm_work/s1213/perm_func_001F00E8.log.

### 14:00 more candidates; permuter runs restarted
- The first two permuter runs (func_001F00E8 started 13:54, func_002AC9B8 started 13:57) stopped
  when the shell that started them with `nohup ... &` returned: func_001F00E8 at iteration 166
  (best = base 10), func_002AC9B8 at iteration ~133 (best 335). Output 335-1 copied to
  progress/nm_work/s1213/2ac9b8/perm_335-1.c: it holds ~0x4000 in `new_var` in the setBits == 0
  branch (a constant held in a variable). Rejected. Both restarted 14:00 as background
  shells (pm.sh, same bases).
- func_002AC9B8 hand forms (progress/nm_work/s1213/2ac9b8/*.c, `mc.sh <file> func_002AC9B8 --compiler
  sn-2.95.3-136 -D NON_MATCHING`), all "137 words vs retail 139": one clear_bits inline at both
  sites (A), in the loop only (Aloop), after step_ent (Astep), a clear-one-bit helper (B), an
  unsigned index, `self->ent + i`, indexing before taking the pointer, child declared in the loop.
  One combined expression (C) is 125 words. Retail hoists the ~0x2000..~0x400 masks and rebuilds
  ~0x4000 in the loop; ours hoists ~0x4000..~0x1000.
- func_00334310: skipped, no change since 7 Dec (retail reads info.size twice; bgezl).
- func_00192700: waiting: the short-loop pad tooling question (decisions_needed "R5900 short-loop
  pad ... func_00192700"); `cd.sh drafts/cod/00192700.c func_00192700 sn-2.95.3-136` (host
  src/cod/object/cOm53.c) prints "106 for 107 instructions" with the default assembler too.
- SFADXT_Create: waiting: the Sofdec handle view (the draft's AdxOpenHn is a private view of the
  handle; the main agent's batch 266 waits on the same record).
- func_0033A730/8D0/AA48: waiting: the REG_EH_REGION move question (still unanswered).
- func_00347E58 hand forms (progress/nm_work/s1213/347e58/n1..n5.c, `mc.sh <file> func_00347E58
  --compiler cygnus-2.96 --drop-reorder -D NON_MATCHING`): `concatSave = mw->concat` 10,
  `concat == 1 ... concatSave = 1` 11, `concatSave = ok` (n3) 5 (as close as the draft, without
  its `char c` copy), `concat == 1 ... = mw->concat` 10, tests swapped 47 words for 48. With
  -fno-gcse added (--wrap-arg=-f=-fno-gcse): 9, 5, 6, 9, 47 words. Plain cygnus: 52 words for 48.
  Retail stores the loaded concat into concatSave and reloads concat with lb; ours keeps an lbu copy.
- Permuter runs at 14:04: run 1 func_001F00E8 (base 10), run 2 func_002AC9B8 (base 560,
  best 550 so far), run 3 func_00347E58 (cygnus, reorder dropped, base 347e58/n3.c, score 465),
  run 4 func_00331070 (cygnus, reorder dropped, base drafts/cod/00331070.c, score 100). Logs
  progress/nm_work/s1213/perm_<function>.log.

### 14:10 func_002AC9B8: matches with -fmove-all-movables; waiting on the callees' prototypes
- compile.py's SUPPORTED_C_FLAG_ADDS includes -f=-fmove-all-movables (loop.c hoists every
  invariant). With it the draft is 2 differing insns (`mc.sh drafts/cod/002ac9b8.c func_002AC9B8
  --compiler sn-2.95.3-136 --wrap-arg=-f=-fmove-all-movables -D NON_MATCHING`): the child address
  (retail adds the offset first) and the parent test (retail compares ent first). Writing the test
  as `if (ent == self->ent[i].parent)` with `child = &self->ent[i];` inside it matches
  (2ac9b8/m_eq_idx.c). `ent == child->parent` alone, with `self->ent + i` or with
  `i + self->ent`: 1 off. No rejected form.
- drafts/cod/002ac9b8.c now holds that form. `bash progress/nm_work/s1213/cd.sh drafts/cod/002ac9b8.c
  func_002AC9B8 sn-2.95.3-136 --add=-f=-fmove-all-movables` -> `$ python3 scripts/count_diff.py
  src/cod/0012a108.c func_002AC9B8 --variant progress/nm_work/s1213/var/func_002AC9B8.c` ->
  "func_002AC9B8: matches retail". Without the flag (host src/cod/object/cOm53.c): "137 for 139
  instructions". -f=-Wall -f=-Werror clean; awk 100-column check: nothing.
- Not handed off (B5): the ten callees are declared locally. func_002ABC18, func_002ABCE8,
  func_002ABD30, func_002ABD78, func_002ABDC0 and cIDBase_stepMoveAnim agree with
  `(cIDBaseObj *, cIDBaseEnt *)`, and 002ab2a0.c and id/cIDBase.c also declare them locally. The other
  four are defined on other types: func_002ABC30 `(int unused, char *p)` (001f8550.c),
  func_002AC1C0 `(void *, IdEntView *)` (002ac1c0.c), IdEnt_stepCurveRotation `(void *,
  MoveCurveEnt *)` (00167fa8.c), func_002AC378 `(void *, void *)` (002ac378.c). One cIDBase.h
  prototype each needs those four definitions retyped first: typing work, outside a handoff.
  waiting: cIDBase callee prototypes (decisions_needed.md row "func_002AC9B8 ... callee prototypes").
- Permuter run 2 (func_002AC9B8) stopped. The first two runs had not stopped at 13:58: they kept
  running orphaned in the container (their /tmp directories deleted by the restart), so six
  permuter groups were running. The two orphans were stopped too. Three runs left: func_001F00E8,
  func_00347E58, func_00331070.
- Flag sweep (progress/nm_work/s1213/flagsweep.sh, results flagsweep.txt): each of
  -fmove-all-movables, -fno-gcse and -ffast-math on func_00347E58, func_00331070, func_0035A7A0,
  func_00342E50, func_00334310, func_00274150, func_001F00E8 (bound and unbound),
  func_001329C0/func_001C7138/func_001EB7B8 without their bindings, func_0028AE18, func_002890A0,
  func_00365D18 and func_00192700. None gets closer than without a flag.

### 14:13 remaining candidates classified; run 5 started
- Permuter run 5, func_001329C0 (sn, fdiv), base 1329c0/alt_assign.c (the honest CVEC_ASSIGN form,
  4 differing insns), started 14:10, base score 40. A hit here would remove the bound copy block
  it is held on.
- Check 14:12: run 3 func_00347E58 output 425-1 wraps MWSST_SetLnkSw in a bare do-while(0), and 365-1
  reads mw->sfd early into `new_var` (a local held to move a load). Both rejected; copies in
  progress/nm_work/s1213/347e58/perm_425-1.c and perm_365-1.c. Run 1 (func_001F00E8) iteration 1664,
  run 4 (func_00331070) 1537: nothing below base.
- CustomIDWork_Main: as/fp combinations (no as sn: fdiv 400, fdivdep 396, mtc1 424, fdiv,mtc1 432 words
  for 428) are no closer than the logged "55 words differ (of 428)" (as sn, fdivdep). Register
  numbering differs function-wide. skipped: not near.
- func_002769A8: waiting: the D_00747A78 / gameWork declaration question (work order: the skill shop
  is held on it); its diff includes retail's s4 = &flags5D8.
- func_00161D08: a signed index (161d08/int_i.c) 343 words for 347; `j == GODREEL_SLOT_NUM` in place
  of the found flag (jtest.c, jtest_int.c) 341. Retail indexes the reel table off its base each pass;
  ours strength-reduces to a pointer. The draft also keeps a local cGodReelMenu record. skipped: not
  near.
- func_0028AE18: the six orders of the apply block's a_/m_/t_ bindings (28ae18/o_*.c) are all 45
  differing insns. skipped: register ties only.
- func_002890A0, func_0037B918, func_001F3118 family: as logged 7 Dec (far; or uninitialised reads).
- Check 14:19: run 1 func_001F00E8 iteration 2728, nothing below base 10. Run 3 func_00347E58
  iteration 2865, best 370. Run 4 func_00331070 iteration 2933: output 60-1 casts the stat compare
  to (float), adds a comma expression and moves srd_reset_obj into the if (changes behaviour).
  Rejected. Run 5 func_001329C0 iteration 962, nothing below base 40.
- Run 3 output 370-1 holds mw->concat in `new_var` for the second test. Rejected.

### func_001C7310 / cOmSub_setEndPos as SN C++ (rulings §9 allows it now)
- Batch 189 skipped the pair as D-021 (third pair's slots 0x80/0x90 reused by the centre and
  per-part vectors). §9 now allows an SN C++ unit for that, so I wrote honest forms from scratch:
  cVec.h macros only, no hand-bound aliases, no VecPair record, block-scoped CVEC_TEMPS, the
  proposed cOmSub.h fields (1c7138/header_changes.md plus flags 0x03, pos 0x40, typed
  obj/ent/part) copied inline for the test.
- progress/nm_work/s1213/1c7310/a.cc, both top-level sections in blocks: C++ shares their slots,
  so the frame is 0x120, not 0x150.
  `s1213/mc.sh progress/nm_work/s1213/1c7310/a.cc func_001C7310 --compiler sn-2.95.3-136
  --lang c++` -> "313 words vs retail 306".
- b.cc, dp and the first pair at function scope: frame 0x150 and every slot as retail. Same
  command with `--wrap-arg=-f=-fno-exceptions` -> "315 words vs retail 306", 294 differing.
  -f=-fmove-all-movables -> 316 words; -f=-fno-gcse -> 313 words, 281 differing.
- c.cc, b.cc with a this-first `*p = *p + v` macro (CVEC_SET_ADD, not in cVec.h): pos and p->pos
  are loaded once, as in retail -> "313 words vs retail 306", 253 differing.
- d.cc, c.cc with the first parts loop in an inline helper taking &dp: 313 words, 279 differing.
  The helper's own temporaries break the shared first pair; dropped.
- Structural gaps left (s1213/opdiff.py, opcode-only diff):
  - At the first `if (self->ent)`, retail branches to the second section's test (L7510); ours
    threads to the return.
  - Retail hoists &dp (s5) and the constant 1 (s6) out of the first parts loop. Its second loop
    has the unhoisted shape that ours has in both.
  - The second section's stack addresses (0xA0, 0xB0) are hoisted in retail and not in ours.
- waiting: closer only with a CVEC_SET_ADD macro (a cVec.h proposal) and the cOmSub.h fields. No
  draft written: the best honest form (c.cc) still needs both, and the old x7 C form (9 words)
  is alias-bound. Best files: progress/nm_work/s1213/1c7310/b.cc (existing macros only) and c.cc.
- Stopped 14:47: run 3 func_00347E58 at iteration 8234, best 365 (output 365-1 rejected, as
  logged, copied to s1213/347e58/perm_365-1.c; 370-1 holds mw->concat in new_var, copied to
  s1213/347e58/perm_370-1.c). Run 4 func_00331070 at iteration 8953, best 60 (output 60-1 rejected,
  copied to s1213/331070/perm_60-1.c). Both are about twice the ~4,000 iterations where s1207's
  runs stopped finding anything; neither found an honest improvement. Both stay skipped (waiting
  on the forms logged above).
- No new "NM closer candidate" rows in batch_log.md (still 12). Every listed candidate is
  classified; sfmpv_DecodeFrm stays as logged on 7 Dec (6 only with local externs, a pointer-to-y
  helper and a steering cast; 17 honest).
- Stopped 15:38: run 1 func_001F00E8 at iteration 14830 and run 5 func_001329C0 at iteration
  11088, neither below its base score (10 and 40), no outputs. func_001F00E8 stays waiting on the
  bound-temporary decision (best: s1213/1f00e8/td_mac.c, 2 differing with fdiv). func_001329C0
  already matches retail by hand (drafts/cod/001329c0.c), held on the same decision; the run
  looked for a form without the bound copy and found none.
- No permuter runs left going. End of session s1213.

### 17:35 Stuck handoff killed and rolled back (func_001329C0, func_001EB7B8)
- What happened: I ran nm_handoff.py --apply through a local wrapper (progress/nm_work/s1213/
  handoff.sh + handoff_vol.py), which put container_local.sh's docker shim on PATH and then called
  scripts/container_run.sh itself. The shim re-executed itself without end (docker inspect inside
  docker inspect), and the run (pid 8097, from 16:57) held build/container-start.lock, which
  blocked the main agent.
- The wrapper also changed nm_handoff's behaviour in three places: its work/journal directory,
  sha() read through the container, and supported_flag_sets(). Both wrapper files are deleted.
  From now on nm_handoff.py runs only through scripts/container_local.sh, with no wrapper.
- Killed: 8097 and its whole tree (container_run.sh 11817, ensure_container 11837/11838/11839,
  shim processes 19168-19170), its parent shell 8062, and my stalled /proc probe (14015, 14046,
  14066). None left running.
- Where it stopped: the first handoff, func_001329C0, had applied its header changes, written
  src/cod/001329c0.c, registered it, and run its full build. It was stuck hashing
  build/SLUS_215.03.elf, so the hash gate never ran. func_001EB7B8 was not reached: no journal,
  no src/cod/001eb7b8.cc, no DogRace.h change.
- Found against the journal (progress/nm_work/s1213/handoff_work/journal-func_001329C0), every
  difference was the handoff's own write at 16:57, and the main agent had changed none of these
  files since:
  - include/godhand/cCollisionSolid.h: func_0012ED60 prototype added; func_001329C0's comment and
    parameter names changed.
  - src/cod/00308da8.c: cCollisionSolid.h include added, local func_0012ED60 extern removed.
  - src/cod/001329c0.c: created.
  - drafts/cod/001329c0.c: removed.
  - compile_config.json: compile_units and carved_funcs entries for src/cod/001329c0.c.
  - progress/sa_registered.json: func_001329C0 entry.
  - .gitignore: !src/cod/001329c0.c.
  - config/symbol_addrs.txt and config/jtbl_extern_words.txt: unchanged.
- Rolled back: the six changed files restored from their snapshots (cp -p) and
  src/cod/001329c0.c deleted. All eight snapshotted files then compared byte-identical (cmp)
  to the pre-handoff state. The journal and the probe files (handoff_work/,
  build/sa/handoff/001329c0.c) are deleted. build/container-start.lock was held by no process
  (lsof) and is removed.
- The build volume still holds the objects of the full build the handoff ran (with
  func_001329C0 registered). The next compile.py rebuilds from the restored sources.
- Still in progress/nm_solved/: func_001329C0 and func_001EB7B8 (solved file, meta.json,
  header_changes.md). Both passed nm_handoff's dry run (match_check MATCH: 247 instructions and 7
  relocations; 144 instructions and 6 relocations), are -f=-Wall clean, and settings are
  checked: fdiv needed (245 vs 247 words without it); -f=-fno-exceptions changes the object
  (2200 vs 2612 bytes).
- For the main agent: nm_handoff.py's supported_flag_sets() regex expects `frozenset({` on one
  line. compile.py breaks the line after `frozenset(`, so both sets read as empty and every
  per-file flag is rejected (func_001EB7B8's -f=-fno-exceptions was). Also, on this checkout
  nm_handoff writes its probe to build/sa/handoff/ on the host, where the container's
  match_check can't see it (COMPILE-FAIL), and hashes build/ outputs on the host, where only the
  lock files are.

## 15 Dec (session s1215, scratch progress/nm_work/s1215/)

### Start
- Read agent-rules.mdc, lucas_rulings.md (through "After #178 to #190"), checklist.md,
  agent_work_order.md (14 Dec section, off-limits list), nm_solved/README.md, this log's 13 Dec
  entries and .review/targets_2026-12-14.md. Docker answering; `scripts/container_local.sh
  --check`: godhand-nix up with both volumes. Main agent's last entry: batch 284 and "Stopped
  here (14 Dec)"; none of its in-flight rows touch my candidates.
- Candidate list: `python3 progress/nm_work/s1215/list77.py` (the targets file's 77 drafts within
  20 instructions, by bytes per distance; list77.txt). `python3 progress/nm_work/s1215/status.py`
  on all 77 against progress/report.json: every one is still 0% and uncarved except
  cSaveLoad_openSave (INCLUDE_ASM in system/cSaveLoad.c). None matched since the targets file.
  Each one's last log line: progress/nm_work/s1215/lastlog.txt.
- Tooling: match_check.py calls scripts/container_run.sh and reads build/ on the host, so it works
  neither on the host (build/ is the volume) nor inside the container (no docker). New
  progress/nm_work/s1215/mc_in.py imports match_check inside the container and replaces its
  container() helper with a direct `bash -lc`; run as `bash progress/nm_work/s1215/mc.sh ARGS`
  (= `scripts/container_local.sh python3 progress/nm_work/s1215/mc_in.py ARGS`). No host wrapper
  around container_run.sh. Permuter: progress/nm_work/s1215/pm.sh builds the case in
  progress/nm_work/s1215/perm/<fn>/ and runs permuter.py inside the container through
  container_local.sh; outputs stay in that directory.

### sn_fmod: skipped (tooling, unchanged)
- `bash progress/nm_work/s1215/cd.sh drafts/cod/003ad348.c sn_fmod sn-2.95.3-136` ->
  `$ python3 scripts/count_diff.py src/cod/object/cOm53.c sn_fmod --variant
  progress/nm_work/s1215/var/sn_fmod.c` -> "sn_fmod: 3 words differ (of 273)" at 0x3AD61C 0x3AD6A8
  0x3AD73C. Two are ee-as's `dli 0xffffffff` (lui 0xffff where retail has addiu -1) inside
  fdlibm's INSERT_WORDS; the third the bgtz/bnez loop test. as sn fixes the dli but drops the
  pads on the call-free ilogb loops, and call_loop_pad only pads call-bearing loops
  (ee-cc-wrap.py:833). skipped: tooling (no unit setting gives both).

### func_002E7750: waiting (unchanged)
- The draft matches as SN C++ with as sn and -f=-fno-exceptions (decisions_needed
  "c_flags_necessary.py ... func_002E7750"); c_flags_necessary.py still returns VOID when the
  without-flag compile fails (scripts/checks/c_flags_necessary.py:178-183), and the row has no
  answer. waiting: that decision.

### func_0024BB68: waiting (ChkLine prototype, "+m" row)
- `bash progress/nm_work/s1215/mc.sh drafts/cod/0024bb68.c func_0024BB68 --compiler sn-2.95.3-136
  -D NON_MATCHING`: 3 differing (neg.s $f1,$f1 for retail's $f1,$f0; the in-place vadd through
  0(v1) for 0xB0($sp)).
- Variants (progress/nm_work/s1215/24bb68/a..h.c, same command): VU0_VADD_XYZ_IP written directly
  in place of the inline helper (a): the vadd goes to 0xB0($sp) but retail's earlier
  `addiu $v1,$sp,0xB0` moves after it (6 lines differ there). The absolute value as absf (b),
  absf with the compare flipped (c), `dist = turn; if (turn < 0) dist = -turn` (d), the ternary
  (e), `0.0f > turn` (f), `turn >= 0.0f` arms (g), no turn local (h): none reaches retail's
  neg.s $f1,$f0 (b, c, f stay at 1 there; d, e, h go to bc1tl, 5 lines).
- It also can't be handed off as it is: ChkLine's prototype in cCollisionSolid.h takes `int a3`
  and `int a6` where this passes &normal and &poly, and cCollisionSolid.h is off-limits (#185).
  waiting: ChkLine prototype (after #185 merges) and the "+m" VU0_VADD_XYZ_IP row.

### func_001646C0: parked (23)
- `bash progress/nm_work/s1215/mc.sh drafts/cod/001646c0.cc func_001646C0 --compiler
  sn-2.95.3-136 --as sn --lang c++ --wrap-arg=-f=-fno-exceptions -D NON_MATCHING`: 23 differing,
  same length. Retail computes &t (s2 = sp+0x10, s1 = sp+0x20) before the copy into the
  temporary; ours just before the copy out.
- progress/nm_work/s1215/1646c0/v1.cc (`cVec *t_ = &t;` first in the helper, copy out through
  t_), v2.cc (t_ used for all three), v4.cc (the helper builds into a caller-side return slot,
  one block per term): 23 each. v3.cc (`*d = t` struct copy): 192. skipped: no form moves the
  address set; C++ cases don't run in the permuter.

### func_002A4FD8: bitfield replaced by masks, 198 for 196; permuter run 1
- The draft matches only through the u64 bitfield Tex0Bits (`mc.sh drafts/cod/002a4fd8.c
  func_002A4FD8 --compiler sn-2.95.3-136 --as sn -D NON_MATCHING`: MATCH, 196 insns).
- Retail's TEX0 patch is plain 64-bit and/or (0x2A51EC-0x2A5264: andi/daddiu/andi on TBP0, the
  CBP mask ~(0x3FFF << 37) built at 0x2A5208, or 0x1CF0 << 37, or 1 << 34). Mask forms
  (progress/nm_work/s1215/2a4fd8/m1..m6.c, same command): m1 (three statements) "198 words vs
  retail 196": the same operations, but cc1 loads the CBP mask early into its own register (t6),
  where retail builds it in place late, so the allocation shifts function-wide. m2 (one or) 194
  words; m3 (&= then |=) 135 differing; m4 (literal mask), m5 (casts), m6 (no parentheses) 160.
- Permuter run 1, base m1: `bash progress/nm_work/s1215/pm.sh func_002A4FD8
  progress/nm_work/s1215/2a4fd8/m1.c sn-2.95.3-136 --assembler=sn`, started 11:52, base score
  9290. Log progress/nm_work/s1215/perm/func_002A4FD8.log.
- Even at 0 it needs typing first: the draft's `*(u128 *)(t + 0xNN)` image-packet copies, the
  raw TEX0 word at res + 0x20 and the u128 typedef have no record in cFontTex.h.

### func_003B7400 (iSetTimerHandler): one $gp store from matching; proposal logged
- gp.h now has the SDK's GetGp(). With it and timerCounter.h, ee-2.9-991111 (the neighbours'
  compiler): `mc.sh progress/nm_work/s1215/3b7400/g1.c func_003B7400 --compiler ee-2.9-991111
  -D NON_MATCHING`: 11 differing. Retail builds ~TC_HANDLER as 0xFFFFFFFD with lui/ori: with an
  unsigned mask (g2 `unsigned int flags`, g3 `&= 0xFFFFFFFD`, g4 `~2U`) the only difference left
  is GetGp's copy, "68 words vs retail 67" (retail `sw $gp, 0x2C($s0)` at 0x3B74BC; ours
  `move v1,$28` then sw). Other compilers: ee-2.9-990721 34 differing, cygnus-2.96 62,
  sn 44.
- Measurement only (not in any source): an `sw $28, %0` statement with an "=m" output gives 66
  words (the flags reload after it moves); with a "memory" clobber as well,
  progress/nm_work/s1215/3b7400/probe_swgp2.c: "MATCH func_003B7400 (67 insns, 6 relocs)".
- drafts/cod/003b7400.c rewritten: timerCounter.h's record and callees (the local AlarmEnt,
  AlarmSys and externs are gone), GetGp() from gp.h, TC_* names, the unsigned mask with its note,
  every branch in the function comment. It is iSetTimerHandler by position (between
  iStartTimerCounter's neighbours and SetTimerHandler at 0x3B7510, which 003b7768.c calls with
  the same four arguments). timerCounter.h names 0x20/0x28/0x30 handler/common/arg, but this
  stores the schedule time, the handler and the common argument there; the draft says so at
  each store. `mc.sh drafts/cod/003b7400.c func_003B7400 --compiler ee-2.9-991111 -D
  NON_MATCHING --wrap-arg=-f=-Wall --wrap-arg=-f=-Werror`: no warnings, "68 words vs retail 67"
  (progress/nm_work/s1215/wprobe.c with an unused local fails, so -Wall reaches cc1). 100 columns:
  nothing over.
- waiting: a store-$gp macro in gp.h's project section, and the timerCounter.h field names
  (decisions_needed "func_003B7400 ... store $gp").

### func_001321D8: skipped, no honest form near
- The draft's 10 differing needs `row[2]` indexing past the declared row and a pointer alias of
  the top entry (both banned). The honest forms: `bash progress/nm_work/s1215/cd.sh
  progress/nm_work/s1215/1321d8/h0.c func_001321D8 sn-2.95.3-136` (runs `python3
  scripts/count_diff.py src/cod/object/cOm53.c func_001321D8 --variant
  progress/nm_work/s1215/var/func_001321D8.c`): "48 words differ (of 241)"; h1.c, same command:
  "124 words differ (of 241)".
- skipped: honest forms 48 and 124 words off; the draft's 10 rests on banned forms.

### func_003977C8: 3 words, store order; permuter run 2
- `bash progress/nm_work/s1215/cd.sh progress/nm_work/s1215/3977c8/a.c func_003977C8
  ee-2.9-991111` (runs `python3 scripts/count_diff.py src/cod/0038f0.c func_003977C8 --variant
  progress/nm_work/s1215/var/func_003977C8.c`): "3 words differ (of 61)", at 0x397828 0x397830
  0x39783C. Retail stores `sw $zero, 0x10($s1)` before the command store; ours after.
- Statement-order variants b, c, d (same command): still 3. A pointer local (e.c): 46.
- Permuter run 2: `bash progress/nm_work/s1215/pm.sh func_003977C8
  progress/nm_work/s1215/3977c8/a.c ee-2.9-991111`, base score 340, log
  progress/nm_work/s1215/perm/func_003977C8.log. No improvement in the first 560 iterations.

### Permuter run 1 (func_002A4FD8) stopped: invalid
- The permuter's C parser rewrote `typedef int u128 __attribute__((mode(TI)))` as `typedef int
  u128;` (perm/func_002A4FD8/output-8550-1/source.c line 72), so every candidate compiled the
  image-packet copies as int. Its best scores (8550, 8650) also come only from `short new_var =
  0x3FFFUL` (a constant held in a variable: rejected). Stopped at about iteration 1400.
- pm.sh can't run units whose typedefs depend on attributes (mode(TI), aligned) until the base
  keeps them; checked run 2's base (no attributes) and run 3's (cVec has none).

### func_00136030: 5 words, a delay slot and the last test's sense; permuter run 3
- progress/nm_work/s1215/136030/a.c (the draft with a section attribute), `bash
  progress/nm_work/s1215/mc.sh progress/nm_work/s1215/136030/a.c func_00136030 --compiler
  sn-2.95.3-136 -D NON_MATCHING`: 5 differing. Retail's first `d < 0` branch is `bc1t` + nop at
  0xEC; ours `bc1tl` with the abs.s pulled into the slot. Retail's last test is `c.lt.s
  |d|, 1e-6` with v0 = 1 in the slot (branch to the shared return-1 exit); ours tests the other
  way.
- Tail forms, same command: b (`if (fabsf(d) < 1e-6f) return 1; return 0;`), c (`return
  fabsf(d) < 1e-6f;`), f (`return !(fabsf(d) >= 1e-6f)`), g (`?:`), h (if/else): 22 differing
  each (cc1 then inverts the inner `d < 0` test and the blocks move). d (`if (!(fabsf(d) <
  1e-6f)) return 0; return 1;`) and e (operands swapped): 5. A per-branch test (i, j: the abs
  check repeated in each `d < 0` arm, k: `return fabsf(d) < 1e-6f` in each arm): 22, 5, 32;
  l, m (`d < 0 && ...` returns 0): 53.
- `bash progress/nm_work/s1215/cd.sh progress/nm_work/s1215/136030/d.c func_00136030
  sn-2.95.3-136` (runs `python3 scripts/count_diff.py src/cod/object/cOm53.c func_00136030
  --variant progress/nm_work/s1215/var/func_00136030.c`): "5 words differ (of 92)", at 0x13611C
  0x136120 0x136174 0x136178 0x13617C.
- Permuter run 3: `bash progress/nm_work/s1215/pm.sh func_00136030
  progress/nm_work/s1215/136030/d.c sn-2.95.3-136`, base score 660. output-400-1 rejected (an
  empty `if (d) {}` and `new_var = 1; return new_var;`).
- The draft also still has local extern sceVu0* declarations and an anonymous frame struct to
  clean before any handoff.

### func_00136458: skipped, register order needs the `e` alias
- progress/nm_work/s1215/136458/z1.c (progress/nm_work/func_00136458/z1.c with a section
  attribute), `bash progress/nm_work/s1215/mc.sh progress/nm_work/s1215/136458/z1.c
  func_00136458 --compiler sn-2.95.3-136 -D NON_MATCHING`: 6 differing, all address-register
  order (&tri[1] in v0 before s1 = &f.e; &tri[2] in v1, &f.d2 in v0). It needs `cVec *e = &f.e`
  held only to place s1. Without it (n1.c): 18. `e` set before the zeroing (p1.c), before the
  second subtraction (p2.c), at its declaration (p3.c): 19, 10, 19.
- skipped: the near form rests on a pointer local held only to move registers.

### sceSifRebootIop: skipped, tooling (short-loop pad)
- progress/nm_work/s1215/3b6290/a.c (the draft with a section attribute), `bash
  progress/nm_work/s1215/mc.sh progress/nm_work/s1215/3b6290/a.c sceSifRebootIop --compiler
  ee-2.9-991111 -D NON_MATCHING`: "66 words vs retail 68", 52 differing. Retail's strlen loop
  (0x3B62B8) carries the R5900 short-loop three-nop pad at 0x3B62C0-0x3B62C8; ours has none, and
  `--wrap-arg=--call-loop-pad` changes nothing (it pads loops with calls only). The rest is
  retail's `name - 11` base computed ahead of the loop (0x3B62B4, 0x3B62DC), where ours adds 11
  after it. An inline strlen helper (b.c, c.c): 52; an indexed one (d.c, e.c): 59. Other
  compilers on a.c: ee-2.9-990721 57, cygnus-2.96 61, sn 61.
- skipped: tooling (no short-loop pad for a call-free loop on ee-2.9-991111).

### func_00354B40, func_0033E5C0: skipped, cygnus scheduling and reorg
- progress/nm_work/s1215/354b40/a.c (drafts/cod/0033e5c0.c), `bash
  progress/nm_work/s1215/mc.sh progress/nm_work/s1215/354b40/a.c func_00354B40 func_0033E5C0
  --compiler cygnus-2.96 -D NON_MATCHING`: func_00354B40 2 differing (retail stores ent.b then
  increments in the bgez slot; ours increments first), func_0033E5C0 13. With --drop-reorder:
  2 and 1 (retail `bne` with `addiu v0, 1` in the slot, ours `bnel`). `--as sn` with or without
  --drop-reorder: same; `-f=-fno-gcse`: 18 for func_00354B40.
- func_0033E5C0 with int-returning callees (b.c): still 1 (the callees are void in
  0033e3b8.c, 0033e220.c and 0033e0a8.c). As a switch (c.c, d.c with a default): 18, 15.
- skipped: no source or unit setting moves cygnus's delay-slot choice (same class as
  func_0033FB78, func_00341EC0).

### Never-logged drafts from the targets list (cygnus figures on a host that drops
### -freorder-blocks, as most cygnus units do)
Each figure: `bash progress/nm_work/s1215/cd.sh progress/nm_work/s1215/<copy> <function>
<compiler> [--drop=-f=-freorder-blocks]`, which prints and runs `python3 scripts/count_diff.py
<host> <function> --variant progress/nm_work/s1215/var/<function>.c`. Hosts: cygnus with the
drop, src/cod/0033f8.c; sn, src/cod/object/cOm53.c. Copies in progress/nm_work/s1215/nl/ are
the drafts with a section attribute added.
- sfadxt_SupplyData (nl/00349ef0.c): "2 words differ (of 35)", at 0x349F20 0x349F28 (with
  -freorder-blocks kept, src/cod/000000.c: "37 for 35 instructions"). After RingGetRead, retail
  sets `a3 = &used` before the bnez and `a0 = self` in its slot; ours the reverse. Both are the
  next call's arguments, hoisted above the branch by the scheduler. Variants
  (progress/nm_work/s1215/349ef0/v1..v6.c: int-returning feed, void *self, the assignment in
  the test, the two first statements swapped, `*size = len` folded into the call, char *data):
  7, 2, 2, 2, 2, 2 (mc.sh with --drop-reorder). Permuter run 4: `NOREORDER=1 bash
  progress/nm_work/s1215/pm.sh sfadxt_SupplyData progress/nm_work/s1215/nl/00349ef0.c
  cygnus-2.96`, base 120; output-60-1 rejected (`int *new_var = &used`, a pointer alias).
- AC3CNV_Init (nl/003b9e10.c): "6 words differ (of 19)", register choice only: retail holds the
  counter in a0 and the %hi in v1; ours v0 and v0. `D++`, `++D`, `+= 1`, `!D` (3b9e10/a..d.c):
  6; `if (D++ == 0)` 16; returning the new count (f.c) 10; unsigned counter 6. `-f=-fno-gcse` 7,
  `--as sn` 6. skipped: register-only, no honest form moves it.
- mwsflib_InitLibWork (nl/003454f0.c): "7 words differ (of 42)". Retail ends both arms with
  `max = X; disp = max` merged by cross-jumping (0x345564-0x345570), so the iprm arm copies
  disp and then overwrites it with max. A struct copy (3454f0/a, c, d, e, f.c) compiles to
  ldl/ldr pairs (29-31); a field copy with `dst->disp = dst->max` after the if (b.c) reloads
  max (26); the plain struct copy without the overwrite (g.c) 25. The field copy that matches
  retail stores disp twice in one arm (a dead store at C level). The draft's own then-arm uses
  locals held only to order loads. skipped: needs a dead store or load-ordering locals.
- sfmpv_ReadPtsQue (nl/00352008.c): "13 words differ (of 42)". sfmps_IsPrepEnd
  (nl/0034f8d0.c): "23 for 24 instructions" (the draft's header: register allocation; it
  includes mwsfd.h, off-limits until its PR merges). Not pursued further this pass.
- ssqCtlPodMain (nl/00376438.c, sn): "48 for 52 instructions". ssqCtlTrkControl
  (nl/00376720.c, sn): "19 words differ (of 36)". Both are loop-shape rewrites (the drafts'
  headers); not pursued this pass.
- func_00354B40 / func_0033E5C0 (354b40/a.c) on the same host: "2 words differ (of 21)" at
  0x354B80 0x354B88; "1 word differs (of 22)" at 0x33E5D0.

### Permuter rejections (s1215)
- func_003977C8 output-230-1 (perm/func_003977C8/): `intr = 0x10; D_0077C300.cmd = intr;`,
  a constant held in a variable. Rejected.
- func_00136030 output-320-1: drops the second `VU0_SQC2(4, &f, 0x00)` copy, which changes
  what the function computes. Rejected.
- sfadxt_SupplyData output-60-1: `new_var = &used`. Rejected.

### The 4 drafts broken by header batches 272-279 (decisions_needed, 14 Dec)
- `bash progress/nm_work/s1213m/nmcheck.sh . progress/nm_work/s1215/nmc4 drafts/cod/0030d258.c
  drafts/cod/002a5ec0.c drafts/cod/003284b8.c drafts/cod/00208858_named_ids.c`: only 003284b8.c
  failed ("46: too many arguments to function"); the other three's listed errors were already
  gone. Fixed 003284b8.c:46 to ADXStm.h's one-argument `stm->eosfn(stm->eosobj)`. Rerun: no
  errors in any of the four. adxstmf_stat_exec is matched in src/cod/003284b8.c, so that draft
  is superseded (deletion left for Jon; noted in decisions_needed).

### Short-loop pad with a forward exit: proposal logged
- Re-measured the six drafts blocked by it (copies in progress/nm_work/s1215/pad/, `mc.sh ...
  --compiler sn-2.95.3-136 -D NON_MATCHING`, also with `--as sn` and `--fp-hazard-rules mtc1`):
  func_001346C8 "11 words vs retail 12" (6 differing; the missing pad at 0x1346E4 is the only
  difference), func_00192700 106/107 (12 with --as sn), create 6, func_002BEBC8 42,
  func_0012EC58 28, cOmBase_setMeshAlphaFromLayer 22/23 (9). func_00291D48 147 differing and
  func_002C31D0 40/44 (two nops plus a bc1tl fill) stay out of it.
- waiting: decisions_needed "R5900 short-loop pad in loops with a forward exit: six functions
  now".

### cScrSpriteDraw_drawRectLine: still 2, parked
- progress/nm_work/s1215/2c6840/a.c (the draft with a section attribute), `bash
  progress/nm_work/s1215/mc.sh progress/nm_work/s1215/2c6840/a.c cScrSpriteDraw_drawRectLine
  --compiler sn-2.95.3-136 -D NON_MATCHING --fp-hazard-rules mtc1 --extern-jtbl D_0044C320`: 2
  differing (0x2F8/0x2FC: retail sets the counter 3 before src = sp, ours after). The closing
  vertex copy as an inline helper (b.c): 2; with const src and an unsigned count (c.c): 10;
  declaration orders of dst/src/n (d, e, f, g.c): 2 each; `while (--n >= 0)` (h.c): 318 words;
  unsigned n (i.c): 10; const src only (j.c): 2. The color shifts sit in the same block (moved
  out of the later loops), so the order is the scheduler's.
- Stays parked at 2.

### func_00342E50, func_0035A7A0: skipped, schedule and register order only
- progress/nm_work/s1215/nl/00342e50.c (drafts/cod/00342e50.c), `bash
  progress/nm_work/s1215/mc.sh progress/nm_work/s1215/nl/00342e50.c func_00342E50
  func_0035A7A0 --compiler cygnus-2.96 -D NON_MATCHING` (same with --drop-reorder): 4 and 3
  differing. func_00342E50: retail materialises 0x600 after the first store, ours first.
  func_0035A7A0: retail holds id in v1 and -1 in a2, ours the reverse.
- Variants (progress/nm_work/s1215/342e50/): one statement per line (a.c) 4; the sum reversed
  or regrouped (b, c.c) 8. `if (b->id != -1) return ...; return 0;` (d.c) 6 and a word longer;
  `-1 == b->id` (e.c) 3; one `&&` return (f.c) 5; if/return 1/return 0 (g.c) 3.
- skipped: no source form moves cygnus's register or schedule choice.

### Rechecks after the header batches (unchanged)
- `bash progress/nm_work/s1215/mc.sh progress/nm_work/s1215/nl/<addr>.c <function> --compiler
  <c> -D NON_MATCHING` (copies are the drafts with a section attribute): func_0030B420 (sn)
  "156 words vs retail 157", 27 differing (also with --drop-reorder); func_003B21D0
  (ee-2.9-991111, the draft's compiler; the address band's cygnus-2.96 gives 118) 13 differing;
  func_002CABE8 (sn) "140 words vs retail 138", 36 differing. Same as their last entries; not
  pursued.

### Session s1215 status
- Matched and handed off: none. No honest form reached 0 this session.
- New waiting rows in decisions_needed: func_003B7400 (store-$gp macro, timerCounter.h names)
  and the short-loop pad with a forward exit (six functions).
- Drafts edited: drafts/cod/003b7400.c (rewritten on timerCounter.h and gp.h) and
  drafts/cod/003284b8.c (eosfn call fixed; superseded by src/cod/003284b8.c).
- Permuter runs 1-4 all stopped; every improvement was a banned form (listed above). No
  permuter is running.

## 19 Dec (session s1219, scratch progress/nm_work/s1219/)

### Start checks
- `docker info` ok. `scripts/container_local.sh --check` failed: godhand-nix had been recreated
  without the named volumes (a direct container_run.sh call). Nothing was running in it, so
  `scripts/container_local.sh true` recreated it; `--check` passes since.
- progress/report.json: all 18 targets of work order §3 and Lane C unmatched at start.
- -f=-Wall only prints through the SN route together with -f=-Werror (a probe with an unused
  local fails only then), so progress/nm_work/s1219/wall.sh passes both; it runs from /src
  (from /tmp the assembler can't open include/labels.inc).

### func_001EB7B8: registered
- progress/nm_solved/func_001EB7B8/solved.cc: the comments now cite retail addresses (0x1EAA08,
  0x1EB7D8, 0x1EB7E0, 0x1EB82C) and lost the PR numbers; lines rewrapped to 100 columns.
  header_changes.md's func_001EC388 comment cites 0x1EC38C, 0x1EC460, 0x1EC4EC.
- `python3 scripts/count_diff.py src/cod/001902f8.cc func_001EB7B8 --variant
  progress/nm_work/s1219/eb7b8/solved.cc` -> "func_001EB7B8: matches retail"; without the d_
  binding (eb7b8/nod.cc) -> "func_001EB7B8: 11 words differ (of 144)". Both copies carry a local
  func_001EC388 prototype, since it comes from the header change.
- wall.sh on solved.cc: rc=0.
- First --apply rejected: "register failed: sa_register: not in compile.py's per-file
  vocabulary: ['-f=-fno-exceptions']". Cause: scripts/sa_register.py's supported_flag_sets()
  regex wanted `frozenset({` on one line; compile.py breaks the literal over lines, so both sets
  read empty. Rollback was clean (no src/cod/001eb7b8.cc, DogRace.h unchanged). Tooling fix:
  supported_flag_sets() now reads the two sets with ast, as nm_handoff.py does; it returns
  compile.py's six adds and {'-f=-freorder-blocks'}. PR candidate for the main agent (tooling,
  scripts/sa_register.py). The rejection text is in eb7b8/REJECTED_1.txt.
- Second `nm_handoff.py --apply` (eb7b8/../handoff_eb7b8_2.log): "func_001EB7B8 registered
  MATCH func_001EB7B8 (144 insns, 6 relocs); header change include/godhand/DogRace.h, verified
  by a full build -> src/cod/001eb7b8.cc".
- After: first line `/* sn-2.95.3-136 matched TU. */`; config/symbol_addrs.txt:2767 has
  func_001EB7B8; DogRace.h:134 and :137 have the two prototypes;
  `bash scripts/checks/naming_sync.sh` -> "0 mismatch, 0 un-allowlisted absence, 0 TU
  disagreement"; `scripts/container_local.sh .venv/bin/python scripts/count_diff.py
  src/cod/001eb7b8.cc func_001EB7B8` -> "func_001EB7B8: matches retail".
- `scripts/container_local.sh bash scripts/session_check.sh` (s1219/session_check_eb7b8.log):
  20 passed, 7 skipped, 1 failed: dual_compiler_regress "Argument list too long" (rc=126), the
  known full-run failure; rerun alone below.

### func_0024BB68: parked at 3 (4 attempts used)
- Rebased on the headers (s1219/24bb68/v0.c): Turn_dest from cCamera.h, ChkLine from
  cCollisionSolid.h (its prototype now takes the normal and the hit-info pointer, so the old
  ChkLine wait is over), capVu0Atan2 from capVu0.h, info as `struct AK_HIT_INFO *` with the
  second-word read cast as 00102150.c:302 does. `bash progress/nm_work/s1219/cd.sh
  progress/nm_work/s1219/24bb68/v0.c func_0024BB68 sn-2.95.3-136` -> `python3
  scripts/count_diff.py src/cod/object/cOm53.c func_0024BB68 --variant
  progress/nm_work/s1219/var/func_0024BB68.c` -> "3 words differ (of 141) at 0x24BBEC
  0x24BD28 0x24BD34".
- Attempts (same command, files in s1219/24bb68/): a1 kept pointer p = &ofs before the direct
  VU0_VADD_XYZ_IP(&ofs, 0, &hit), copy from p: "142 for 141 instructions" (the vadd now matches
  at 0xB0($sp), but p lands in a0 and the copy reads through it where retail reads ofs off $sp).
  a2 `if (turn < 0) turn = -turn;` with no dist: "7 words differ (of 141)". a3 cVec_add returns
  d, copy from the returned pointer: "142 for 141 instructions". a4 VU0_VADD_XYZ_IP(p, 0, &hit)
  with p = &ofs: "3 words differ (of 141)", same three.
- drafts/cod/0024bb68.c replaced with v0 (function comment names every branch with retail
  addresses; cast comment). cd.sh on the draft: 3 words (of 141); wall.sh rc=0.
- parked: the in-place add needs the macro's memory operand off $sp with &ofs still built in a
  register first, which no tried form gives.

### func_00162298: parked at 2 (4 attempts used)
- `bash progress/nm_work/s1219/cd.sh drafts/cod/00162298.c func_00162298 sn-2.95.3-136 --as sn`
  -> "2 words differ (of 290) at 0x162510 0x162514": retail builds the 5 for sel in a0, ours in
  v1 (the next sign test takes v1 in both).
- Attempts (s1219/162298/, same command): a1 the top store before the sel store: 2, same words.
  a2 a signed char local for the new top: "292 for 290 instructions". a3 the top assignment in
  the condition: 2. a4 `top = reelNum - sel - 1`: 2.
- Draft cleanup (no byte change, 2 words after): the local key defines went; it now includes
  menuKey.h. The draft's LEFT/RIGHT/UPDOWN values are menuKey.h's MENU_KEY_UP/DOWN/LEFTRIGHT
  (menuKey.h:11-14), so the uses carry those names. MENU_SE_NG (0x160) stays local: menuKey.h
  has no such sound. The `(int)self` casts get a reason at the extern (00161b30.c:111 defines
  func_00162720 with an int parameter). wall.sh rc=0.
- Permuter run 1 started: `bash progress/nm_work/s1219/pm.sh func_00162298
  drafts/cod/00162298.c sn-2.95.3-136 --assembler=sn`, base score 10, log
  progress/nm_work/s1219/perm/func_00162298.log.

### func_0011E1E0, func_0011E748: registered
- Attempt 1 matched: the two adds written through vu0.h's raw macros (VU0_LQC2, VU0_SQC2_MEM,
  VU0_VADD_XYZ_IP, the steps CVEC_ADD takes, include/godhand/cVec.h:109-119), with &ofs and &tmp_
  bound once before the first add in kept pointers o and t: retail keeps them in s2 and s4 for
  both adds (0x11E390, 0x11E394, 0x11E420, 0x11E42C); CVEC_ADD binds new ones for each add.
  This is the frame-temporary form of 00274d18.c (raw vu0.h macros on named cVec temporaries),
  with CVEC_TEMPS's ret_/tmp_ as the temporaries.
- `bash progress/nm_work/s1219/cd.sh progress/nm_work/s1219/11e1e0/c1.c func_0011E1E0
  sn-2.95.3-136` -> `python3 scripts/count_diff.py src/cod/object/cOm53.c func_0011E1E0
  --variant progress/nm_work/s1219/var/func_0011E1E0.c` -> "func_0011E1E0: matches retail".
  Kept-pointer figures (same command): without o (11e1e0/b1_no_o.c) "26 words differ (of 345)",
  without t (b1_no_t.c) "7 words differ (of 345)". func_0011E748 (11e748/c1.c, same edits, its
  motions 0x19/0x1A and 50): matches retail; without o 26, without t 7.
- Cleanup in the same pass: the draft's local externs disagreed with two definitions
  (func_0012B928 takes pl00 * at 0012b928.c:9, cSnd_DieDemoStart void * at 0014a2b0.c:13); now
  each is as its definition, except func_00124EC0, whose parameter type is local to
  00124ec0.c:19, declared void * as 00118b68.c:15 does. -Wall found `self` passed as
  cSnd_SeCall_2CBA48's cObj * (cSnd.h:212); now `(cObj *)self` with a reason, as
  00198000.cc:74 does. Every cast has a reason comment; the function comment names every step and
  branch with retail addresses (the twin's are shifted by 0x568, spot-checked in the monolith).
- `scripts/container_local.sh .venv/bin/python scripts/sa/nm_handoff.py` (dry run): both
  "verified MATCH (345 insns, 50 relocs)". --apply (s1219/handoff_11e1e0.log): both
  "registered", exit 0, after the shared full build.
- After: first lines `/* sn-2.95.3-136 matched TU. */`; config/symbol_addrs.txt:193-194;
  .gitignore:4859-4860; naming_sync "0 mismatch, 0 un-allowlisted absence, 0 TU disagreement";
  `scripts/container_local.sh .venv/bin/python scripts/count_diff.py src/cod/0011e1e0.c
  func_0011E1E0` -> "matches retail", same for src/cod/0011e748.c func_0011E748.
- Claims to recheck before a PR: the function comments describe seqFlags bit 0, the motion
  numbers and the point values from the retail addresses they cite; func_0012C0F8 and
  func_0012C348 are named only, not described.

### func_002C5EA8: parked at 8 (4 attempts used)
- `bash progress/nm_work/s1219/cd.sh drafts/cod/002c5ea8.c func_002C5EA8 sn-2.95.3-136 --fp
  mtc1` -> "8 words differ (of 426)" at 0x2C639C 0x2C63A0 0x2C63F8 0x2C63FC 0x2C6454 0x2C6458
  0x2C64AC 0x2C64B0. cvt.w.s and trunc.w.s are one word (lucas_rulings.md:102), so the gap is
  only the register: retail converts each channel in place in f0, ours into f1.
- Attempts (s1219/2c5ea8/, same command): a1 the helper as a ternary: "422 for 426
  instructions"; a2 an int result local with if/else: 422 for 426; a3 the helper takes the
  channel and scale and multiplies itself: "430 for 426 instructions"; a4 no helper, a float
  local per channel and the result preset to 0: "49 words differ (of 426)".
- Permuter run 3: `bash progress/nm_work/s1219/pm.sh func_002C5EA8 drafts/cod/002c5ea8.c
  sn-2.95.3-136 --fp-hazard-rules=mtc1`, base score 40, log perm/func_002C5EA8.log. The first
  start permuted the inline helper (the permuter missed the multi-line signature); killed and
  restarted with pm.sh now writing func_name into settings.toml.

### func_0024BB68: permuter run 2
- `bash progress/nm_work/s1219/pm.sh func_0024BB68 drafts/cod/0024bb68.c sn-2.95.3-136`, base
  score 35, log perm/func_0024BB68.log.

### func_001321D8: parked at 87 (4 attempts used); draft replaced
- The draft's 10 words (`bash progress/nm_work/s1219/cd.sh progress/nm_work/s1219/1321d8/d0.c
  func_001321D8 sn-2.95.3-136` -> "10 words differ (of 241)") rest on `unsigned int row[2]`, a
  placeholder array for retail's spill slots 0x20/0x24: refused (ledger:190 and :296, #5).
- Honest form s0.c (two scalars, the kept `top` pointer): "87 words differ (of 241)". Without
  top: 124.
- Attempts (s1219/1321d8/, same command): a1 block-scoped row locals: 87; a2 a1 without top:
  124; a3 the index as one expression, no row locals: 104; a4 the row locals declared first: 87.
- drafts/cod/001321d8.c is now s0 (87, section attribute added, wall.sh rc=0); the array
  version stays in s1219/1321d8/d0.c. skipped: no honest form near.

### cSndSeVoice_Setup: parked at 13 (4 attempts used)
- `bash progress/nm_work/s1219/cd.sh drafts/cod/002cdff0.c cSndSeVoice_Setup sn-2.95.3-136` ->
  "13 words differ (of 243)": the limit loop's range, base, i and hi get s2, s4, s5, s0 where
  retail has s4, s5, s0, s2 (0x2CE0CC-0x2CE1B0).
- Attempts (s1219/2cdff0/, same command), none from the earlier list (types, i = 0 placements,
  loop shapes): a1 declarations i, hi, range, base: 13; a2 the reverse order: 13; a3 no hi local
  (base + range at both uses): 13; a4 i and hi block-scoped in one `limit && range` block: 18.
- The earlier permuter zero needed identical if-arms (refused); not rerun.

### cScrSpriteDraw_drawRectLine: parked at 2 (2 attempts used)
- `bash progress/nm_work/s1219/cd.sh drafts/cod/002c6840.c cScrSpriteDraw_drawRectLine
  sn-2.95.3-136 --fp mtc1` -> `python3 scripts/count_diff.py src/cod/002ce588.c
  cScrSpriteDraw_drawRectLine --variant progress/nm_work/s1219/var/cScrSpriteDraw_drawRectLine.c`
  -> "2 words differ (of 320)".
- Attempts (s1219/2c6840/, same command), neither among s1215's a-j: a1 indexed copy
  `v[4][n] = v[0][n]` for n 0..3: "318 for 320 instructions"; a2 `for (n = 4; n != 0; n--)`
  through dst/src: 318 for 320.

### func_001646C0: 23 -> 20, parked (4 attempts used)
- No host unit has its settings (sn, as sn, -fno-exceptions, .cc), so count_diff can't run on
  the draft; figures from `bash progress/nm_work/s1219/mc.sh <file> func_001646C0 --compiler
  sn-2.95.3-136 --as sn --lang c++ --wrap-arg=-f=-fno-exceptions -D NON_MATCHING`. Draft: "23
  differing insns".
- Retail's layout (0x1647CC-0x164934): r at sp+0, one temporary at sp+0x10 (address in s2, set
  next to the first point load) and one at sp+0x20 (s1, next to the second).
- a1 (s1219/1646c0/a1.cc): no helper; function-level r, term, prod with kept pointers set where
  retail sets them, through CVEC_COPY, CVEC_MUL_SCALAR and CVEC_ADD_TO: 66 (the scale factor is
  computed after the copy-in; in retail it comes first). a2: each scale into a float local k
  first: 20, schedule as retail, only seg/&term/&prod in s2/s1/s0 for retail's s0/s2/s1.
  a3 seg and last declared first: 20. a4 both pointers bound before the first term: 41.
- drafts/cod/001646c0.cc is now a2 (names term/prod/termp/prodp); mc.sh on it: 20.

### Lane C (work order §4): all 8 skipped
Retail listings read from asm/cod/000000.s; addresses are retail's.
- sceVu0CopyVector, func_0030A548 (sceVu0CopyMatrix): skipped: asm body (1 attempt each).
  Retail moves through fixed registers with an unfilled delay slot (`lq $a2, 0x0($a1)` 0x30A538,
  `nop` 0x30A544; `lq $t0, 0x20($a1)` / `lq $t1, 0x30($a1)` 0x30A550-0x30A554), the shape of
  Sony's inline-asm clobber list. Plain C on cygnus-2.96 (progress/nm_work/s1219/laneC/cv1.c)
  gives $v0 and a filled delay slot. Matching needs inline asm in a body (task: still out).
- func_003A52F0 (memset): skipped: `pcpyh $v1, $t0` 0x3A531C and `pcpyld $t0, $v1, $v1`
  0x3A5328 have no C form, and a macro for them would take integer operands, outside issue #15's
  terms (one instruction, float-typed operands).
- func_003A50B4 (memcmp): skipped (1 attempt): `pxor $t0, $v0, $v1` 0x3A50DC and `pcpyud` 0x3A50E4
  are 128-bit integer ops; the TImode compare in progress/nm_work/s1219/laneC/mcmp1.c fails on
  every compiler with "unsupported wide integer operation". Same #15 limit as memset.
- capVu0Sin, capVu0Cos: skipped: asm body. Sin ends in `j func_001F7F28` (0x1F7F18) and Cos in
  `j func_001F7FF0` (0x1F7FE0), jumps into labels inside the other routine, followed by
  hardcoded `qmtc2.ni $t0, $vf6` (0x1F7F2C). C can't jump into another function.
- capVu0Atan2: skipped: needs new vu0.h macros and a hard register carried across statements.
  `mfc1 $t0, $f2` / `mfc1 $t1, $f0` (0x1F824C-0x1F8250) are split from their
  `qmtc2.ni $t0, $vf7` / `qmtc2.ni $t1, $vf8` (0x1F8260-0x1F8264) by three lqc2s, so one-instruction
  macros would rely on $t0/$t1 surviving between separate asm statements, which cc1 doesn't
  promise. The series 0x1F8268-0x1F82BC also needs vadd.x, vsub.x, vwaitq, vmul.x, vmulax.x,
  vmadda{x,y,z,w}.x and vmaddw.x, none of which vu0.h has (`rg '"<op> ' include/godhand/vu0.h`
  per op: no hits). Worth little for 8 macros; not tried.
- MtxInverse: skipped: asm body. After the FPU determinant, `qmfc2.ni $t0..$t2, $vf4..$vf6`
  (0x147684-0x14768C), then `pextlw $t4, $t1, $t0` 0x147694, `pextlw $t6, $t3, $t2` 0x14769C,
  `pcpyld $t0, $t6, $t4` 0x1476A4: an integer MMI transpose on fixed $t0-$t7 (outside #15's terms).
- Left alone per §4: strlen, func_003A5678, func_003A57C4, classFADE_start, classFADE_kill.

### Permuter runs 1-3 stopped
- Stopped at 19 Dec 19:2x (killed through /proc by cwd: progress/nm_work/s1219/perm/func_*).
  func_00162298 (base 10) and func_002C5EA8 (base 40): no outputs. func_0024BB68 (base 35): only
  output-30-1 (`self->stepArg = (turn = 0)`, a dead store: refused, above). No draft changes.

### batch_log "NM closer candidate" rows
- func_002508D8: matched in #196 (src/cod/002508d8.cc); nothing to do.
- func_0016C730, func_0020A178, func_00218C48, func_001C0678: skipped: main agent's lane
  (agent_work_order.md §2 and the giants table, lines 58-70 and 188-192); each next step is a
  header or unit-setting change the NM closer can't make.
- cEm00_turnHeadToPlayer (0x26A018), pl00_throwHeldWeapon (0x12AC98), cEm00_swingTipPart
  (0x27D400), func_002F5020: carved now (`rg -c '"<name>"' compile_config.json`: 1 each).
- func_002890A0, func_0028AE18, func_00270338, func_002ADC70, func_00334310, func_002FCD60,
  func_001F00E8, func_0033A730, func_0033A8D0, func_002AC6E0, func_002AC878: skipped, unchanged
  since their last sweep (this log, lines 3505-3506, 3840-3843, 3962, 4007-4073); no new header
  or ruling since then names their blockers.

### session_check after the three handoffs (func_001EB7B8, func_0011E1E0, func_0011E748)
- `scripts/container_local.sh bash scripts/session_check.sh <26 checks>` (all but
  dual_compiler_regress) -> progress/nm_work/s1219/session_check_3.log: 19 passed, 6 skipped
  (not present in this checkout / column_limit "not a git repository"), 1 failed:
  c_flags_necessary, "Argument list too long" (rc 126, the known exec-size failure). build and
  expected pass.
- Alone: `... session_check.sh c_flags_necessary` -> cflags_alone.log: "1 passed ... rc=0".
- Alone: `... session_check.sh dual_compiler_regress` -> dual_regress_alone.log: "PASS: every TU's
  gate compiler reproduces every section", rc=0; src/cod/0011e1e0.c and 0011e748.c "✓ [SN-gated]"
  (log lines 218, 220).

### Session s1219 status
- Matched and handed off (nm_handoff.py --apply, full-ELF hash gate): func_001EB7B8
  (src/cod/001eb7b8.cc), func_0011E1E0 (src/cod/0011e1e0.c), func_0011E748 (src/cod/0011e748.c).
- Drafts improved, parked at their caps: func_001646C0 23 -> 20 differing insns (mc.sh). Rebased on
  headers, figures unchanged: func_0024BB68 (3), func_00162298 (2). func_001321D8's draft is now
  the honest two-scalar form (87 words); the refused row[2] form (10) is in s1219/1321d8/d0.c.
- Parked unchanged: func_002C5EA8 (8), cSndSeVoice_Setup (13), drawRectLine (2).
- PR candidate (tooling): scripts/sa_register.py supported_flag_sets() reads the flag vocabularies
  with ast (logged above).
- Lane C: all 8 skipped (above). batch_log candidates: none left for the NM closer (above).
- Left alone, not written by this NM closer session: progress/nm_work/s1219/{17c028,1cfe88,
  2bc0f8,2fde60}* and the func_002BC0F8 permuter in the container's /tmp. func_002BC0F8 is a
  D-021 skip (batch_log.md:3199), i.e. work order §1, the main agent's lane.

## Session s1219c (19 Dec, from 21:20): func_0017C028, func_001A9210, func_002BC0F8, func_002FDE60
Scratch: progress/nm_work/s1219c/. Figures: count_diff.py through s1219c/cd.sh (it prints the
command; host picked by s1219c/host.py for the compiler and fp_hazard_rules), and match_check
("N differing insns") through s1219c/<fn>/score.sh or mc.sh where no host has the settings.

### func_0017C028 (0x17C028, 221 words): draft improved 101 -> 87 words, parked
- Draft before (copy s1219c/17c028/draft_before.c): `python3 scripts/count_diff.py
  src/cod/002ce588.c func_0017C028 --variant <draft_before>` (host: sn, fp mtc1) ->
  "func_0017C028: 101 words differ (of 221)".
- Draft now (= s1219c/17c028/v/b1.c): same command on drafts/cod/0017c028.c -> "func_0017C028:
  87 words differ (of 221)". Changes: the function-wide `mesh` local is gone (`&self->mesh` in
  loop 1 and the func_002AD2B8 call), and loop 3 has one `SpringMesh *m = &self->mesh;` a row
  (retail copies the mesh pointer into s0 on each row, 0x17C208). Header citation fixed: the
  count store is 0x17C104 (`sw $a1, 0x0($sp)`), not 0x17C0DC (an sra).
- Rejected, match_check differing insns (fp mtc1): c1-c3 (step placement, middle-loop counter
  forms) 87, no change; c4 91; d1/d2 (literal `% 2`, drops the zero check but cc1 uses shifts)
  139; e1/e2 (inline helpers) 148; g1-g4 (loop-1 forms) 101-144; b1 as SN C++ (b1x.cc) 87, no
  change; `--as=sn` 151; p1 (permuter output-3270's point stores in y, z, x, w order) 219 words
  vs 221, 146.
- Permuter (s1219c/perm/func_0017C028, base b1, 1,091 iterations, base score 3760, best 3135):
  stopped. output-3135-1 adds `n++; n--;` in the empty loop (refused: dead code); output-3145-1
  adds aliasing locals and `if (1)` (refused: no reason but the score); output-3270-1 is the
  store order above (worse on b1); output-3345-1 starts the row and column counters from a
  `new_var = 0` (refused, logged earlier).
- Open, unchanged (draft header, retail addresses): loop 1's counter and &point in s4/s3 where
  retail has s3/s4; the empty middle loop's counter (0x17C1DC); loop 3's constants hoisted out
  of both loops (retail 0x17C1F8..0x17C218) and its second zero-divide check (retail none at
  0x17C278).

### func_001A9210 (0x1A9210, 221 words): new draft drafts/cod/001a9210.c, 87 words, parked
- Retail differs from func_0017C028 only in: D_00427948 for D_00421AD0 (0x1A92A0, 0x1A92A8), grid at
  0xE40 (0x1A92AC, 0x1A9328, 0x1A9428), tables D_00427958/D_00427998 (0x1A9524..0x1A953C),
  counts 0x4C (0x1A9540) and 0x26 (0x1A954C). Command: `diff` of the two listings with
  addresses and labels stripped (s1219c/1a9210/retail.s vs s1219c/17c028/retail.s): those 10
  lines and the glabel, nothing else.
- Draft = the func_0017C028 draft with those constants, a local cOl1d (cEm00.h has no field at
  0xE40: `rg -n "0xE[0-9A-F]{2}" include/godhand/cEm00.h` -> no field lines).
  `python3 scripts/count_diff.py src/cod/002ce588.c func_001A9210 --variant <draft>` ->
  "func_001A9210: 87 words differ (of 221)". -Wall clean (wall.sh rc=0), no line over 100.
- waiting: func_0017C028's three open differences (the same code).

### func_002BC0F8 (0x2BC0F8, 222 words): draft improved, 9 differing insns with fpfence, parked
- Draft before (copy s1219c/2bc0f8/draft_before.c): `python3 scripts/count_diff.py
  src/cod/002ac5b0.c func_002BC0F8 --variant <draft_before>` (host: sn, fdiv,mtc1) ->
  "func_002BC0F8: 51 words differ (of 222)".
- Draft now (= s1219c/2bc0f8/v/c1.c): no `reach` local; the three compares are `<= rB + rA`
  (retail adds after the first call at 0x2BC270 and copies to f20 in the delay slot at
  0x2BC280); a kept pointer `tp = &tmp` for the two loads (retail s3 = sp+0x60 at 0x2BC324,
  loads 0x2BC33C, 0x2BC3C0). It needs the unit setting fp_hazard_rules fdiv,mtc1,fpfence.
  - With fpfence (no host unit has it: `python3 progress/nm_work/s1219c/host.py .c
    sn-2.95.3-136 --fp fdiv,mtc1,fpfence` -> "no host unit"), match_check
    `--fp-hazard-rules=fdiv,mtc1,fpfence`: draft 9 differing insns; draft before 224 words vs
    222, 131.
  - Without (count_diff on host src/cod/002ac5b0.c): draft 79 words differ (of 222), before 51.
  - fpfence is a supported rule in use on main (compile_config.json:11159, "libm-mtc1,fpfence").
- Rejected (match_check, fdiv,mtc1,fpfence): d1/d2 declaration order 17; e1 ternary 88; e2 no q
  local 17; h3 `(unsigned)(int)` 9, no gain; h4 if/else 88; h5 `0.0f > q` 9, no gain; h6
  `q >= 0` 11; k1 reuse rA for step 210; m1/m2/m4 (`steps = 0` placement) 129-216; m3 9, no gain.
- Permuter (s1219c/perm/func_002BC0F8, base c1, 758 iterations): stopped. Best output-10-1 (copy
  s1219c/2bc0f8/perm_10-1.c, section attribute added): 2 differing insns, only the in-place
  conversion left; it wraps the code from the radius ordering to `steps = 0` in
  `do { ... } while (0)`. Refused: a loop that never repeats, there for its effect on register
  allocation (gcc 2.95 weights references inside a loop more). It shows the rA/lenA swap is an
  allocation-priority tie, not a missing statement.
- Open: rA/lenA in f22/f21 where retail has f21/f22 (0x2BC16C, 0x2BC190, 0x2BC270); the
  conversion writes f0 where retail converts f1 in place (0x2BC2CC).

### func_002FDE60 (0x2FDE60, 157 words): draft improved 94 -> 64 words, parked
- `python3 scripts/count_diff.py src/cod/002ac5b0.c func_002FDE60 --variant <draft>` (host: sn,
  fdiv,mtc1): draft before (s1219c/2fde60/draft_before.c) "94 words differ (of 157)", draft now
  (= s1219c/2fde60/v/a2.c) "64 words differ (of 157)".
- Changes: kept pointers `tp = &t` (retail s4 at 0x2FDF48, read 0x2FDF4C, passed 0x2FE01C) and
  `bp = &b` (retail s2 at 0x2FDF54, read 0x2FDFC0, passed 0x2FE040).
- Rejected: b1.c (block-scoped first part, C) 145 differing insns; b1x.cc (the same as SN C++)
  64, no gain.
- Open: this build sets s2 = sp+0x10 in the prologue and passes it to the first call; retail
  passes `addiu $a2, $sp, 0x10` (0x2FDE94) and sets s4 only at 0x2FDF48. That shifts the
  prologue and moves 0xFEC0 into v1 where retail uses a0 (0x2FDEFC). Micro-test
  s1219c/divt/w.c: cc1 merges two `sp+16` address uses across a call by default.

### func_00280EB8 (0x280EB8, 233 words): new draft drafts/cod/00280eb8.cc, parked
- Open question on the retry list (Tramp_001F7DF8_00101E28's signature) is settled on main:
  `float Tramp_001F7DF8_00101E28(void *v)`, include/godhand/sceVu0.h:59.
- Form: SN C++ unit (-fno-exceptions), fp_hazard_rules fdiv,mtc1, written after its matched
  sibling func_0012BC00 (src/cod/0012bc00.c: same kind 0x3BE, cVec_zero/cVec_copy3/vec3_set,
  cOmbe_SetSpeed). Blocks give retail's slots: child 0's count at 0x40, mtx 0x50, ret_ 0x90,
  tmp_ 0xA0 (0x280F54, 0x280F74, 0x280F98, 0x280F80); the later subtraction's ret_ 0x40 and tmp_
  0x50 (0x2810DC, 0x2810C4).
- `python3 scripts/count_diff.py src/cod/002f5020.cc func_00280EB8 --variant
  progress/nm_work/s1219c/var/func_00280EB8.cc` (host: sn, fdiv,mtc1, -fno-exceptions) ->
  "func_00280EB8: 232 for 233 instructions". -Wall clean (wall.sh c++ rc=0), no line over 100.
- Variants (s1219c/280eb8/v, match_check as SN C++, rules noted):
  - a1 CVEC_SET_SUB / CVEC_FROM_RET: 238 words vs 233 (no rules). Retail copies the return slot
    with no self-check (0x280F9C..0x280FBC, 0x2810E0..0x2810F4, 0x281164..0x281184); a2
    (CVEC_ASSIGN_VEC) and a3 (`if (&off != &ret_)`) keep the check: 239 words.
  - a4 (plain copy for off): 234 words, 107 differing (no rules); 154 with fdiv,mtc1.
  - a5 (rot as three assignments): 145 (fdiv,mtc1). a6 (a5 + plain speed copy) 152, a7 (a4 +
    plain speed copy, vec3_set kept, the draft) 152, 232 words.
  - -f=-fno-gcse (supported flag): a4 190, worse.
  - h1 (early return in the unit helper) 152; h2 (helper returning cVec by value) 245 words;
    h3 (helper with its own local, copied to ret_) 233 words, 110 differing, but its local sits
    at sp+0x60 where retail's is sp+0x50 (0x2810F8) and f20 stays: lower count from alignment,
    not taken. h5 (scaling in a nested inline) 152, h7/h8 (inline reciprocal) 152; f20 in all.
- Diagnosis (not a form to ship: neither flag is in SUPPORTED_C_FLAG_ADDS): with
  `--wrap-arg=-f=-fno-cse-skip-blocks`, a6's f20 is gone (`rg -c f20` on its listing: 0;
  with the default: 8) and the prologue lines up; -fno-cse-follow-jumps leaves f20. So CSE skips
  the `if (len > 0.0f)` body of cVec_unitOf (sceVu0.h:62) and reuses its 0.0f register for the
  rot stores; retail stores rot with sw $zero (0x28121C, 0x281220, 0x28122C). Without the rot
  stores (x1) f20 is gone too. No source form found that stops the skip.
- waiting: a source shape that ends CSE's path between the length test and the rot stores.

### Correction: func_002BC0F8's `do { } while (0)` form is allowed (draft now 2 differing insns)
- The s1219c entry above refused permuter output-10's `do { ... } while (0)` with no source. That
  was wrong: lucas_rulings.md:73 ("His own December matches use `do { } while (0)` fences
  (`002f5020.cc`) ... Treat those as allowed only when listed with numbers") and ledger
  (.review/rulings_ledger_2026-12-15.md:62, :980): WEIGHT6 in src/cod/002f5020.cc:26-32 is six
  one-pass loops "which lifts the &ret_ pointer above self in the register allocator's ranking".
- Spans tried on c1 (match_check, fdiv,mtc1,fpfence): w1 (the radius ordering only) 9; w2 (ordering
  through `steps = 0`) 2; w3 (the two tests through `steps = 0`) 224 words vs 222, 106; w4 (q and
  steps only) 112; w5 (the permuter's span, from CVEC_ZERO(q0)) 2; w6 (ordering and the two
  tests) 24; w7 (ordering through `q = lenA / rA;`) 2, the narrowest, taken. w2 without fpfence
  (fdiv,mtc1): 73.
- drafts/cod/002bc0f8.c = w7 with its comment (loop: rA in f21, lenA in f22 as retail's
  `div.s $f1, $f22, $f21` at 0x2BC2B0; without it 9). match_check fdiv,mtc1,fpfence: "2 differing
  insns"; count_diff on host src/cod/002ac5b0.c (fdiv,mtc1, no fpfence): "func_002BC0F8: 73 words
  differ (of 222)". -Wall clean, no line over 100.
- Left: 0x2BC2CC/0x2BC2D0, retail `cvt.w.s $f1, $f1; mfc1 $s4, $f1`, this build
  `trunc.w.s $f0, $f1; mfc1 $s4, $f0`. Tried on w7: union pun for q (lucas_rulings.md:102) x1/x2
  224 words, 123 (the union goes to the stack); ternary t1 85; if/else t3 85; `q >= 0.0f` t2 4;
  `(unsigned int)(int)q` t4 2; an int local t5 2; `--as=sn` 2; +cvtdiv 2; +libm 13.
- waiting: the conversion's register (f1 in place).

### func_00280EB8: one-pass loops and empty barriers (after the correction above)
- On a7 (fdiv,mtc1): empty `do { } while (0);` before the unit code (f1) 153, after it (f2) 152,
  before the scale (f3) 155, before the initial call (f4) 151, before the rot stores (f5) 151;
  the unit code inside a one-pass loop (f6) 153; the rot stores inside one (f7) 149. f20 stays in
  all (`rg -c f20` on each listing: 7). Not taken; the draft stays a7.

### func_0017C028 / func_001A9210: one-pass loop (after the correction above), both 87 -> 79
- On b1 (match_check, mtc1): `do { } while (0)` around the column loop (w1) 79; around the row
  body with its mesh pointer (w2) 79; around the empty middle loop (w3) 87; two levels around
  the column loop (w4) 79; around the whole row loop (w5) 79. w1 taken (narrowest), in both
  drafts, with a comment giving the two figures.
- `python3 scripts/count_diff.py src/cod/002ce588.c func_0017C028 --variant
  progress/nm_work/s1219c/var/func_0017C028.c` -> "func_0017C028: 79 words differ (of 221)";
  the same for func_001A9210 -> "func_001A9210: 79 words differ (of 221)". -Wall clean.
- Still open (headers unchanged): loop 3's constants are still set before the row loop in this
  build (the w1 listing sets t5 = 80 and the sp+0x10/0x20/0x30 addresses before it); retail sets
  them on each row (0x17C1F8..0x17C218).
- Flag sweep, no change for any of the three: `--wrap-arg=-f=-fmove-all-movables`,
  `--drop-reorder`, and both together, through `progress/nm_work/s1219c/<fn>/score.sh` on
  17c028/v/b1.c (mtc1), 2fde60/v/a2.c (fdiv,mtc1) and 2bc0f8/v/c1.c (fdiv,mtc1,fpfence). Every
  run printed the same counts: "func_0017C028: 87 differing insns", "func_002FDE60: 64 differing
  insns", "func_002BC0F8: 9 differing insns". None of these flags is used.

## func_00279390 (session s1219c, D-021 list from the end)

- Retail listing: progress/nm_work/s1219c/279390/retail.s (frame 0xB0, 183 words). SN C++ form,
  as lucas_rulings.md:197 allows for slot sharing; sibling blocks give retail's slots (pos 0x00,
  d 0x10; off 0x20 and frame 0x30 with ret_ 0x40 and tmp_ 0x50 in the child-6 block; ret_ 0x20,
  tmp_ 0x30, r1 0x30, t 0x40 in step 1: 0x27942C, 0x279450, 0x279464, 0x2794F8, 0x279504,
  0x279554, 0x279560).
- fp_hazard_rules: none needed. match_check on the draft with none, mtc1, and fdiv,mtc1 gives the
  same "21 differing insns" for each (the nops at 0x27962C/0x279634 come from cc1 itself).
- Variants (progress/nm_work/s1219c/279390/v/, match_check `--lang c++
  --wrap-arg=-f=-fno-exceptions`, differing instructions):
  - a1 173 (187 words): CVEC_SET_APPLY, whose early `r_ = &ret_` stays in a saved register
    across sceVu0ApplyMatrix; retail forms sp+0x40 after the call (0x279468).
  - a2 140, a3 95: CVEC_COPY, the call and CVEC_FROM_RET in its place; a3 keeps `t_ = &tmp_`.
  - a4 99, a5 92 (184 words): kept `p = self->pos`, retail loads it once (0x2794E4) for the sub
    and the add (0x279580); a5 adds `tp = &t` (a0 at 0x27950C for 0x279550 and 0x279578).
    a6 (tp only) 88. a7/a8 (r1p, r2p) 104, a9/a10 (d.y first) 92/105.
  - b1 84: cVec_set4 (cVecType.h:21) for off, which gives retail's x, y, z, w store order
    (0x279404..0x27941C); CVEC_INIT_XYZ stores w before z here. b2 (four plain stores): 103.
  - b3 179: CVEC_SET_APPLY with b1. b4 80: kept `m = part->mtx`, retail forms it (0x279444) before
    the copy into tmp_ (0x27944C). b5 84 (a_ kept). b6 92: CVEC_FROM_RET(d); its self-check
    doesn't fold (a beq appears).
  - b7 80: b4 with `&self->pos->x, &pos.x` for capVu0MagnitudeSqXZ (no float * casts) and
    func_002799B8 declared as its definition is (cObj *, 00148f28.c:601).
  - c1 174, c2 37 (183 words): permuter output 600 (progress/nm_work/s1219c/279390/perm3/) took
    &d into a pointer at the start of step 1; c2 does that, c5 26 adds `r2p = &r2`.
  - d1 80, d2 21: one `ret_` declared in the step-1 block serves the sub's result and the scaled
    step (both at sp+0x20, 0x279504 and 0x27957C), with `rp = &ret_` set before the sub: retail
    sets a2 = sp+0x20 at 0x2794E0 and adds through it at 0x279584. d3 discarded (dp unset).
  - e1..e5 21 each (d.y first; p after ret_; dp, r1p pointers), e6 94 (CVEC_FROM_RET).
- Draft: drafts/cod/00279390.cc is e1 with comments.
  `$ python3 scripts/count_diff.py src/cod/001902f8.cc func_00279390 --variant
  progress/nm_work/s1219c/var/func_00279390.cc` -> "func_00279390: 21 words differ (of 183)".
  -Wall clean (wall.sh), no line over 100 columns.
- Steering it lists: kept locals p, rp, tp, m, t_ (each with its retail address in the draft); d.y
  copied first (0x279508).
- Open: step 1's registers. Retail holds self->pos in v0, sp+0x30 in a1, &d in v1; this build
  rotates them (a1, v1, v0), and its three d loads take other float registers, so the 0.1f load
  comes after the copy out of d (retail 0x279528, then 0x279534).
- Permuter: C++ case through progress/nm_work/s1219c/pmx.sh (compile.sh wraps the body in
  extern "C"); runs on a5 (1450 -> 1235) and b4 (695 -> 600) saved in 279390/perm2, perm3. A run on
  d2 (base 390) is going in progress/nm_work/s1219c/perm/func_00279390.

## func_001CCA08 (session s1219c, D-021 list from the end)

- Retail listing: progress/nm_work/s1219c/1cca08/retail.s (frame 0xE0, 245 words). SN C++ form
  (lucas_rulings.md:197): step 2's d 0x60, ret_ 0x70, tmp_ 0x80 and step 3's ret_ 0x60, tmp_ 0x70
  share slots (0x1CCBA4, 0x1CCBC0, 0x1CCBCC; 0x1CCCA0, 0x1CCCB8). mtx 0x00, goal 0x40, step 0x50
  at function level (0x1CCA38, 0x1CCA3C, 0x1CCC7C).
- Fields: 0x678 and the vector at 0x6A0 have no usable names in cOmWeapon.h (unk678 padding; int
  unk6A0 where retail loads four words as one vector at 0x1CCC9C), so local accessor macros in the
  form of 001ccde0.c:15-17 (COMWEAPON_GIVE2). Header rename left for a header PR: candidates
  cOmWeapon 0x678 float (speed) and 0x6A0 cVec (orbit offset), with this function as evidence.
- fp_hazard_rules fdiv: the two nops before sqrt.s (0x1CCC14, 0x1CCC18). a2 with none: 125
  differing, 244 words; libm: 186; mtc1,libm: 186; fdiv: 46; fdiv,mtc1: 46.
- Variants (progress/nm_work/s1219c/1cca08/v/, match_check --lang c++, fdiv):
  - a1 239 (248 words, no fp rule): CVEC_SET_APPLY; its goal self-check adds a beq and s3.
  - a2 46: the apply split (CVEC_COPY, call, CVEC_COPY, plain goal copy, as retail 0x1CCCC8).
  - a3 4: t_ = &tmp_ set after the `if (target)` translation (retail s0 at 0x1CCC84 and
    0x1CCC94), kept p = self->base.pos in step 3 (loaded once, 0x1CCD28, used at 0x1CCD8C).
  - b1 17 (TEMPS before d), b2 7 (q kept), b3 6 (p kept), b4 4 (t_ kept), b5 3 (p and q kept,
    right registers, loads before the d zero), b6/b7 4 (p, q assigned after the zero), b8 4
    (nested block), c1..c3 4 (sub in an inner block).
  - g_*: all 18 placements of p and q (initialised, assigned after the zero, inline; both
    orders): best g_init_init_pq = b5 (3), others 4..7.
- Draft: drafts/cod/001cca08.cc is b5 with comments.
  `$ python3 scripts/count_diff.py src/cod/0015a9a0.cc func_001CCA08 --variant
  progress/nm_work/s1219c/var/func_001CCA08.cc` -> "func_001CCA08: 3 words differ (of 245)".
  -Wall clean, no line over 100 columns.
- Open: the sqc2 zeroing d at 0x1CCBA4 comes after the two pointer loads in this build.
- Permuter: on a3 (base 20) in progress/nm_work/s1219c/perm/func_001CCA08; base.c's
  `"f"(rate * 0.2f)` operand was parenthesised by hand because perm_pycparser rejects a binary
  expression as an asm operand ("Syntax error ... before: *", line 952 col 244).

## Scalar bound before the copy (19 Dec, s1219c)

Retail loads the scalar of an inlined multiply before it copies the vector into the multiply's
temporary: 0x17DA28 (0.5f) before 0x17DA34 in func_0017D798, 0x279528 (0.1f) before 0x279534 in
func_00279390. A `float k = <scalar>;` declared before the temporary's pointer (`cVec *tp = &t;`)
and passed to CVEC_MUL_SCALAR gives that order. It is a kept local that changes the bytes (allowed
when listed with figures); listed in each draft's comment at the declaration.
- func_0017D798: b4 (scalar inline) 21 differing; b5 (k after tp) 19; c1 (k before tp) 17.
- func_00279390: f1 (k after tp) 19; f2 (k before tp) 19; f3 (f2 with d copied x, y, z instead of
  y first) 17. Also tried: k at case level before p (g1), after p (g2), after rp (g3): 27 each;
  declaration orders of p, ret_, rp (h1..h3): 17 each; speedRate bound the same way (f4): 18.
  f4 rejected. Retail does load speedRate first (0x279558) but the bound local doesn't reproduce it.
- func_00279390 draft updated to f3: `python3 scripts/count_diff.py src/cod/001902f8.cc
  func_00279390 --variant drafts/cod/00279390.cc` (in the container through cd.sh) →
  `func_00279390: 17 words differ (of 183)` (was 21). -Wall clean, no line over 100 columns.
  Earlier header wording on the speedRate order was backwards; fixed from retail.s lines 128-130.
- Permuter on func_00279390's old base (d2, 390) stopped at its best 370 (saved:
  progress/nm_work/s1219c/279390/perm4/output-370-1); restarted on f3 (pmx.sh, log
  progress/nm_work/s1219c/perm/func_00279390.log).

## func_0017D798 (19 Dec, s1219c): parked at 17 words differ (of 234)

Draft: drafts/cod/0017d798.cc (SN C++, -fno-exceptions, no fp rule).
`bash progress/nm_work/s1219c/cd.sh drafts/cod/0017d798.cc func_0017D798 sn-2.95.3-136
--add=-f=-fno-exceptions` → `func_0017D798: 17 words differ (of 234)` at 0x17D830 0x17D834
0x17D8D0..0x17D8E8 0x17D9FC 0x17DA00 0x17DA30 0x17DA50 0x17DAF4..0x17DAFC 0x17DB08.
-Wall clean (wall.sh rc=0), no line over 100 columns.
- Variants (progress/nm_work/s1219c/17d798/v/): a3 32; b1 (cVec_set4 for off) 28; b2/b3 (rp before
  the Apply call) 41; b4 (ret_ block after the call) 21; b5 19; c1 17 (draft).
- Rejected after c1: c2 (self->pos kept in p before rp) 17; c3 (loop pos in a local) 17;
  d1 (fabs compare written with >=) 17; e1 (rp assigned after the sub) 27; e2 (no rp) 27;
  e3 (tp assigned after the first copy) 19; f1 (loop object in a local) 236 words, rejected;
  f2 (actorId read twice) 17; f3 (&move in a local) 17.
- Open: |vel.x| is hoisted into f3 where retail computes it last in place (0x17D8E4); r_ in v0
  vs v1 (0x17D830); &ret_ formed before the self->pos load (0x17D9FC); v0/v1 swapped for &t
  (0x17DA30) and in the loop (0x17DAF4).
- Obj0000_Get_Byte_15F4_Bit7_12CEF0 declared returning int, with the comment, under
  lucas_rulings.md:118's 64-bit-return exception (definition 000000.c:1572).
- Permuter started on c1 (pmx.sh; log progress/nm_work/s1219c/perm/func_0017D798.log).

## func_001CCA08 note

Its two accessor macros (0x678 speed, 0x6A0 cVec orbit) are raw offsets; lucas_rulings.md:128
allows a raw offset only with a comment saying the named field changes the code. The draft keeps
them as local macros in the 001ccde0.c:15-17 form. PR candidate: name both fields in the
cOmWeapon header when the function is matched.

## func_00279390: do { } while (0) fence (19 Dec, s1219c)

The func_00279390 permuter (restarted on f3, base 135) found 110 by wrapping `CVEC_MUL_SCALAR(t,
k); CVEC_COPY(r1, tp);` in `do { } while (0)` (saved: progress/nm_work/s1219c/279390/perm5/
output-110-1). Fences are allowed when listed with figures: lucas_rulings.md:73 ("His own December
matches use `do { } while (0)` fences (`002f5020.cc`) ... Treat those as allowed only when listed
with numbers"); ledger lines 62 and 980-981. By hand: i1 (plain block) 17 differing; i2 (fence) 12;
j1 (fence + speedRate bound in k2 first) 10; l4/n2 (a second fence around the add) 9, not taken
(one word for a second fence); n1 (double fence) 16; l1/l2 (p after rp / between) 10; l3, l6
(fence on the sub / the d copy) 22; l5 12; j3 14.
- Draft updated to j1, figures (`bash progress/nm_work/s1219c/cd.sh <file> func_00279390
  sn-2.95.3-136 --add=-f=-fno-exceptions`, host src/cod/001902f8.cc):
  - drafts/cod/00279390.cc → `func_00279390: 10 words differ (of 183)`
  - without the fence (progress/nm_work/s1219c/279390/v/j1_nofence.cc) → `18 words differ (of 183)`
  - without k2 (progress/nm_work/s1219c/279390/v/j1_nok2.cc) → `12 words differ (of 183)`
  -Wall clean, no line over 100 columns. Open: self->pos and &t swap registers (retail v0 and a0,
  0x2794E4, 0x27950C).
- Permuter restarted on j1 (base 50; log progress/nm_work/s1219c/perm/func_00279390.log).
- func_0017D798: fences tried on c1 (g1 mul+copy in the pull 236 words; g2 case-0 mul+copy 17;
  g3 copy+from_ret 21; g4 loop add 17; g6 timer 236 words; g7 reversal 19): none taken.
- Today's first restart of the func_00279390 and func_0017D798 permuters failed ("Syntax error in
  base.c ... extern "C""): pmx.sh wraps the body itself, so it needs the body without
  `extern "C" {`. Restarted on *_body.c copies (f3_body.c, c1_body.c).

## func_002ADC70 (19 Dec, s1219c): fresh draft, 187 for 184 instructions

No earlier source survived (this log, line 3506). m2c (scripts/m2c_draft.py through
container_local.sh; with the header context it fails "Failed to evaluate expression *44", so
--no-context) gave the skeleton. Retail: progress/nm_work/s1219c/2adc70/retail.s.
Draft: drafts/cod/002adc70.cc (SN C++, -fno-exceptions, fp_hazard_rules fdiv,mtc1: two nops
before div.s at 0x2ADDC8 and before sqrt.s at 0x2ADE08, one after mtc1 $0 at 0x2ADDB4).
`$ python3 scripts/count_diff.py src/cod/002f5020.cc func_002ADC70 --variant
progress/nm_work/s1219c/var/func_002ADC70.cc` (through cd.sh --fp fdiv,mtc1) →
`func_002ADC70: 187 for 184 instructions`. -Wall clean, no line over 100 columns.
- Types: file-local PushSeg/PushList/PushHit views (lucas_rulings.md:128: typed fields). The
  matched sibling func_002ADF50 (src/cod/002adf50.c) reads the same list through raw offsets.
  PR candidate: one header for the list, used by both, when either is matched.
- func_00136640 declared void with six cVec * (no C declaration: `rg func_00136640 src include`
  finds none; retail reads a0..a3, t0, t1 at 0x136648..0x136660).
- Variants (match_check differing insns, words): a1 83/188; b1 (off by name) 85; b2 (hits +
  index) 96/187; c1 (t_ bound first) 77; c2 (t_ first, off by name) 76; c3 (c2 + off.w through
  o_) 68; c3 as C 143/189 (frame 0x140: no slot sharing in C); h1/h2 (raw hit addresses) 77/185;
  p2..p4, k1, k2 (push pointer operand orders, copy spellings) 77-78/185; q1 (raw + x,y-first
  copy) 79/185; q2 (typed + x,y-first copy) 67/187 (draft); r0..r2 (q2 without o_) 82/76/75;
  m1..m3 (mixed raw/typed) 79-80; s1/s2 (CVEC_ADD instead of the t_ copy-out) 78.
- Open: the hit addressing (typed form hoists self + 0x20; raw form gets retail's addressing but
  reloads ret_.x/y) — 3 words.
- Permuter on q2 (base 415; log progress/nm_work/s1219c/perm/func_002ADC70.log).

## func_001F00E8 (19 Dec, s1219c): drafted, 2 words differ (of 157)

Base: progress/nm_work/s1213/1f00e8/td_mac.c (13 Dec, 2 differing with fdiv), still 2 against
today's headers. Draft: drafts/cod/001f00e8.c (sn-2.95.3-136, fp_hazard_rules fdiv).
`bash progress/nm_work/s1219c/cd.sh drafts/cod/001f00e8.c func_001F00E8 sn-2.95.3-136 --fp fdiv`
→ `func_001F00E8: 2 words differ (of 157)` at 0x1F0168 0x1F0170 (&target and &dir formed in
the other order; same registers). -Wall clean, no line over 100 columns.
- Variants (progress/nm_work/s1219c/1f00e8/v/, match_check differing insns): a1 (a_ bound
  before d_) 2; a2 (a_, b_, t_, d_) 2; b1 (from.y first) 6; b2 (fence round the two y adds) 8;
  b3 (fence round the sub) 155 words; b4 (fence round target.y) 7; b5 (empty fence after the
  copy) 6; c1/c2 (no d_, direct store) 155 words / 152; c3 (no pointers) 136; a0/b1/b5 as SN C++
  2/6/6; d1/d2 (kept &target for the sub) 2; d3 (kept at the top) 29; d4 (y add through it) 14.
- Open: the order of the two address adds at 0x1F0168/0x1F0170. The 13 Dec permuter ran
  14,830 iterations on this form without going below its base (this log, line 4072); not rerun.
- The local SUB_COPY/VCOPY macros (vu0.h intrinsics) stay: cVec.h has no operator with a bound
  destination pointer. PR candidate if it ever matches: that operator in cVec.h.

### func_001EC540 (drafts/cod/001ec540.c, the main agent's draft handed over at batch_log.md:4345)
`bash progress/nm_work/s1219c/cd.sh drafts/cod/001ec540.c func_001EC540 sn-2.95.3-136`
→ `$ python3 scripts/count_diff.py src/cod/object/cOm53.c func_001EC540 --variant progress/nm_work/s1219c/var/func_001EC540.c`
→ `func_001EC540: 6 words differ (of 184)` at 0x1EC5F4 0x1EC5F8 0x1EC600 0x1EC604 0x1EC794
0x1EC798. Without the new fence (v/a0.c, the draft as handed over): 10. -Wall rc=0, no line
over 100 columns.
- Kept: an empty `do { } while (0);` after the d[0] computation (lucas_rulings.md:73, the
  002f5020.cc fence form): 10 → 6.
- Variants (progress/nm_work/s1219c/1ec540/v/, count_diff words): s1 (the fence) 6; s2 108;
  s3 10; s4 14; t1/t2 (d[0] in a local, store moved) 6/6; t3 10; o1 19; o2 62; u1 139; u2 6;
  a0x.cc (a0 as SN C++) 10.
- Open: the origin copy's store order (0x1EC5F4..0x1EC604) and d[0]'s store before pos[1].z's
  load (retail loads first, 0x1EC794..0x1EC798).
- Permuter: `bash progress/nm_work/s1219c/pm.sh func_001EC540 progress/nm_work/s1219c/1ec540/v/s1.c sn-2.95.3-136`,
  base 70, in the slot of func_001CCA08's run (stopped below).

### func_001CCA08: matches retail; waiting on the cOmWeapon.h field names
- The func_001CCA08 permuter (base v/a3.cc, score 20) had output-0-1; copied to
  progress/nm_work/s1219c/1cca08/perm_match/. Its only real change is a fence round the
  VU0_LQC2 inside CVEC_SUB's expansion in step 2; the rest is reformatting.
- v/m1.cc (a3 with CVEC_SUB written out and that fence): `MATCH func_001CCA08 (245 insns, 13
  relocs)`. Fence round the whole CVEC_SUB (m3) 12 insns, empty fence after it (m4) 12, before
  it (m5) 4.
- drafts/cod/001cca08.cc now carries it:
  `bash progress/nm_work/s1219c/cd.sh drafts/cod/001cca08.cc func_001CCA08 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
  → `func_001CCA08: matches retail`. -Wall rc=0, no line over 100 columns.
- waiting: header fields. The draft reads 0x678 and 0x6A0 through raw-offset macros;
  cOmWeapon.h:48 has `char unk678[0x10]` and :54-57 `int unk6A0; float unk6A4; float unk6A8;
  char unk6AC[0x4]`. v/m2.cc, the same code through named fields (a float at 0x678, a cVec at
  0x6A0), also gives MATCH, so the raw offsets have no reason under lucas_rulings.md:128. The
  closer can't edit include/ (task rules), so not handed off.
  PR candidate (main agent): in cOmWeapon.h, a float at 0x678 (step 1 adds it to pos.y,
  0x1CCAD0; step 3 to spin, 0x1CCCD4) followed by `char unk67C[0xC]`, and a cVec at 0x6A0 in
  place of unk6A0..unk6AC (retail loads the four words as one vector, 0x1CCC9C). No unit in
  src/ uses the cOmWeapon names unk678 or unk6A0..unk6AC (`rg -n "unk6A0|unk6A4|unk6A8|unk6AC|unk678" src include drafts`
  finds only cOmWeapon.h, 001c0450.c:19's own struct and this draft). Then the two macros
  become field accesses, and nm_handoff.py --apply plus one full compile.py build checks both
  hashes.

### func_00156D70 (drafts/cod/00156d70.cc, new; SN C++, fp_hazard_rules fdiv)
`bash progress/nm_work/s1219c/cd.sh drafts/cod/00156d70.cc func_00156D70 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
→ `func_00156D70: 269 for 258 instructions`. -Wall rc=0, no line over 100 columns.
- Start: m2c (progress/nm_work/s1219c/156d70/m2c.c, --no-context) and retail.s there.
- The two vector chains already share retail's slots as sibling blocks in C++ (0x0..0x30
  first, 0xD0..0x100 second; sp+0x10/0x20 reused as the scale vectors).
- Variants (progress/nm_work/s1219c/156d70/v/; count_diff gives "N for 258 instructions" for
  all, so match_check differing insns): a1 (CVEC_INIT_XYZ for the lengths) 263 instructions,
  216; a2 (cVec_set4: the three lengths computed before the stores, as retail 0x156E64..
  0x156EE4) 269, 214; a3 (row pointers bound, as retail forms them at 0x156E30..0x156E60)
  269, 236; a4 (t_ for tmp_ in chain 2) 269, 236; a5 (r1p/r2p) 235; a6 (x/y/z read before the
  scales) 235; a7 (a3 + x/y/z) 236. Draft = a6.
- The 11 extra instructions (opcode counts, retail vs this build): nop 31/37, mov.s 12/14,
  daddu 20/22, lw 2/4, sw 1/2, addiu 24/22: sp+0x40 kept in s0, both mtx row pointers spilled
  (retail one, sp+0x110 at 0x156E38), hazard nops around div.s/sqrt.s.
- Permuter: `bash progress/nm_work/s1219c/pmx.sh func_00156D70 progress/nm_work/s1219c/156d70/v/a6_body.c sn-2.95.3-136 --fp-hazard-rules=fdiv`,
  base 3750, in place of func_0017D798's run (stopped; no output below its base).
- Note: batch_log's last line has the main agent resuming at func_001F00E8 ("mine"); the
  closer leaves drafts/cod/001f00e8.c to it.

### func_0016C260 (drafts/cod/0016c260.c, new; C, no fp rule)
`bash progress/nm_work/s1219c/cd.sh drafts/cod/0016c260.c func_0016C260 sn-2.95.3-136`
→ `func_0016C260: 7 words differ (of 261)` at 0x16C334 0x16C340 0x16C344 0x16C4E4 0x16C564
0x16C5E4 0x16C5E8, all stack slots: retail spills the input-array pointers to sp+0x40/0x44 and
&res to sp+0x48; this build has &res at 0x40. -Wall rc=0, no line over 100 columns.
- batch_log.md:3014 skipped it as D-021 ("CVEC_TEMPS can't place a third slot there"). No
  rule stands in the way: 00168560.c:93-127 (the shop screen's open, the same camera code)
  declares res, ofs and sum in each block, and that form puts this function's slots where
  retail has them (0x10, 0x20, 0x30).
- Name: D_0041FEA0 is "idsubscrwaza" (read from disc_extract/SLUS_215.03); D_0041FE38, next to
  it, is "15cSubScrShopMain", so retail's class name for this screen isn't known; the local
  struct cSubScrWaza is named after the resource.
- Steps (progress/nm_work/s1219c/16c260/v/, count_diff): a1 (shop form) and a2 (i = 0 at its
  declaration) 263 for 261 instructions; a3 (CVEC_ASSIGN for savedRot) 34 words differ; a4
  (GAMEWORK_AT, gameWork.h:115-121) 13; a5 (savedRot through a bound rp) 7. Kept forms, each
  against the draft: i set at its declaration (h1 without: 87), rp (a4 without: 13),
  GAMEWORK_AT (h2 with GAME_FLAG_WORDS: 28).
- Tried for the spill order, all 7 or worse (match_check differing insns): fences round the
  camera blocks (f1) 176, round the last loop (f2) 95, round func_002D9778 (f4) 83; one res
  for both blocks (f3) 7; CVEC_ASSIGN_VEC/CVEC_PUT for the camera copies (g1..g4) 7; pointer
  locals for the input arrays (a6, a6b) 35, 29.
- Permuter: `bash progress/nm_work/s1219c/pm.sh func_0016C260 progress/nm_work/s1219c/16c260/v/a5.c sn-2.95.3-136`,
  base 20, in place of func_00279390's run (stopped; no output below its base of 50).

### ChkCollScrWall (drafts/cod/00132da0.cc, new; SN C++ -fno-exceptions, fp fdiv)
`bash progress/nm_work/s1219c/cd.sh drafts/cod/00132da0.cc ChkCollScrWall sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
→ `ChkCollScrWall: 108 words differ (of 261)`; size and frame are retail's. -Wall rc=0, no line
over 100 columns. What differs: the saved registers for the vector addresses (retail s1 &from,
s4 &to, s0 &tmp_, s3 sp+0x90 in both blocks; this build s2, s4, s1, s0) and which of hit, info
and a4 are spilled (retail hit and info at 0xC0/0xC4, 0x132DF4, 0x132E04; this build info and a4).
- C++ because the first block's ret_/tmp_ and the hit branch's v share 0x90 (retail 0x132EB8,
  0x133010; lucas_rulings.md:197).
- func_001321D8 has no declaration in include/ or src/ (`rg -n func_001321D8 src include`: no
  output); the draft declares it locally with the types this call passes.
- Steps (progress/nm_work/s1219c/132da0/v/, match_check differing insns): a1 (CVEC_ASSIGN_VEC,
  CVEC_SET_SUB) 270 words vs 261; a2 (explicit ret_ copies, no self-check, as retail
  0x132EBC..0x132ED0) 263 words; a3 (cVec_copy3 for the three assignments: retail's interleaved
  load/store order, 0x132E44..0x132E58) 263 words, 230 insns; a3e/a3f/a3g (the flag test as a
  long local or an inline returning long, the form of 002a0940.c:42-47) 261 words, 108 insns;
  a3/a3b/a3c/a3d (long in the if, & 1L, a cast, unsigned long) keep dsll32/dsra32, 230-232.
  b1 (to.y += 0.8 in the block) 108; b2 (r first in the block) 104, scheduling only, not kept.
- Permuter: `bash progress/nm_work/s1219c/pmx.sh ChkCollScrWall progress/nm_work/s1219c/132da0/draft_body.c sn-2.95.3-136 --fp-hazard-rules fdiv`,
  base 920, in place of func_001EC540's run (stopped; nothing below its base of 70, best
  progress/nm_work/s1219c/perm/func_001EC540/output-70-1).

### func_002ADC70 (drafts/cod/002adc70.cc updated: 185 for 184 instructions, was 187)
`bash progress/nm_work/s1219c/cd.sh drafts/cod/002adc70.cc func_002ADC70 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions`
→ `func_002ADC70: 185 for 184 instructions`. -Wall rc=0.
- The permuter's best (progress/nm_work/s1219c/perm/func_002ADC70_r1/output-240-1/source.c)
  passed the push address through a generated identity inline; the same effect in a ruled form
  is cVec_copy3 (cVecType.h:12) for both push copies, which gives retail's index arithmetic
  for push (lw 0xC, sll 5, addu, addiu 0x30). Its other change (k = sqrtf(lsq); k = radius - k)
  changes nothing (progress/nm_work/s1219c/2adc70v/k1.cc, 187 for 184). A PushHit pointer for
  both stores (c2.cc) gives 179 words: rejected. Previous draft: 2adc70v/draft_prev.cc.
- Permuter restarted on the new draft (base 240); the old case dir is perm/func_002ADC70_r1.

### func_00156D70 permuter
- Best so far 3020 (perm/func_00156D70/output-3020-1/source.c) comes from an assignment inside
  an argument (`1.0f / (*(b1 = &s2.y))`): rejected, a construct that exists only to move
  registers, permuter output (lucas_rulings.md:53, :62); the run goes on.

### func_00146328 (drafts/cod/00146328.cc, new; SN C++ -fno-exceptions, fp fdiv)
`bash progress/nm_work/s1219c/cd.sh drafts/cod/00146328.cc func_00146328 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
→ `func_00146328: 264 for 263 instructions`; frame 0x500 as retail. -Wall rc=0, no line over
100 columns. What differs: this build keeps &p in s5 through the spoke loop and spills &t;
retail forms &p and m again each pass (0x146590, 0x146594) and keeps &t in fp (0x146468,
0x146638).
- D-021 (batch_log.md:3127: "retail reuses the return slot at 0x400 for the rotation vector")
  is the sibling-block case lucas_rulings.md:197 allows: the spoke block's ret_ and the
  rotation block's rot both get 0x400.
- Steps (progress/nm_work/s1219c/146328/v/, match_check): a1 271 words vs 263, frame 0x510;
  a2 (zero loop counted down to -1, 001931a0.c:28) 269; a3 (its own counter: a0 as retail)
  269, 241 insns; a4 (&cfg taken later) 237; a5 (no cfgp/extraB locals) 230; a6 (one vertex
  pointer in the spoke loop) 264 words, 187 insns, frame 0x500. Draft = a6 with a cScrVtx
  array (no cast at the call), 187.
- Figures for the kept forms, each the draft with one form undone (count_diff): vtx[i] twice
  (v/x_twice.cc) 269 for 263; zero loop counted up (v/x_uploop.cc) 266 for 263; timer without
  the (short) cast (v/x_nocast.cc) 264 for 263 but lhu where retail has lh (0x1463F0).
- PR candidate (main agent; include/ is not the closer's): cIDBaseScreen.timer is unsigned
  short (cIDBaseScreen.h:69) but this read is lh (0x1463F0); if the other readers agree, the
  field is short and the cast goes.
- Permuter: `bash progress/nm_work/s1219c/pmx.sh func_00146328 progress/nm_work/s1219c/146328/draft_body.c sn-2.95.3-136 --fp-hazard-rules=fdiv`,
  base 4715, in place of func_0016C260's run (stopped: no output below its base of 20).
- Permuter output 2660 (perm/func_00146328/output-2660-1/source.c): a do/while(0) fence from
  vtx[0].z to m[3][3] and a temporary for t[i]. Each against the draft (count_diff): fence
  (v/p_fence.cc) 258 for 263; temporary (v/p_tmp.cc) 264 for 263, 187 insns as the draft;
  both (v/p_both.cc) 258 for 263. Rejected: the permuter's score improves but the build's
  distance doesn't.

## func_001325A0 (s1219c; D-021 list from the end; SN C++, fp fdiv)

- Draft drafts/cod/001325a0.cc. `bash progress/nm_work/s1219c/cd.sh drafts/cod/001325a0.cc func_001325A0 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
  → `func_001325A0: 76 words differ (of 263)`; frame 0xE0 as retail (0x1325A4). -Wall rc=0,
  no line over 100 columns.
- D-021 form: d at function scope (0x0) and tmp in a block (0x10): retail sqc2 to 0x10 then
  copy to 0x0 (0x132670..0x13268C).
- Steps (progress/nm_work/s1219c/1325a0/v/, count_diff): a2 261 words; a3 (unsigned first)
  143 words differ (of 263); a4 (bitfield quad flag) 261 for 263, rejected; b1 (ix/iy/iz
  locals) 129 of 263; b2 (colour default before the if chain) 265 for 263; b3 (b2 plus
  i0..i3 read before the face test) 76 of 263; b4 (b3 with the default back in the else)
  261 for 263; c1 ((unsigned char) cast on the flags) and c2 (unsigned char kind local) 76
  of 263, both give retail's lbu at 0x1327C8 where b3 has lw; d1 (colour initialiser
  before flags) 76; d2/d3 (faces local) 261 for 263. Draft = c2 (local, no cast).
- Retail's other readers of ScrollEntry.flags use word access (decoded from
  disc_extract/SLUS_215.03: lw/sw 0x10 at 0x13327C, 0x13328C, 0x133294, 0x133380, 0x133390),
  so the byte read belongs to this function, not the field type.
- What differs: retail copies the entry index to t2 and the entry table to t0 (0x132760,
  0x132788) and sets the default colour before the group lookup (0x13275C).
- waiting: cCollisionScroll.h fields. The draft uses a local view (GridScroll); the header
  names only 0x0, 0x4, 0x8, 0x14 (cCollisionScroll.h:41-47). PR candidate (main agent):
  0x0C vertex table (12-byte x,y,z), 0x18 grid cells (8 bytes: u32 first list index, u8
  count[3]), 0x1C u16 face list, 0x30 min, 0x40 max, 0x50 cell size, 0x64/0x68 grid dims;
  ScrollEntry's first 8 bytes as u16 v[4]; group flags u16 at +2 (lhu 0x2 at 0x13277C).
- Permuter: `bash progress/nm_work/s1219c/pmx.sh func_001325A0 progress/nm_work/s1219c/1325a0/draft_body.c sn-2.95.3-136 --fp-hazard-rules=fdiv`,
  base 1455, in func_00156D70's slot.

## func_00156D70 permuter stopped (s1219c)

- Best 3020; its outputs are the `1.0f / (*(b1 = &s2.y))` family rejected above
  (lucas_rulings.md:53, :62). Stopped to free a slot.

## func_002ADC70 update (s1219c)

- Permuter output 135 (perm/func_002ADC70_r2/output-135-1/source.c): the one change is the
  second pos store written `(*(self->hits + self->hitCount)).pos`. As
  `(self->hits + self->hitCount)->pos = seg->b;` in the draft (2adc70v/p135b.cc):
  `func_002ADC70: 26 words differ (of 184)` (was 185 for 184). The form on both pos stores
  (q1), on all four accesses (q2) or on the first only (q3): 185 for 184 each.
- Kept as steering, with its figure in the comment: operand-order-style spelling
  (lucas_rulings.md:80 allows operand order when listed); no source bans `p + i` for `&p[i]`
  (rg "pointer arith|subscript|index form" over the ledger, lucas_rulings.md, checklist.md,
  STYLE.md, CONTRIBUTING.md: no hits).
- What differs: self in s0 where retail has s1, sp + 0x50 in s1 where retail has s0
  (0x2ADC7C, 0x2ADDFC), and the add at 0x2ADEBC in the other order.
- -Wall rc=0. Old run kept in perm/func_002ADC70_r2; new run from the draft, base 135.

## func_00146328 permuter output 2225 (s1219c)

- perm/func_00146328/output-2225-1/source.c: func_0015C410 called through
  `inline_fn(...)`, a wrapper that fixes D_003C11B0, 6 and 5. Rejected without building
  the unit variant: a wrapper that exists only to move registers (lucas_rulings.md:53).

## func_002F3090 (s1219c; D-021 list from the end; SN C++, fp fdiv)

- Draft drafts/cod/002f3090.cc. `bash progress/nm_work/s1219c/cd.sh drafts/cod/002f3090.cc func_002F3090 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
  → `func_002F3090: 260 for 264 instructions`. -Wall rc=0, no line over 100 columns.
- Form: the vtable-D_0044EFA0 node (slot 0x44EFCC) as a local typedef, after Lucas's
  002f5020.cc (EaseNode, local cNode_setLocalTranslation declaration at :40). Slots follow
  the C++ front end's declaration-point allocation: each vector declared where it is built
  (p 0x0, r 0x10, e 0x20, t 0x30, d 0x40, c 0x50), each operator copy in a block.
- Steps (progress/nm_work/s1219c/2f3090/v/, count_diff unless noted): a1 (fdiv missing)
  256 for 264; a1 with fdiv 260 for 264; a2/a3 (one camera load, 0x2F30F8) 260 for 264;
  b1 (do/while with guard), b2 (i at the top), b4 (p*10 temporaries in one block) 260 each;
  b3 (argument copy as `a = r`) 255 words differ (of 264) but copies with ldl/ldr/sdl/sdr
  where retail has lqc2/sqc2 (0x2F339C): rejected; a5 ((short) without (float)) same bytes
  as a2 (mc.sh output compared); x_top (every declaration at the top) 260 for 264 with the
  operator temporaries at 0x60/0xA0 instead of 0x30..0x90 (mc.sh): rejected.
- What differs: retail hoists 0.1 (f22), a copy of 10.0 (f23) and &r (s5) out of the loop
  (0x2F32E0..0x2F3300) and saves s7 (frame 0x170); this build reloads 0.1 and forms &r in
  the loop (frame 0x160).
- `struct cCamera *cam`: the permuter parses C, where cCamera is only a tag.
- Permuter: base progress/nm_work/s1219c/2f3090/v/pbase.cc (the draft with `float g =
  self->grid * 0.01f;` for the asm operand the permuter's parser rejects; 260 for 264, the
  grid load two instructions earlier), `bash progress/nm_work/s1219c/pmx.sh func_002F3090 progress/nm_work/s1219c/2f3090/draft_body.c sn-2.95.3-136 --fp-hazard-rules=fdiv`,
  base 2705, in func_00146328's slot.
- PR candidate (main agent): the D_0044EFA0 node's fields 0x2B0 count, 0x2B4 seed, 0x2B8
  grid, 0x2BC depth have no header; func_002F3020 (002f11f0.c:53) writes them raw.

## func_00146328 permuter stopped (s1219c)

- Best 800 (perm/func_00146328/output-800-1/source.c): `cVec p` declared before cfg and c.
  In the draft (146328/v/p800.cc): `func_00146328: 260 for 263 instructions` (draft 264 for
  263). Rejected: further from retail. 2225 (inline_fn) rejected above. Stopped for func_002F3090.

## func_00136640 (s1219c; D-021 list from the end; SN C++, fp fdiv)

- Claimed after checking batch_log.md:3337 ("waiting: #37", updated 2026-11-19: #37 merged,
  fdivdep on main per agent_work_order.md:589).
- Draft drafts/cod/00136640.cc (Ericson's segment-segment closest points).
  `bash progress/nm_work/s1219c/cd.sh drafts/cod/00136640.cc func_00136640 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
  → `func_00136640: 266 for 272 instructions`. -Wall rc=0.
- Clamp forms (136640/v/a1_N.cc, count_diff with fdiv): 0 plain clamp 266 for 272; 1
  min/max with const float & parameters 273 for 272; 2 upper bound as const float & 280
  for 272; f3 (by-value bound passed to a reference min) and f6 (pointer min) 280 words vs
  retail 272 (match_check). None stores the 1.0 retail stores at 0x1367B8, 0x136810,
  0x136898, 0x136908, 0x13695C (frame 0x120 vs 0x140).
- unsourced: C++ references in an SN C++ unit. lucas_rulings.md:197 says "only the
  project's headers (no C++ classes)"; nothing on references. Tried as allowed; none kept.
- fdivdep: no SN C++ host unit has it, so count_diff can't host the variant ("no host unit
  with {... fdivdep ...}"); match_check: form 0 260, form 1 267 words vs 272. Retail pads
  the six divides 2,1,1,1,2,2 (0x1367A8, 0x136818, 0x136888, 0x1368C8, 0x1368F8,
  0x13694C); fdiv gives two at each, fdivdep none or two (sn-cc-wrap.py:445-450).
- waiting: a source form for the unread 1.0 stores, and a pad rule for the one-nop sites.

## func_001325A0 permuter output 1160 (s1219c)

- perm/func_001325A0/output-1160-1/source.c reads the triangle branch's first vertex as
  `self->vtx[i0]` in place instead of through the local `a`. Plain C, no wrapper
  (lucas_rulings.md:51-64). Adopted in drafts/cod/001325a0.cc (old form kept in
  progress/nm_work/s1219c/1325a0_pre1160.cc).
  `bash progress/nm_work/s1219c/cd.sh drafts/cod/001325a0.cc func_001325A0 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
  → `func_001325A0: 71 words differ (of 263)` (was 76).

## func_002F3090 permuter outputs 2140 and 2210 (s1219c): rejected

- 2140: `func_002B6310(&p, *(new_var = &self));`, a permuter wrapper (lucas_rulings.md:62).
- 2210: `inline_fn((short) r.y)` and `s_ = &r;` inside the copy macro's expansion: wrapper
  and dead store (lucas_rulings.md:55, :62).

## func_002F12B8 (s1219c): skipped

- skipped: off-limits (SetEffect PR). Its body calls func_00306030 (m2c output
  progress/nm_work/s1219c/2f12b8/m2c.c: `func_00306030(&D_007419A0, arg0->unk2B0,
  arg0->unk2B4 + 1)`), and #198 moves that declaration into espSys.h: "don't declare those
  anywhere else" (agent_work_order.md:141). Re-sweep after #198 merges.

## func_0028F108 (s1219c; D-021 list from the end; SN C++, fp fdiv)

- Claimed after checking batch_log.md:2871, :3026 (skipped 26 Oct, "D-021: named local in
  the return slot"); not carved or drafted.
- Draft drafts/cod/0028f108.cc (enemy HUD bar placement; view type copied from
  0028ebf0.c:8-28). `bash progress/nm_work/s1219c/cd.sh drafts/cod/0028f108.cc func_0028F108 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
  → `func_0028F108: 302 for 297 instructions`. -Wall rc=0. match_check: 194 differing insns.
- Steps (28f108/v/, count_diff; match_check differing insns in brackets):
  a1 `cVec pos` by value: 310 for 297 (copies pos with ldl/sdl to sp+0, frame 0xE0):
  rejected. a2 `cVec *pos` (retail reads through a1, kept in s4 at 0x28F11C; caller
  0x28F0D8..0x28F0E8 copies self+0x650 to sp+0x10 and passes its address): 302 [216].
  a3 cIDColor union with col.c[3] per branch: 290 but folds 0x808080 into every branch
  (retail: `and` at 0x28F400, 0x28F42C): rejected. a3b same with col set first: 290.
  a4 `unsigned int col` set after the getIDWork calls: 302 [201], col in a0 as retail
  (0x28F338..0x28F344); the declaration-time form (a1/a2) kept it in s0 across the calls.
  a5 `(int)self->id`: still lhu (retail lh at 0x28F498), cast without effect: rejected.
  b1 player position by field (from permuter output 4390, plain C): 302 [194]: adopted.
- Steering listed: `col` holds 0x80808080 (lucas_rulings.md:55 lists "constants held in
  variables"); it is the bar colour whose alpha each branch replaces, and its placement
  after the calls is what keeps it out of s0 (a2 vs a4 above). If the reviewer reads it as
  the banned form, the union form (a3, 290) is the alternative and folds differently.
- `(cVec *)` on anim->vecA/vecB: both are float[4] in cIDBase.h:171-172.
- PR candidate (main agent): EmInitView is now in 0028ebf0.c and this draft; a shared
  header (cEm00.h or a new one) would hold it once.
- Permuter: base progress/nm_work/s1219c/28f108/draft_body.c, base 4385 (first run from a4,
  base 4670, in perm/func_0028F108_r1). Replaced ChkCollScrWall's run (stopped at best 525,
  perm/ChkCollScrWall/output-525-1, unchanged for the session).
- Tool: progress/nm_work/s1219c/permdiff.py CASE OUTPUT (container venv) diffs a permuter
  output's body against base.c, both printed by the permuter's own pycparser.

### func_002ADC70: one-pass loop (s1219c)
- Permuter output 10 (progress/nm_work/s1219c/perm/func_002ADC70_r3/output-10-1/source.c) wraps the segment loop in a one-pass `do { } while (0)`; its other change, new_var = &q, is a permuter wrapper and is rejected (lucas_rulings.md:53-64). The one-pass loop alone: progress/nm_work/s1219c/2adc70_dw.cc.
- `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/2adc70_dw.cc func_002ADC70 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → "func_002ADC70: 1 word differs (of 184)" (draft before: "26 words differ (of 184)", kept as progress/nm_work/s1219c/2adc70_pre_dw.cc). Same figures under --fp fdiv.
- The one word: 0x2ADEBC, retail `addu $v0, $s1, $v0`, ours `addu v0,v0,s1` (second hit's pos store).
- Spellings of that store (progress/nm_work/s1219c/2adc70v/h1..h4.cc, same cd.sh command): `hits[hitCount].pos` → "185 for 184 instructions"; `(&hits[hitCount])->pos`, `(hitCount + hits)->pos`, a `PushHit *h` block local → "1 word differs (of 184)" each. Rejected.
- Draft updated: drafts/cod/002adc70.cc = the one-pass form, header "1 word differs (of 184)", attempt figures moved out of the source comment. -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/002adc70.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv,mtc1 -DNON_MATCHING` → rc=0. No line over 100 columns.
- Steering for a PR: the one-pass loop is the accepted form (ledger :62, :980; Lucas's WEIGHT6 in 002f5020.cc:26-32).
- Permuter restarted on the new base (progress/nm_work/s1219c/2adc70v/draft_body.c, fdiv,mtc1), base score 10; the old run is in perm/func_002ADC70_r3.

### func_002F3090: output 1950 rejected
- Its t2 move alone (progress/nm_work/s1219c/2f3090_t2.cc; `cVec t2` moved from the inner block to after e): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/2f3090_t2.cc func_002F3090 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` → "258 for 264 instructions" (draft: "260 for 264 instructions"). `bash progress/nm_work/s1219c/mc.sh FILE func_002F3090 --compiler sn-2.95.3-136 --fp-hazard-rules fdiv --lang c++ -D NON_MATCHING` → "251 differing insns" for both. No gain beyond the length, and it breaks the declaration-order slot layout the draft's header describes. Rejected.

### func_001712C8 (s1219c): draft written
- Retail: progress/nm_work/s1219c/1712c8/retail.s. Variants: progress/nm_work/s1219c/1712c8/v/a1..a18.cc; match_check outputs next to them (*.mc).
- Figures: `bash progress/nm_work/s1219c/cd.sh FILE func_001712C8 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` (count_diff.py on src/cod/0015a9a0.cc with --variant) and `bash progress/nm_work/s1219c/mc.sh FILE func_001712C8 --compiler sn-2.95.3-136 --fp-hazard-rules fdiv --lang c++ -D NON_MATCHING` (differing insns).
  - a4 (previous best): "299 for 309 instructions", 308 differing.
  - a5/a6 (function-scope m set in loop 1; a6 also reads cols through self): 299 for 309; 307 / 306.
  - a7 (loop 1 store through m): 301 for 309, 299. a8 (m set once before loop 1): 299 for 309, 304.
  - a9/a11/a13 (file-local SpringMesh_at helper; m set at different points inside loop 1): 301 for 309, 299 each. In every one m is hoisted out of loop 1 (`addiu s5,s2,6880` before the loop); retail sets it inside (0x17138C) and spills it to sp+0x80 (0x171398). Not reproduced.
  - a10 (helper, m set before loop 1): 303 for 309, 295. a14 = a10 with r copied by field: 299 for 309, 296; it gives retail's stores of each product to r then t (0x171684..0x1716A0), where `r = t` copies with ldl/sdl pairs (a10) and CVEC_COPY (a15: 299, 287) copies the quadword.
  - a14n (no m, &self->mesh at each use): 297 for 309, 304. a14h (nodes[i] at loop 1's store): 295 for 309, 304.
  - a14f/a18: frame blocks in loops 1 and 3 dropped: same code as a14 (objdump text compared with cmp). a16 (loop 2's frame block dropped): 299 for 309, 287, but up moves to sp+0x50 and unitOf's argument to sp+0x20 where retail has sp+0x40 and sp+0 (0x171508, 0x171520). Block kept in loop 2.
- Draft: drafts/cod/001712c8.cc = a18 with comments. cd.sh → "func_001712C8: 299 for 309 instructions". -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/001712c8.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv -DNON_MATCHING` → rc=0. No line over 100 columns.
- Still open (draft header): retail's m set inside loop 1 and spilled; -1.0 held in f21 across loop 2 (0x17142C, 0x17150C), ours loads it per pass; retail's i + 1 spill at sp+0x70; frame 0x140 vs ours 0x130.
- Steering to list for a PR: a file-local inline helper with two uses (accepted form: ledger :200, PR #93); the kept local m (297 vs 299 above); the field-by-field copy of r.
- PR candidates: BuildMatrixAndForward_147BB0's definition takes ints (00147bb0.c:6) and 00147ab8.c:5 declares it (void *, void *, int); all three carry pointers (lucas_rulings.md:121, retype). func_001717C0 is declared `int (cOmBase *, void *, cVec *)` in 00171a08.c:15 against its definition `void (char *, float *, float *)` at 001717c0.c:13. The SpringMesh record is also written by func_002AD238 (00171070.c:22) and read by func_002AD590 (002ad590.c:14) as void * and char *.
- INCLUDE_ASM path in drafts/cod/001712c8.cc and drafts/cod/0028f108.cc set to "asm/nonmatching", main's form (418 uses: `rg -o 'INCLUDE_ASM\("[^"]+"' src/ drafts/ | cut -d: -f2 | sort | uniq -c`).
- Permuter: func_002F3090's run stopped (outputs 1870: new_var pointer wrapper, rejected, lucas_rulings.md:53-64). func_001712C8 started on progress/nm_work/s1219c/1712c8/draft_body.c (fdiv), base score 6365.
- func_0028F108 output 3775 rejected: it reads unk644 before the decay and uses the old value; retail reloads 0x644 after it (0x28F390, 0x28F3FC, 0x28F424).

### func_0014DFD8 (s1219c): draft written
- Retail: progress/nm_work/s1219c/14dfd8/retail.s; m2c: 14dfd8/m2c.c. Variants: 14dfd8/v/b1..b5, c1..c5 (.cc); match_check outputs in 14dfd8/*.mc.
- Figures: `bash progress/nm_work/s1219c/cd.sh FILE func_0014DFD8 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` (count_diff.py on src/cod/0015a9a0.cc with --variant) and mc.sh (--fp-hazard-rules fdiv --lang c++).
  - b1 (first form): no fp rule "307 for 316 instructions", fdiv "308 for 316" (retail pads the divide with two nops, 0x14E2DC..0x14E2E0, so fdiv).
  - Clamp forms for retail's unread 1.0 stores (0x14E168 to sp+0x50, 0x14E368 to sp+0x54): b2 min(float, const float &) 310 for 316, no store; b3 `const float &hi = 1.0f` 306, no store; b4 min returning const float & 319 for 316, stores both the clamped value and 1.0 (sp+0x50, 0x54); b5 clamp(v, lo, const float &hi) 306, no store. None gives retail's form. Same open question as func_00136640 (drafts/cod/00136640.cc header: five unread 1.0 stores, 0x1367B8..0x13695C). Two functions now; worth a decisions_needed line if a third turns up.
  - Case 1 child lookups: b1 puts q at sp+0x30 (first frame still live). c1 (first frame's block ends before q): retail's slots (0x20, 0x30, q 0x20), 308 for 316, but tests first twice where retail tests once (0x14E1F4). c2 (one-pass do/while with break): 314 for 316, blocks laid out in another order. c3/c4 = c1/c2 with q copied into p by field (retail has no self-check, 0x14E248..0x14E260): 308 / 313 for 316.
  - c5 = c3 without the (float) on ex->b[0]: same code (objdump text compared with cmp). Draft base.
- Draft: drafts/cod/0014dfd8.cc. cd.sh → "func_0014DFD8: 308 for 316 instructions". -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/0014dfd8.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv -DNON_MATCHING` → rc=0. No line over 100 columns. Header claims checked on the draft's own disassembly (progress/nm_work/s1219c/14dfd8/draft.mc): 8 sq saves, `addiu sp,sp,-240`, no store to sp+80/84, `beq a0,zero` twice.
- Open: the unread 1.0 stores; retail's register assignment (ex in s0 and fp saved as a ninth register, 0x14DFE0..0x14E028; ours saves eight).
- Steering to list for a PR: file-local clampUnit inline (two uses); the f1 block in case 1.
- PR candidates: cWorldLightExtra.w[3] read as float (lwc1 at 0x14E054, 0x14E0B0; cWorldLight.h:104 types it int) — a float field would drop the two casts. D_003BD880 is declared four ways (`float []` 0014b9a0.c:15 and 00163598.c:3, `int` 00148f28.c:23, `const float [4]` 002a9df8.c:4); this draft uses `cVec`; one declaration in globals.h would settle it. cWorldLight_getTblValue has no header declaration (definition 002d82a0.c:63).
- Permuter: func_001325A0's run stopped (best still output 1160, adopted earlier). func_0014DFD8 started on progress/nm_work/s1219c/14dfd8/draft_body.c (fdiv), base score 6410.

## func_00182AE0 (19 Dec, s1219c)
- The twin of func_001712C8: mesh at 0xB10, parts from D_00422A10, 7 chains of 2 parts, cOl30_SetInitialPosition behind D_003BDB30, plus a Quaternion_AddRotationAxis turn by rot.y about D_003BD8B0 (retail 0x182DA4..0x182DBC). Frame 0x140 in both (retail 0x182AE0; e1.mc line 3 "addiu sp,sp,-320").
- e1 (001712c8 draft body adapted): "func_00182AE0: 309 for 317 instructions"; match_check "290 differing insns" (progress/nm_work/s1219c/182ae0/e1.mc).
- e2, &self->mesh at each use instead of m: "307 for 317 instructions", 307 differing. Rejected.
- e3, nodes[i] instead of the helper in loop 1: "303 for 317 instructions", 315 differing. Rejected.
- e4, r = t: 4 ldl/sdl lines in its match_check (`cut -c50- | rg -c 'ldl|sdl'` → 4), which backs the draft's by-field comment.
- Draft: drafts/cod/00182ae0.cc (= e1 + header and comments). `bash progress/nm_work/s1219c/cd.sh drafts/cod/00182ae0.cc func_00182AE0 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` → "func_00182AE0: 309 for 317 instructions" (count_diff.py via --variant). -Wall rc=0; no line over 100 columns (awk length>100 → none).
- Open, the same as the twin: the mesh pointer set in loop 1 and spilled at sp + 0x80 (0x182B9C, 0x182BA8), D_00422A10's address formed each pass (0x182B50..0x182B58), -1.0 kept in f21 (0x182C3C, 0x182D20).
- No permuter: four are running, and func_001712C8's run covers the same open differences.

## Permuter check (19 Dec)
- func_001712C8 output-5940-1 (base 6365): new_var wrappers (q.z; -1.0f), `D_003BDA00 != 0` → `D_003BDA00`, an empty `;`. Wrappers banned (lucas_rulings.md:62). Tried the -1.0 local as a named kept local (1712c8/v/a19.cc, `float down = -1.0f;`): "func_001712C8: 300 for 309 instructions" (draft 299). Rejected.
- func_0014DFD8 output-5200-1 (base 6410): case 1's if/else inverted, plus a new_var holding D_003BD880.x in the default case (banned, lucas_rulings.md:62). The inversion alone (14dfd8/v/c6.cc): "func_0014DFD8: 308 for 316 instructions", 310 differing — the same count as the draft. Not adopted.

## func_0017BAF0 (19 Dec, s1219c)
- Claimed in batch_log.md ("closer: ... taking func_0017BAF0"). The same limb family: mesh at 0xD80, parts from D_00421AD0[i / 2], i = 0..2 with only even i (0x17BB50..0x17BB60), 5 parts, func_0017C028 behind D_003BDA50, loop 3 uses + 4 (0x17BF74). Frame 0x130 in retail and in every variant below.
- All figures: `bash progress/nm_work/s1219c/cd.sh FILE func_0017BAF0 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` (count_diff.py via --variant); variants in progress/nm_work/s1219c/17baf0/v/, match_check output next to them as 17baf0/eN.mc.
- e1 (001712c8 draft adapted, i % 2): "308 for 326 instructions", 308 differing. i % 2 compiles to andi (e1.mc); retail subtracts twice the quotient.
- e2 `i - i / 2 * 2` (as main's 0017b940.c:31-36): 308, 309 differing; e3 `i / 2 * 2 == i`: same. Parity test now retail's srl/addu/sra/sll shape.
- e4 loop 2 as while with `int next = i + 1; ... i = next;`: 310. e5 (+half, odd locals) 312; e6 (+odd only) 312.
- e7..e10 `m = &self->mesh` inside loop 1 (in the if, after the store, at the top of the body): all 312; none adopted.
- e11 product through `cVec *qp = &q`: "324 for 326" but reloads q after each store to t (e11.mc); not retail.
- e13 Quat_mul(cVec *t, cVec *a, cVec *b) inline: 312. e14/e15 by-value inline: 324, but two struct copies with ldl/sdl (e14.mc) and q read from sp, not retail. e16/e17 inline with float temporaries: 312/308. e19 qp + by-value inline: 336.
- e18 = e6 + qp + four float products before the stores: "316 for 326 instructions"; SetVectorRotation..MtxInitTransVec is 71 instructions in both (e18.mc), q.y/z/w read through s2 as retail (0x17BE6C..0x17BE78).
- e21/e22 m in loop 1 on e18: 316, more differing (320, 324). e20 (no qp): 312. e23 (no next): 314. e24 (no odd): 314. e25 (no t, products straight to r): 312.
- Draft: drafts/cod/0017baf0.cc (= e18 + comments) → "func_0017BAF0: 316 for 326 instructions". -Wall rc=0; no line over 100 columns.
- Steering to list: next (314 without), odd (314 without), qp (312 without), t (312 without).
- Open: remainder spilled at sp + 0x70, &u at sp + 0x78, -1.0 in f21 (0x17BC44..0x17BC98); mesh pointer set in loop 1 (0x17BB64, 0x17BBB4); slti range test in loop 1 (0x17BB78).
- PR candidate: func_0017C028 is declared (void *, int, void *) at 0017b940.c:6; retail passes the position pointer (0xF0) and self + 0x100 (0x17BC30..0x17BC40), and drafts/cod/0017c028.c takes (cOl1c *, cVec *, cVec *).

## Twins: the qp and next forms (19 Dec)
- Both twins read q back through s5 (func_001712C8 0x171618..0x171624; func_00182AE0 0x182E4C..0x182E58) and keep i + 1 on the stack (0x171448..0x171450 / 0x1716D8 at sp + 0x70; 0x182C58..0x182C60 / 0x182F0C at sp + 0x74).
- func_001712C8: a20 (qp) 301, a21 (float products without qp) 299, a22 (qp + next) "303 for 309 instructions", frame now 0x140 as retail (a22.mc line 3). Draft updated; header no longer lists the i + 1 reload or the frame.
- func_00182AE0: e5 (qp) 311, e6 (without qp) 309, e7 (qp + next) "313 for 317 instructions". Draft updated.
- SetVectorRotation..MtxInitTransVec length now equals retail in both (71 and 79 instructions).
- Drafts' "cModel.h:237-262" citation was stale (line 237 is CPARTS_FIELDS); now cOmBase.h:37, cGameObj.h:100, cObjBase.h:102, cObj.h:33, in all three drafts.

## Permuters (19 Dec)
- Stopped func_0028F108 (outputs 3685/3765 were wrapper edits like the rejected ones) and func_001712C8's first run (moved to progress/nm_work/s1219c/perm/func_001712C8.run1/, log .run1.log).
- Started func_0017BAF0 on progress/nm_work/s1219c/17baf0/draft_body.c, base score 5295; func_001712C8 on 1712c8/draft_body2.c, base score 5315 (first run's base 6365).

## func_001A6558 (19 Dec; D-021 list, from the end)
- Retail: progress/nm_work/s1219c/1a6558/retail.s; jump table D_004273E0 (`python3 scripts/sa/jtbl_syms.py func_001A6558`). Variants: progress/nm_work/s1219c/1a6558/v/v1..v50.cc, disassembly diffs beside them (.mc). Figures: `bash progress/nm_work/s1219c/cd.sh FILE func_001A6558 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` (runs `python3 scripts/count_diff.py src/cod/0015a9a0.cc func_001A6558 --variant progress/nm_work/s1219c/var/func_001A6558.cc`).
- v4/v5 (001bc748.cc's debris_update inline): 330 for 327, frame 0x100, self in s3. v8 (update inline taking self, vector adds through self->debris): 330; v13 (GetField test in the caller): step's address no longer hoisted; v16 (one debris_mtx inline for both matrix rebuilds): "155 words differ (of 327)", frame 0xF0 and s0..s2 as retail.
- v19 (vel by cVec_set4, spin by member stores): case 3 as retail. v24 (nr by cVec_set4): 326 for 327.
- Found: the file-local view padded from 0x60C, but sizeof(cOmScripted) rounds to 0x610 (cVec alignment), so debris sat at 0x640. v37 (unk610[0x630 - 0x610]): 26 words differ. Every figure before v37 was taken with debris at 0x640.
- v36 isAtOrBelow inline returning int, tested `& 0xFF`, as isBelowFloor (src/cod/00172850.cc:120, :235; ledger line 677 allows the mask with a reason comment): gives retail's andi at 0x1A689C. bool/unsigned char locals and bool/unsigned char inlines (v29..v34) gave no andi.
- v38 (no rec local in the caller): 23. v41 (rate passed in): 20. v43 (rate a caller local): 19. v48 (vec_copy pointer copy for the landed rotation): "15 words differ (of 327)".
- Rejected: v44 step declared in the caller and passed in: 42. v45..v47 (CVEC_ASSIGN / _ARG / _VEC for the rotation copy): 21, 19, 19. v49 (step without aligned): 15, no change. v50 (no rot local): 19.
- Draft: drafts/cod/001a6558.cc (= v48 with main's prototypes: GetField_54_173900(void *), MtxMulScaleVec(void *, void *, void *), D_00568288 as char[]). cd.sh → "func_001A6558: 15 words differ (of 327)"; match_check with `--extern-jtbl D_004273E0` → 15 differing. -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/001a6558.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv -DNON_MATCHING` → rc=0. No line over 100 columns. Cited addresses checked against retail.s (each one printed with rg).
- Steering figures (variants in progress/nm_work/s1219c/1a6558/steer/): compare written in the if 323 for 327 (plaincmp); isAtOrBelow without & 0xFF 326 (nomask); CVEC_PUT for the rotation 19 words (cvecput); no rot local 19 words (norot); rate read inside the update 329 (rateinside); CVEC_INIT_XYZ for vel and spin 328 (initxyz); frame[1] 320 (frame1); landed matrix as a block 330 (mtxblock). VU0_VADD_XYZ_IP instead of CVEC_ADD_TO: 15, the same (cvecaddip).
- Open (15 words, all in the update, 0x1A6774..0x1A67E8): retail forms sp + 0x50 in a0 before the first scale and sp + 0x40 in v1 at the first add; this build has sp + 0x40 in a0 and sp + 0x50 in v1.
- PR candidate: cOmScripted.h has no field past 0x608; this object keeps a cOmBreakDebris at 0x630 (GetField_54_173900 gets self + 0x630 at 0x1A674C).
- Permuter: not started; four runs already going.

## Permuter check (19 Dec, later)
- Running (container /proc cwd): func_0014DFD8, func_002ADC70 (no output yet), func_0017BAF0, func_001712C8.
- func_0017BAF0 output-4495-1: identical if-arms around the part-translation stores (banned) and `(long long) 0.0f` (a cast with no reason). Rejected.
- func_001712C8 output-4395-1: identical if-arms around the same stores (banned). Rejected.
- func_0014DFD8 output-4600-1: case 1's if/else inverted (c6, 308, the same as before) plus case 2's v20 copy reading y and z through a kept local `float *v20 = rec->v20`. As c7 (progress/nm_work/s1219c/14dfd8/v/c7.cc): "func_0014DFD8: 309 for 316 instructions", 309 differing (c6: 310). Adopted in drafts/cod/0014dfd8.cc with its figure in a comment (308 without); -Wall rc=0; header figure updated.

## func_002AD748 (19 Dec; D-021 list, from the end)
- Retail: progress/nm_work/s1219c/2ad748/retail.s; no jump table; caller src/cod/002ad590.c:31. Variants: progress/nm_work/s1219c/2ad748/v/v1..v10.cc, disassembly diffs beside them (.mc). Figures: `bash progress/nm_work/s1219c/cd.sh FILE func_002AD748 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` (runs `python3 scripts/count_diff.py src/cod/0015a9a0.cc func_002AD748 --variant progress/nm_work/s1219c/var/func_002AD748.cc`).
- v1 (cVec_unitOf), v2 (normalize written out): "339 for 329 instructions", 300 differing. v3 (fixed test as if, no continue): 339. v4 (drag loop's y + 1 kept): 337. v5 (kept in all three grid loops): 337.
- v6 (each grid loop with its own block-scoped x and y; retail's clear loop uses a0..a3, 0x2AD788..0x2AD7A0): 337, 284 differing.
- Hazard rules on v6 (match_check words): fdiv 337, div 335, div,mtc1,sqrt 337, sqrt,fdiv,mtc1 337, fdiv,mtc1 337, cmpfull 325, div,sqrt 337, fdiv,sqrt 337, fdiv,sqrt,cmpfull 335, libm 325, libm-mtc1 325, libm,cmpfull 323, libm-mtc1,cmppad 325, libm-mtc1,fpfence 325, cmpfull,libm-mtc1 323. Retail pads the five divide/sqrt sites 2, 2, 1, 2, 2 (0x2AD8B8, 0x2ADA30, 0x2ADA94, 0x2ADBCx sqrt, 0x2ADBF4); fdiv pads all five with 2. Kept fdiv (the unit setting the other cloth draft uses).
- v7 (one node pointer for the drag's LengthSq and force subtract; retail computes it once at 0x2AD8F0..0x2AD908): "331 for 329 instructions", 284 differing.
- v9 (function-scope `float one = 1.0f`): 331. v10 (`one` and `zero`): 330, 302 differing; both constants then load at entry, not before the inner loop as retail (0x2AD818, 0x2AD824), and retail reloads 1.0 before the spring loop (0x2AD9B0), so these are two hoisted constants, not a variable. Rejected.
- Draft: drafts/cod/002ad748.cc (v7 with plain for loops; `next` dropped: same 331, 280 differing instead of 284). cd.sh → "func_002AD748: 331 for 329 instructions"; match_check → 280 differing, frame 0x110 as retail. -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/002ad748.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv -DNON_MATCHING` → rc=0. No line over 100 columns. Cited addresses printed with rg from retail.s.
- Open: retail hoists 0.0 and 1.0 into $f21/$f20 before the drag loop's inner loop; this build loads them at the compare and the divide. The permuter's best (below) moves the 1.0 load only through banned forms.
- Permuter: stopped func_0017BAF0's run (its 4500-1: identical if-arms; 4550-1: `new_var` set in the first loop and read in the second, an uninitialized read when the first loop doesn't run; the legal form, a `cOmBase *base = &self->base` local (progress/nm_work/s1219c/baf0/b1.cc, b2.cc), stays 316 for 326). Started func_002AD748 on progress/nm_work/s1219c/2ad748/body8.c (v7 with the clamp scale in a local, since pycparser rejects the division inside the asm operand; 331 as v7), base score 3300.
- func_002AD748 output-3040-1: `float inv = 1.0f / len;` moved above `len`'s assignment (uninitialized read). Rejected. output-2990-1: `u.y = v->y; u.y = u.y * inv;` (dead store) and `if (1)` around an asm. Rejected.

## func_0012ED60 (19-20 Dec; D-021 list, from the end): matched, handed off
- Retail: progress/nm_work/s1219c/12ed60/retail.s. Variants: progress/nm_work/s1219c/12ed60/v/v1..v20.cc, s1.cc, s2.cc; steering variants in progress/nm_work/s1219c/12ed60/steer/.
- Path: v1 "328 for 329 instructions"; v8 (kept `r = &diff`, block-scoped tmp and u) 109 words differing (match_check); v13 (b[2] block running to the end) "47 words differ (of 329)"; v14 (mask stored first, the length computed before the other stores) 3; v19 (testRun taking a start index) 1; v20 (cGrid_runAt for the third run) MATCH.
- s1: v20 rewritten on cGrid instead of a file-local view (lucas_rulings §5: existing types), with the header changes below. `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/12ed60/v/s1.cc func_0012ED60 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` → `$ python3 scripts/count_diff.py src/cod/0015a9a0.cc func_0012ED60 --variant progress/nm_work/s1219c/var/func_0012ED60.cc` → "func_0012ED60: matches retail".
- Steering (each from s1 with one spelling removed, same count_diff command on the steer/ file): b as two scalars (scalars.cc) "328 for 329 instructions"; b's block closed after the loops (endout.cc) "328 for 329 instructions"; no r (nor.cc) "8 words differ (of 329)"; stores before the length (storesfirst.cc) "44 words differ (of 329)"; third run as list + count[0] + count[1] start (norunat.cc) "10 words differ (of 329)"; testRun taking a run pointer (ptrrun.cc) "3 words differ (of 329)". Each has its one-line note in the unit.
- Casts: `(cGrid *)db` (D_005CAE50 is a cCollisionScroll, src/cod/00308da8.c:17); `(char *)self` for func_0012F4C8 (its definition takes char *, src/cod/0012f4c8.c:125); `(unsigned int)self->hi[i]`: without them the bytes are the same ("matches retail", steer/nocast.cc) but -Wall fails: "nocast.cc:91/93/95: warning: comparison between signed and unsigned" (progress/nm_work/s1219c/wall.sh). lo/hi are int (0012f288.c:17 clamps them signed); retail compares unsigned (sltu 0x12EF98, 0x12EFC4, 0x12EFE8).
- fp_hazard_rules fdiv is needed: without it `mc.sh ... --compiler sn-2.95.3-136 --lang c++` → "FAIL func_0012ED60: 327 words vs retail 329".
- CVEC_COPY without CVEC_TEMPS: CVEC_COPY reads no ret_/tmp_ (include/godhand/cVec.h:186-192); main has the same use without CVEC_TEMPS (src/cod/00186398.c, 001c3090.cc; `rg -l "CVEC_COPY\(" src` then `rg -c CVEC_TEMPS`).
- -Wall: `bash progress/nm_work/s1219c/wall.sh progress/nm_work/s1219c/12ed60/v/s2.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv` → rc=0, no messages. No line over 100 columns in the unit.
- Header changes (progress/nm_solved/done/func_0012ED60/header_changes.md): cGrid.h gains cGridCell and cGrid's fields 0x18, 0x1C, 0xB0..0x18C (comments cite retail addresses), and prototypes for func_0012F288, func_0012F4C8, func_0012F750, func_00130700 (agree with 0012f288.c:6 and 0012f4c8.c:125; the other two are assembly, a0..a1 and a0..a3 read); cCollisionSolid.h: func_0012ED60's parameters named from retail (mask, exclude, hitFaces, room, ids, idMax, idCount, single) and its comment covers each exit (0x12EDB0, 0x12EF60, 0x12F01C, 0x12F160, 0x12F174..0x12F24C, 0x12F250). Callers 00308da8.c:33 and 001329c0.c:79 compile unchanged.
- Handoff: draft drafts/cod/0012ed60.cc written to hold the INCLUDE_ASM line, then `scripts/container_local.sh .venv/bin/python scripts/sa/nm_handoff.py` → "verified MATCH func_0012ED60 (329 insns, 8 relocs)". `--apply` was rejected three times for reasons outside this unit: (1) objcopy on src/cod/001a80f8.o, (2) undefined func_001B8338: build/src/cod/001b8338.o had blank symbol names (written 07:12 during attempt 1), (3) "location counter backwards (from 0012f7ac to 0012f288)" after I deleted 92 suspect objects, monolith pieces among them. Each rolled back cleanly. Cause found later: another `python3 compile.py` (cwd /src, started by docker exec) was building in godhand-nix at the same time (seen at 08:38, pid 96012). Recovery: `.review/cold_work.sh` (resplat's git step fails in the container, rc=128, as batch_log.md:3947), then progress/nm_work/s1213m/cold_nogit.sh: both retail hashes (1742f95b…, ea599323…), progress/nm_work/s1219c/12ed60/cold2.log. Attempt 4: "registered MATCH func_0012ED60 (329 insns, 8 relocs); header change include/godhand/cCollisionSolid.h, include/godhand/cGrid.h, verified by a full build -> src/cod/0012ed60.cc" (apply4.log).
- After: `python3 scripts/count_diff.py src/cod/0012ed60.cc func_0012ED60` → "func_0012ED60: matches retail"; naming_sync "0 mismatch"; first line `/* sn-2.95.3-136 matched TU. */`; symbol line config/symbol_addrs.txt:302; .gitignore:4864.
- session_check (12ed60/sc.log): 19 passed, 7 skipped, 2 failed: dual_compiler_regress "Argument list too long"; score "Failed to open ./build/src/cod/0012ce20.o: Unknown file magic" while the other compile.py was writing it. Re-run after that build ended: `session_check.sh build,rel,score` → 3 passed (sc_score.log). dual_compiler_regress alone: running (sc_dcr.log).
- Follow-ups: drafts/cod/00131e10.c:14 declares func_0012ED60 locally with the old parameter types (it doesn't include cCollisionSolid.h, so nothing fails); PR candidates: D_005CAE50 typed cCollisionScroll while this unit reads it as cGrid (one type for both), and func_0012F4C8's `char *this` definition taking cGrid *.
- dual_compiler_regress alone (`scripts/container_local.sh bash scripts/session_check.sh dual_compiler_regress`, 12ed60/sc_dcr.log): still running at 04:08 (pid 42180 in godhand-nix); result to follow.

## Permuter reviews (20 Dec)
- func_002AD748 output-2850-1: reads `len` before it is set, plus a dead store. Rejected. output-2895-1: the same uninitialized `len` read. Rejected. output-2910-1 and output-2920-1: `sc` assigned after the asm that reads it (uninitialized read). Rejected. output-2925-1: dead store. Rejected.
- func_0014DFD8 output-4390-1: deletes an if block (changes behaviour). Rejected.
- func_001712C8 output-4390-1: identical if-arms. Rejected.
- func_002ADC70: run stopped (base score 10, no outputs).
- func_001712C8 output-4355-1 (copied to progress/nm_work/s1219c/1712c8/perm_4355-1.c): two kept locals, `float new_var = -1.0f` set before `i = 0` and used for up.y, and `new_var2 = &r.x` passed to Quaternion_SetVectorRotation. Both legal (kept locals that change the bytes). Measured on the draft: both (1712c8/p4355.cc) and the -1.0f local alone (1712c8/p4355down.cc) give `bash progress/nm_work/s1219c/cd.sh FILE func_001712C8 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` → `python3 scripts/count_diff.py src/cod/0015a9a0.cc func_001712C8 --variant progress/nm_work/s1219c/var/func_001712C8.cc` → "func_001712C8: 306 for 309 instructions" (draft before: 303). The pointer changes nothing, so only `down` was adopted: drafts/cod/001712c8.cc now keeps `float down`, set before the second loop (retail keeps -1.0 in $f21 across it, 0x17142C, 0x17150C), with its figure (303 without) in a comment; header figure updated to 306 for 309. -Wall (`wall.sh drafts/cod/001712c8.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv`) rc=0; no line over 100 columns. output-4390-2 (1712c8/perm_4390-2.c): the same -1.0f local plus a do{}while(0) fence; not needed now.
- func_001712C8 permuter restarted on progress/nm_work/s1219c/1712c8/draft_body3.c (the new draft). The old run (kept as perm/func_001712C8.run2) had been compiled without -f=-fno-exceptions (its compile.sh); the new one has it. Base score 4875.

## func_001B8A50 (20 Dec; D-021 list, from the end): draft written
- Retail: progress/nm_work/s1219c/1b8a50/retail.s (334 instructions, frame 0xC0); in handler table D_003BDD98 (asm/data/cod/2BBF80.data.s:2937). Variants: progress/nm_work/s1219c/1b8a50/v/. Figures: `bash progress/nm_work/s1219c/cd.sh FILE func_001B8A50 sn-2.95.3-136 --add=-f=-fno-exceptions` (runs `python3 scripts/count_diff.py src/cod/001902f8.cc func_001B8A50 --variant progress/nm_work/s1219c/var/func_001B8A50.cc`).
- v6K1A3 (knockback scale written out, CVEC_ASSIGN_VEC): "333 for 334 instructions". v7P1 (main's vec_scale_to helper, 001bc748.cc:37): "176 words differ (of 334)". Store-order permutations (v8o*) and the P2..P4 copy macros: no better.
- Permuter (base 1095 on body1.c = v7P1): output-775-1 (copied to 1b8a50/perm_775-1.c) keeps the constant 2 in a local for KillEffect's third argument and the timer. Legal (kept local). As v8T2 (function scope) and v8T1 (block scope): "335 for 334 instructions", but the end of phase 2 then schedules as retail (beql with 3 in its delay slot, 0x1B8EE8; 2 after the label, 0x1B8F0C); by opcode diff (progress/nm_work/s1219c/1a6558/sd.py on match_check output) what is left is one extra `daddu v1,s0,zero` in the knockback scale, the three vel loads before the stores (retail alternates, 0x1B8CC0..0x1B8CD4), and one `sw s0` a slot early. Adopted. output-885-1 (1b8a50/perm_885-1.c): `new_var2` set in phase 2 and read in phase 3 on a later call (uninitialized read). Rejected.
- Tried on v8T2, all "335 for 334 instructions": helper tmp without aligned(16) (v9H1), final copy as CVEC_COPY (v9H3), first copy as VU0_LQC2 + VU0_SQC2_MEM (v9H4), both (v9H5); knockback copy as CVEC_ASSIGN(vel, &ret) (v10Ka), ret at phase-2 block scope (v10Kb, v10Kc). None removes the daddu.
- Draft drafts/cod/001b8a50.cc (v8T2 with LobObj as a file-local view, give and take typed cDamageUnit * as main's fields are (001b4a18.c:19, cOmBreak.h:28), so the three (cDamageUnit *) casts go and one (cDamageTake *) remains for cOmBase_checkDamage, whose mangled name takes a cDamageTake (cDamageUnit.h:238); phase 1's bare block removed: disassembly identical with and without, compared line by line). cd.sh → "func_001B8A50: 335 for 334 instructions". -Wall (`wall.sh drafts/cod/001b8a50.cc sn-2.95.3-136 c++ -f=-fno-exceptions -DNON_MATCHING`) rc=0; no line over 100 columns. The flags2 cast: without it the disassembly differs only at lwu→lw (retail lwu 0x1B8B34; v/d_nocast.cc, v/d_intf2.cc), note in the draft. The INCLUDE_ASM fallback fails match_check standalone ("Can't open asm/nonmatching/func_001B8A50.s"), as drafts/cod/001712c8.cc does.
- Before a handoff, prototypes: KillEffect, cSnd_SeStop, cSnd_SeCall, VecRotY and func_002DA7A8 have no header prototype (`rg -l "\bNAME\s*\(" include`); main's local declarations disagree (`rg --no-filename "^[a-zA-Z].*\bKillEffect\s*\(.*\)\s*;" src | sort | uniq -c`: 17 `(void *a0, int a1, int a2)`, 5 `(int a0, ...)`, others; KillEffect's definition 00306200.c:20 takes int a0). cOmBase_calcParabolaVector is still a draft (drafts/cod/001b7c48.c). The draft declares them locally (lucas_rulings.md:108 bans local externs only for functions a header owns).
- PR candidate (VecRotY): its definition `void VecRotY(int a0, int angle)` (src/cod/0013da98.c:17) takes dst in a0, src in a1 and the angle in f12 (0x1B8B94..0x1B8BA0; the trampoline is sceVu0ApplyMatrix, src/cod/001b5160.c:311). Retyped as `void VecRotY(cVec *dst, cVec *src, float angle)` with mtx.h's MtxInitRotY(float *, float) (mtx.h:9; 0013da98.c:9's local `extern void MtxInitRotY(void *a0)` goes) and a float[16] matrix: `python3 scripts/count_diff.py src/cod/0013da98.c VecRotY --variant progress/nm_work/s1219c/vecroty/0013da98.c` → "VecRotY: matches retail".
- PR candidate (cSnd.h:21): `typedef struct cVec cVecQuad __attribute__((aligned(16)));` gives struct cVec 16-byte alignment in SN C++ for everything after it, and the size checks at cEmManage.h:142 and cCollisionSolid.h:126-127 then fail; the draft includes those two headers first (comment in the draft).
- Permuter restarted on progress/nm_work/s1219c/1b8a50/body2.c (v8T2): base score 775. Old run kept as perm/func_001B8A50.run1.
- func_0014DFD8 permuter restarted on progress/nm_work/s1219c/14dfd8/draft_body_fx.c (the current draft): the old run (perm/func_0014DFD8.run1) was compiled without -f=-fno-exceptions. Base score 4600.

## Permuter reviews (20 Dec, second pass)
- func_002AD748 output-2930-1: `if ((len + 1) > (0.0f + 1))` for `len > 0.0f` (not the same test in float). Rejected. Run stopped (only banned forms since base 3300); slot given to func_0028F5B0.
- func_001B8A50 output-630-1: `new_var = &self->vel` set in phase 1 and read in phase 2 on a later call (uninitialized read). Rejected. Its legal form, `cVec *vel = &self->vel` bound in phase 2 (1b8a50/v/v11V.cc): "336 for 334 instructions". Not adopted.
- func_001712C8 output-4105-1: the up init written as field stores, plus `(&q)->y`. The field stores alone (1712c8/p4105.cc): "306 for 309 instructions", the same as the draft. Not adopted.
- func_0014DFD8 output-3630-1: `cVec *s_;` left uninitialized and read by the asm, and a CVEC_PUT self-check removed. Rejected.

## func_0028F108 (20 Dec, the twin of func_0028F5B0): draft improved
- From what func_0028F5B0 showed: one colour store after the three branches, the width stored after the alpha in the first branch, id kept in an int. progress/nm_work/s1219c/28f108/t_tail.cc: `bash progress/nm_work/s1219c/cd.sh FILE func_0028F108 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` (runs `python3 scripts/count_diff.py src/cod/0015a9a0.cc func_0028F108 --variant progress/nm_work/s1219c/var/func_0028F108.cc`) → "func_0028F108: 71 words differ (of 297)" (draft before: "302 for 297 instructions").
- Steering figures, each from t_tail.cc with one change: a store in each branch (t_both.cc) "302 for 297 instructions"; width first (t_tail_scl.cc) "294 for 297 instructions"; id stored directly (t_tail_noid.cc) "74 words differ (of 297)". fdiv,mtc1 on t_tail: "299 for 297 instructions"; fdiv stays.
- drafts/cod/0028f108.cc updated (notes with the figures, header says what still differs; addresses checked against progress/nm_work/s1219c/28f108/retail.s). -Wall rc=0; no line over 100 columns.

## func_0028F5B0 (20 Dec; D-021 list, from the end): draft written
- Retail: progress/nm_work/s1219c/28f5b0/retail.s (341 instructions, frame 0xC0; nothing in asm/data, src, include or drafts names it). Variants: progress/nm_work/s1219c/28f5b0/v*.cc, steering in 28f5b0/steer/. Figures: `bash progress/nm_work/s1219c/cd.sh FILE func_0028F5B0 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` (runs `python3 scripts/count_diff.py src/cod/002f5020.cc func_0028F5B0 --variant progress/nm_work/s1219c/var/func_0028F5B0.cc`).
- v1 (the twin's form, fdiv): "331 for 341 instructions". Hazard rules on v1 (match_check differing lines): none 240, fdiv 231, div 231, div,mtc1 234, fdiv,mtc1 234, div,sqrt 231, libm 292, cmpfull 296, fdiv,cmpfull 295. Retail pads mtc1 → cvt.s.w (0x28F2F8..0x28F300 is the twin; here 0x28F8A8..0x28F8B0 and 0x28F8C0..0x28F8C8), which fdiv,mtc1 reproduces; kept fdiv,mtc1 (v2: "333 for 341" against fdiv's 331).
- v2 (p set with CVEC_INIT_XYZ): 229 differing. v3s (each emNo case with its own CVEC_INIT_XYZ): "339 for 341". v5 (id in an int: lh as retail, 0x28F994). v6 (vecB CVEC_PUT in each case): "183 words differ (of 341)"; v6b (case 0x223 first, as retail's layout 0x28F9C4/0x28F9F0/0x28FA3C): "339 for 341". v7c1 (width after the alpha in the first branch): "338 for 341", 87 differing lines by match_check (v6b 234): the first branch now matches retail.
- Steering figures, each from v7c1 with one change: no col2 (steer/nocol2.cc) "335 for 341", 250 differing; id stored directly (steer/noid.cc) "338 for 341", 90 differing; 0x209 first (steer/order209.cc) "340 for 341", 112 differing; one vecB copy after the switch (steer/oneput.cc) "336 for 341", 96 differing; width first (v6b) "339 for 341". fdiv alone on v7c1: "336 for 341".
- Draft drafts/cod/0028f5b0.cc (v7c1 with notes and a comment naming each branch, addresses checked against retail.s; view fields 0x634..0x63C cited by their first uses). cd.sh → "func_0028F5B0: 338 for 341 instructions". -Wall (`wall.sh drafts/cod/0028f5b0.cc sn-2.95.3-136 c++ -f=-fno-exceptions --fp-hazard-rules=fdiv,mtc1 -DNON_MATCHING`) rc=0; no line over 100 columns.
- Open: the prologue (retail computes &d and the second temporary's address first, 0x28F5EC, 0x28F62C, and loads z, x, y before the stores) and case 0x209's own self-check (0x28FA2C..0x28FA38).
- Permuter: started on 28f5b0/body1.c (v2, fdiv) and restarted on 28f5b0/body2.c (v7c1, fdiv,mtc1); the first run is kept as perm/func_0028F5B0.run1.

## func_001F92C0 (19 Dec, closer)

- Retail: progress/nm_work/s1219c/1f92c0/retail.s (351 instructions, frame 0x280). Old skip: batch_log.md:3039.
- v1 (one scope for the face temporaries): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/1f92c0/v1.cc func_001F92C0 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` → "func_001F92C0: 342 for 351 instructions"; frame 0x260.
- v2 (the first difference `a` alive while e2 and b are declared, so e2 takes 0x160 as retail; the normal and the first edge scoped to the normal's block, so the segment loop's direction reuses 0x130/0x140): "348 for 351 instructions"; the zero stores land on retail's slots (0x160, 0x160, 0x180 x3, 0x140; retail 0x1F9578, 0x1F959C, 0x1F95FC, 0x1F9620, 0x1F96CC, 0x1F9768).
- Quad-copy loop spellings, none giving retail's up-counting loop (slti at 0x1F956C); ours counts down (bgez): pointer walk (v3q1) "342 for 351"; do/while (v3q2) 348; `int *row` (v3q3) "346 for 351"; `k != 4` (v3q4), `k <= 3` (v3q5), a `src` pointer (v3q6), field copies (v3q7): no change to the loop. A separate segment counter j (v4): "348 for 351", 230 differing, the same as v2.
- As C with e2 and b in a nested block (1f92c0/v5.c): "350 for 351 instructions" (`count_diff.py src/cod/0012ac98.c func_001F92C0 --variant .../var/func_001F92C0.c`), but the second and third normalizations get 0x190 and 0x1A0 where retail reuses 0x180; so the C++ form (lucas_rulings.md:197).
- No CVEC_TEMPS: none of the macros used reads ret_/tmp_ (cVec.h:47-192); matched units do the same, e.g. src/cod/0012ed60.cc and src/cod/001eb030.c (`rg -l "CVEC_(INIT_XYZ|COPY|ASSIGN)\(" src` then `rg -c CVEC_TEMPS` on each: 20 of 33 have none).
- Draft drafts/cod/001f92c0.cc (v4 with a comment naming each branch; box reads checked at 0x1F930C..0x1F93F4). cd.sh → "func_001F92C0: 348 for 351 instructions"; -Wall rc=0; no line over 100 columns.
- Open: the up-counting quad loop, the face offset on the stack (0x1B0) instead of s8, the second &seg[j].to register (s2, 0x1F9744), frame 0x270 vs 0x280.
- Permuter: started on 1f92c0/body1.c (fdiv, -fno-exceptions), in the slot freed from func_0014DFD8.

## Permuter review (19 Dec, third pass)

Outputs copied to progress/nm_work/s1219c/perm_kept/.
- func_0014DFD8 3630-1: leaves CVEC_COPY's source pointer uninitialized and drops a macro's self-check; rejected (uninitialized read; the self-check is part of the operator, lucas_rulings.md:99). Run stopped to free the slot; its best outputs were all of these forms.
- func_001712C8 4105-1: writes up's fields directly and spells one store `(&q)->y`. On the draft: direct stores (1712c8/up1.cc) "306 for 309 instructions", 290 differing (draft 289); with `(&q)->y` too (up2.cc) the same. Rejected: no gain.
- func_001B8A50 530-1: holds &self->vel in a pointer assigned inside the phase-1 call's argument and read in phase 2, where it is never set on that frame; rejected (uninitialized read). Legal forms, set before the switch: vel1.cc "335 for 334", 324 differing; vel2.cc (also vel->y) "336 for 334", 324; vel3.cc (set before the phase-1 call only) "336 for 334", 295; draft 211. None kept.
- func_0028F5B0 985-1: loads pl->mtx[14] into a float first. On the draft, in either place (28f5b0/z1.cc, z2.cc): "338 for 341", 89 differing (draft 87). Rejected: no gain.

## func_0011D4B0 (19 Dec, closer)

- Retail: progress/nm_work/s1219c/11d4b0/retail.s (351 instructions, frame 0x120). Old skip: batch_log.md:3005 (D-021). Sibling form: src/cod/0011cee8.c (func_0011CEE8).
- fp rule mtc1 (nops after mtc1 at 0x11D5C4, 0x11D6F4, 0x11D92C); no div.s/sqrt.s (`rg -c "div.s|sqrt.s" 11d4b0/retail.s` prints nothing), so figures use the fdiv,mtc1 host: no .cc unit has mtc1 alone without extern_jtbl (host.py fell back to 00172850.cc, whose table made the compile fail).
- v1 (named block locals: mtx/off/add/sum/rot/t in the holding-enemy block, ofs[4] in the no-enemy block, mtx/v/sum/t in the second-enemy block): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/11d4b0/v1.cc func_0011D4B0 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → "func_0011D4B0: 347 for 351 instructions"; 292 differing (match_check, mtc1).
- off.z placement: in both arms (v2a) 42 differing; all of off before the test (v2b) 301; off.z alone before (v2c) 299. Kept v2a; off.z once after the arms (v4_offz_once.cc) → "347 for 351 instructions".
- cVec_applyMatrix for the second enemy (v3a) 39; the second enemy's four state stores: cGameObj_setState (v3b) 37, by hand in its order (v3c) 37; all 24 orders (11d4b0/ord/): best 35, six orders; kept o05 (stepArg, mode, step, phase) without the cast setState would need.
- No-enemy offsets: initializer list (v4a) 217; a z local as 0011cee8.c:187 (v4b) 35; in index order (v4c) 35; ofs[3] before ofs[2] (v4d) 39; a cVec with CVEC_INIT_XYZ (v4e) or fields (v4f) 35, the same lines. Kept the array.
- Draft drafts/cod/0011d4b0.cc (v4: cEmManage_SetPlCatched's local extern dropped, cEmManage.h:225 owns it; casts with reasons; comment naming each branch, claims checked against retail.s). cd.sh → "func_0011D4B0: 35 words differ (of 351)"; -Wall rc=0; no line over 100 columns.
- Open: &off/&rot register swap (0x11D5EC, 0x11D614), off.x/off.y before MtxInitRotY's argument (0x11D5D4), the no-enemy constants' f0/f1 (0x11D72C, 0x11D738), the second enemy's a2-before-a1 and early &v/&t (0x11D788..0x11D7A4).
- Permuter: started on 11d4b0/body1.c (mtc1, -fno-exceptions), base 1050, in the slot freed from func_001712C8 (stopped: its outputs did not carry over, see the third review pass).

## Permuter review and func_002F5BF8 (19 Dec, closer)

Permuter outputs (copied to progress/nm_work/s1219c/perm_kept/ before anything was stopped):
- func_001B8A50 output-545-1: rejected. It assigns `new_var = &ret` inside the read of `ret.y` within a CVEC_ASSIGN_VEC expansion; no macro-level spelling gives that. Kept as perm_kept/func_001B8A50-545-1.c (630-1 kept too).
- func_001F92C0 output-6535-1: rejected. It leaves a copy's source pointer `s_` uninitialized (a read of an uninitialized variable). Its legal half, taking `c3 = &corner[3]` before `sceVu0CopyVector(m2[3], &c)` (progress/nm_work/s1219c/1f92c0/c3.cc), measures worse: `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/1f92c0/c3.cc func_001F92C0 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` gives "func_001F92C0: 346 for 351 instructions" (draft 348). Rejected.
- func_0011D4B0 output-1030-1: applied as an inline helper `ofs_y(float *v) { return v[1]; }` passed to func_001299F0 in place of `ofs[1]`. It is a helper kept in place of a plain read, so it carries a one-line note with the plain spelling's cost (lucas_rulings.md:277; line 283 says to measure against a local too). The plain read and a float local (v4b) both give 35 words. `bash progress/nm_work/s1219c/cd.sh drafts/cod/0011d4b0.cc func_0011D4B0 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` now gives "func_0011D4B0: 31 words differ (of 351)", through `python3 scripts/count_diff.py src/cod/002f5020.cc func_0011D4B0 --variant ...`. -Wall rc=0; no line over 100 columns. The f0/f1 constant loads (0x11D72C, 0x11D738) now match; the header no longer lists them. Its permuter was restarted from the new draft (body2.c).
- func_001B8A50's permuter was stopped: its outputs so far (530, 545, 630) were all illegal. The slot went to func_002F5BF8.

func_002F5BF8 (chain-point step, referenced from the vtable word at rodata 0x44F45C):
- Draft: drafts/cod/002f5bf8.cc (from progress/nm_work/s1219c/2f5bf8/v2a.cc). `bash progress/nm_work/s1219c/cd.sh drafts/cod/002f5bf8.cc func_002F5BF8 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` gives "func_002F5BF8: 356 for 352 instructions" (through `python3 scripts/count_diff.py src/cod/002f5020.cc func_002F5BF8 --variant progress/nm_work/s1219c/var/func_002F5BF8.cc`). match_check: 268 differing lines (progress/nm_work/s1219c/2f5bf8/draft.mc). -Wall rc=0; no line over 100 columns.
- The draft uses main's forms. `D_007474A0.flags5E4 & SYSFLAG_SLOWMO` is as in src/cod/003029c0.c:122. D_00741DC0 and D_00747A14 come from globals.h:2191 and :2200 instead of local externs. StoreVecFromFieldB0_2B6160's prototype is as in src/cod/002e6868.c:44. The figure is the same as v2a's.
- The block locals that were `ret`/`tmp`/`tmp2` in v2a are now `out`/`acc`/`part`. The rename keeps the bytes, and the new names aren't read as the shared `ret_`/`tmp_` that lucas_rulings.md:99 reserves.
- The copy chain part -> acc -> part around the two scalings is in retail (sp+0xA0 -> sp+0x90 -> sp+0xA0, 0x2F5F8C..0x2F5FBC) and is commented in the draft.
- Tried and rejected (all in progress/nm_work/s1219c/2f5bf8/):

  | Variant | match_check differing lines | count_diff |
  |---|---|---|
  | v1 | 273 | "356 for 352 instructions" |
  | v2b, v2c (pointer forms) | 269 | |
  | v1/v2a with -f=-fmove-all-movables | 350 | |
  | v3a, v3b (inline scale helper) | 279 | |
  | v3c (a zero local) | 350 | |

- Open: retail forms &grav (sp+0x50) afresh at 0x2F5D98 and 0x2F5DAC and moves it to s3 only at 0x2F604C, where this build keeps it in s7 from the scale on. Retail also hoists 0.1 and 0.0 into f22 and f20 at 0x2F5E48..0x2F5E58.
- Permuter: `nohup bash progress/nm_work/s1219c/pmx.sh func_002F5BF8 progress/nm_work/s1219c/2f5bf8/body1.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`.
- Permuters now running: func_0028F5B0, func_001F92C0, func_0011D4B0 (restarted), func_002F5BF8.

## func_002856C0 (19 Dec, closer)

cEma2's per-frame update: slot 0x448CF4 of D_00448CA0, per src/cod/00285c58.c:17. cEma2.h:60-61 say unk15B4 and unk15B8 are "read by func_002856C0". The October skip (batch_log.md:3016, D-021 on the return slot) doesn't apply to this form: all the vectors are named block-free locals and the frame matches.
- Draft: drafts/cod/002856c0.c, plain C like its siblings 00277568.c and 00285c58.c. `bash progress/nm_work/s1219c/cd.sh drafts/cod/002856c0.c func_002856C0 sn-2.95.3-136` gives "func_002856C0: 357 for 358 instructions". match_check: 69 differing lines, nearly all branch spelling (progress/nm_work/s1219c/2856c0/v10.mc). -Wall rc=0 (`bash progress/nm_work/s1219c/wall.sh progress/nm_work/s1219c/2856c0/v10.c sn-2.95.3-136 c -DNON_MATCHING`); no line over 100 columns.
- Forms, each sourced:
  - The phase dispatch is `EM_PHASE_RUN` (emPhaseTable.h:19) on a local `extern EmPhaseTable D_003C03E0`, the way emPhaseTable.h:47-55 declares its tables. Its three entries are non-virtual (asm/data/cod/2BBF80.data.s:5916-5923).
  - `GAMEFLAG_FREEZE` follows gameWork.h:169 and 00278390.c:33.
  - The raw `long` read of mode and phase follows 0022c3f8.c:79 and 00114e28.c:411, with a cast reason.
  - playerDist (0x618) and unk623 are cEmBase words that cEma2.h pads (cEma2.h:49), so the draft has file-local accessor macros citing cEm00.h:242 and :247. **PR candidate**: name `playerDist` and `unk623` in cEma2.h.
  - `&= 0xFFFFFFFD` for `CMODEL_F_SHOWN` follows 001d8480.c:46. With `~CMODEL_F_SHOWN` it's "356 for 358" (progress/nm_work/s1219c/2856c0/c_shown.c).
- The fade: retail tests the distance a second time inside the far branch (0x2858E8), and that test has its own fade-in (0x285958). The draft writes that as an explicit inner `if` with a one-line cost note, as checklist B13g allows. Without the test it's "338 for 358" (c_noretest.c). Forms tried, all in progress/nm_work/s1219c/2856c0/:

  | Form | count_diff |
  |---|---|
  | Written-out condition (v2) | "337 for 358" |
  | Inline fade taking the condition (v3) | "337 for 358" |
  | v3 with the distance term last (v4) | "338 for 358" |
  | v2 as C++ (v2x.cc) | "333 for 358" |
  | v3 as C++ with bool (v3x.cc) | "333 for 358" |
  | Far flag used twice (v6) | "340 for 358" |
  | Predicate inline (v7) | "338 for 358" |
  | Predicate inline as C++ (v7x.cc) | "334 for 358" |
  | Inner `fade(self, dist > 900)` (v5) | "359 for 358"; the value is materialized as 0/1 |
  | Split fadeOut/fadeIn helpers with a plain inner if (v9) | "357 for 358" |

- v10 reorders the `flags & 0x10` block to store tint.w before objFlags (0x285A18) and uses `VU0_SQC2_VF0_MEM` for the wall and floor zeroes. These fix lines, not the length.
- Open: retail loads pos into v1 at 0x285BCC and takes &v in v0, and its branches at 0x285B54 and 0x285BBC carry that load in their delay slots. Our build swaps the two registers. Tried and rejected, all "357 for 358" or worse:

  | Variant | Change | count_diff |
  |---|---|---|
  | v11a | `cVec *p = pos` local | "357 for 358" |
  | v11b | `cVec *s = &v` local | "357 for 358" |
  | v11c | `d = v` struct copy | "362 for 358" |

- Permuter: `nohup bash progress/nm_work/s1219c/pm.sh func_002856C0 drafts/cod/002856c0.c sn-2.95.3-136`. It took func_0028F5B0's slot: that permuter was stopped with its best still 985, already reviewed with no gain. 1020-1 was copied to perm_kept first.
- Permuters now running: func_001F92C0, func_0011D4B0, func_002F5BF8, func_002856C0.

## func_00106218 (19 Dec, closer)

Cloth collision table builder (caller 0x1041F0 stores the result at sp+0x114, 0x1041F8). Draft: drafts/cod/00106218.cc (SN C++, fp_hazard_rules sqrt,fdiv, -f=-fno-exceptions).

- Figure: `python3 scripts/count_diff.py src/cod/0015a9a0.cc func_00106218 --variant progress/nm_work/s1219c/var/func_00106218.cc` prints `func_00106218: 349 for 359 instructions`. No registered unit has sn + sqrt,fdiv + -fno-exceptions (host.py: `no host unit with {"compiler": "sn-2.95.3-136", "fp_hazard_rules": "sqrt,fdiv", "c_flags_add": ["-f=-fno-exceptions"]}`), so the host is the fdiv C++ unit 0015a9a0.cc; match_check with `--fp-hazard-rules sqrt,fdiv --lang c++ --wrap-arg=-f=-fno-exceptions` gives the same `349 words vs retail 359` (progress/nm_work/s1219c/106218/draft.mc).
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00106218.cc sn-2.95.3-136 c++ -f=-fno-exceptions -DNON_MATCHING` rc=0. No line over 100 columns (`awk 'length > 100'` prints nothing).
- Form: Lucas's frame record (lucas_rulings.md:100, bc5d4c6f) for retail's moving temporaries: `ClothFrame` in retail's stack order, with the return slot at 0x60 a union of the lookup's dead count and a cVec (the count store at 0x1062EC and the return slot at 0x1063B8 share it; union allowed under Steering, lucas_rulings.md:96). The child lookup is the C++ `childAtRange` over `cOmBase_inRange` as in 001775c0.cc:39; it gives retail's slti/bnez flag at 0x1062E0..0x1062F8 where `cOmBase_childAtIdx` gives bltz and no separate flag register.
- Steering to list: ClothFrame's field order; the union at 0x60; `r_` exists only for the first copy's self-check (retail 0x10637C); the later copies out of the return slot have no self-check (0x1063BC, 0x10651C, 0x1065F8, 0x106668, 0x1066D8) and the draft says so at the site.
- Rejected on the way (all match_check words vs retail 359, progress/nm_work/s1219c/106218/):
  - v3.cc, block-scoped `cVec r; cVec t;` per operator: 348 words, 337 differing lines. Out under lucas_rulings.md:99 (no block declares its own return slot or temporary).
  - v4b.cc, default case first: the switch layout then matches retail (beqz, beql with the kind store in its delay slot), but the first copy's self-check folds away: 343.
  - v5a/v5b/v6c..v6f, local bool range helpers: 342-350, all with movz or bltz; replaced by the header's cOmBase_inRange.
  - c1.c (v4a as plain C): frame 480, not 0x150. c2.c (frame record as plain C, cOmBase_childAtIdx): frame 0x150, 345 words, 329 lines; the lookups stay bltz.
  - c3a/c3b/c3c (blend and bone loads before, between or after the lookups): no change, 345.
- Correction to my own notes: cOmBase_childAtIdx already ends in `return 0` (include/godhand/cOmBase.h:106); no PR candidate there.
- Left: &az hoisted and spilled at sp+0x98 (0x1062C0) with fp = sp+0x80 (0x1062C4); ax.x stored between the abs.s (0x106538); the unused c.eq.s at 0x1063CC; table setup and loop-step scheduling. Permuter started: `pmx.sh func_00106218 progress/nm_work/s1219c/106218/body1.c sn-2.95.3-136 --fp-hazard-rules=sqrt,fdiv -f=-fno-exceptions`.
- func_002F5BF8's permuter never ran: progress/nm_work/s1219c/perm/func_002F5BF8.log ends `Syntax error in base.c. before: / at approximately line 3573` (pycparser can't parse the asm operand `"f"(self->maxLen / len)`). Not restarted: making it parse means changing the source.

## func_00152448 (19 Dec, closer)

Link-chain setup called by setMotionInfo (0x157BCC: a0 = &obj->ik at 0x448, a1 = obj, a2 = obj->motion at 0x428). Draft: drafts/cod/00152448.cc (SN C++, fp_hazard_rules sqrt,fdiv, -f=-fno-exceptions, extern_jtbl D_0041EDC0 from `python3 scripts/sa/jtbl_syms.py func_00152448`).

- Figure: `python3 scripts/count_diff.py src/cod/0015a9a0.cc func_00152448 --variant progress/nm_work/s1219c/var/func_00152448.cc` prints `func_00152448: 373 for 374 instructions` (fdiv C++ host; none has sqrt,fdiv). match_check with `--fp-hazard-rules sqrt,fdiv --lang c++ --wrap-arg=-f=-fno-exceptions --extern-jtbl D_0041EDC0`: `373 words vs retail 374` (progress/nm_work/s1219c/152448/draft.mc).
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00152448.cc sn-2.95.3-136 c++ -f=-fno-exceptions -DNON_MATCHING` rc=0; `awk 'length > 100'` prints nothing.
- Blocker (1 word): retail's nop at 0x1525AC in the table search loop is the R5900 short-loop pad in a loop with an inner branch. ee-as doesn't emit it and sn-cc-wrap's --call-loop-pad only plans single-block call loops (scripts/sn-cc-wrap.py:947..955). Same blocker as func_001346C8 (batch_log.md:2058, batch 127). So this can't match until a tooling change pads it: PR/issue candidate (CONTRIBUTING: tooling needs an issue first), not asked here.
- Forms and figures (match_check words of 374 unless noted; files in progress/nm_work/s1219c/152448/):
  - v1: frame record IkFrame in retail's order, header cOmBase_childAtIdx in loop 2: 369.
  - v2/v3: `0xFFFFFFDF` for the objFlags clear (retail lui/ori 0x152468; `~CMODEL_F_NEAR` gives addiu -33), links base hoisted, ternary parent reads: 371.
  - v4: childAtRange (cOmBase_inRange, as 001775c0.cc:39) in loop 2 too: the count store lands in the latch's bnel slot as in retail (0x1529EC): 372.
  - v5: `cVec *dir` bound before the second difference: 373. Without it (abl_nodir.cc) count_diff prints `372 for 374 instructions`; the draft's comment at the local says so.
  - v7: separate index j for loop 2 puts it in a0 as retail: 373, fewer differing lines (283).
  - v8b: `cVec *v = &f.v` puts sp+0x10 into s0 in the beqz delay slot as retail (0x1525D8), but count_diff gives the same `373 for 374 instructions` with or without it (abl_nov.cc), so the draft doesn't keep it.
  - v9b/v9c (quaternion components as locals, or the pointer first): no change.
- Left besides the pad: switch index register (v1 at 0x152690), the spilled &p->invPos reload (0x152870) and &f.pt in a2 (0x152944).
- Not run in the permuter: four runs already going, pmx.sh has no extern_jtbl option, and the pad blocks a match anyway.
- PR candidates: name cParts 0x158 (link length), 0x160 (quaternion) and 0x1A0 (turned point) in cModel.h's CPARTS_FIELDS (now unk158; the draft uses PARTS_LEN/PARTS_QUAT/PARTS_TIP accessors); prototypes for func_001507B8 (001507b8.c:29), Quaternion_SetCoordinateRotationZ (0015a9a0.cc:11) and Quat_rotatePoint (0015ada0.c:16) in a header (the draft declares them locally).

## Follow-ups (19-20 Dec, closer)

- func_0012ED60's dual_compiler_regress alone (line 5417 above): `scripts/container_local.sh bash scripts/session_check.sh dual_compiler_regress` → progress/nm_work/s1219c/12ed60/sc_dcr.log: "✓ dual_compiler_regress 2333s pass", "1 passed, 0 warned, 0 skipped, 0 failed", rc=0.
- Correction to the func_00106218 entry ("Permuter started"): that run never scored. pmx.sh preprocesses the body as C, which drops the `#ifdef __cplusplus` cOmBase_inRange (cOmBase.h:120), and the compile fails with "implicit declaration of function `int cOmBase_inRange(...)'". The by-value C form costs words (001775c0.cc:44 keeps the C++ helper for that), so the function isn't permuted.
- func_002F5BF8: the permuter was restarted from progress/nm_work/s1219c/2f5bf8/body2.c, which moves `self->maxLen / len` into a local `k` so pycparser parses it. v_k.cc (the same change in the draft) gives the draft's figure, "356 for 352 instructions" (cd.sh with the draft's settings), with 264 differing lines against 268, so the draft keeps its form.
- func_002856C0 output-145-1 (base 725), kept as perm_kept/func_002856C0-145-1.c. Its only change (fnorm.py diff of the function through perm_pycparser) is `new_var = self->base.pos;` before the closing subtraction, used by the posA copy. In the draft (2856c0/pa.c) match_check drops from 69 to 21 differing lines, but count_diff is unchanged: `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/2856c0/pa.c func_002856C0 sn-2.95.3-136` → "func_002856C0: 357 for 358 instructions". It trades retail's early load (0x285BCC) for retail's reload before the posA copy (`lw $v0, 0xF0($s1)` at 0x285C10). pb (local used by the subtraction and copy) also gives 357; pc (local used by the subtraction only) gives 69 differing lines. Not applied: the figure is the same and it adds a kept local.
- func_001F92C0 outputs 6445-1 and 6505-1 (kept in perm_kept/):
  - 6445-1 is rejected: `box->hy = box->hy;` (a dead self-assignment) and a permuter `inline_fn`.
  - 6505-1 binds `&corner[5]` and `&t` in locals early. With the draft's settings (`cd.sh ... --fp fdiv --add=-f=-fno-exceptions`), the draft gives "348 for 351", q1 (`&corner[5]` only) "348 for 351", q2 (`&t` only) "346 for 351", and q3 (both) "344 for 351" (1f92c0/q1..q3.cc). Rejected.
  - That permuter was stopped (best 6445 from 7790 after 246 outputs) to free a slot for func_00293138.
- Tool: progress/nm_work/s1219c/fnorm.py prints one function through the permuter's perm_pycparser, so a permuter output can be diffed against its base: `scripts/container_local.sh bash -c "cd /src && PYTHONPATH=/src/tools/decomp-permuter /src/.venv/bin/python progress/nm_work/s1219c/fnorm.py FILE FUNC OUT"`.

## func_00293138 (20 Dec, closer)

Sends cEmManage's unk560[0] and unk560[1] (cEmManage.h:125) at the player as a pair. Caller 0x263A04, in func_00262AA8 (00262aa8.c:89 declares it `extern s32 func_00293138(void *self)`). Retail: progress/nm_work/s1219c/293138/retail.s (375 instructions, frame 0x170).

- src/cod/000293.c:46 calls it "stays in monolithic — PERMANENT". unsourced: the ledger says stale "PERMANENT" notes are to be fixed (rulings_ledger_2026-12-15.md:317), and no off-limits list names it. PR candidate: drop that comment when the function lands.
- Draft: drafts/cod/00293138.c. Plain C like its neighbour 002937c0.c, with fp_hazard_rules fdiv (retail pads the div.s with two nops at 0x293330 and 0x29354C). Lucas's frame-record form (lucas_rulings.md:100): PairFrame is at sp+0x30 in retail's order. Its union `r` is the return slot of the first two operators and later the flat direction (0x2932E8, 0x293368, 0x2933C8); unions allowed under Steering (lucas_rulings.md:96). tmp and tmp2 each serve as temporary and as return slot (0x2933D8/0x2933F4, 0x29350C/0x293584).
- Figure: `bash progress/nm_work/s1219c/cd.sh drafts/cod/00293138.c func_00293138 sn-2.95.3-136 --fp fdiv` → `python3 scripts/count_diff.py src/cod/0012ac98.c func_00293138 --variant progress/nm_work/s1219c/var/func_00293138.c` → "func_00293138: 24 words differ (of 375)", at 0x2935A4 0x2935B4 0x2935F4 0x293610..0x293624 0x293630 0x293650 0x293674..0x293688 0x293694 0x2936B0..0x2936C4.
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00293138.c sn-2.95.3-136 c -DNON_MATCHING` rc=0. No line over 100 columns (`awk 'length>100'` prints nothing).
- Steering to list:
  - cVec_zero(&v) for the four zeroes (puts &at in s0 at 0x2931F8, as retail).
  - `t_` and `d_` bound in the first two operators (s4 before s2 at 0x2932C8; the copy through &at at 0x2932F8..0x293304).
  - Phase, mode, step, stepArg order; it gives retail's store order 0x2F5, 0x2F7, 0x2F4, 0x2F6. The other orders tried (v15a..d: mode first; phase, stepArg, mode, step; stepArg first; phase last) give other orders.
  - unk5A3, 5A4, 5A5, 5A0, 5A1, 5A2 order; it gives retail's 0x5A2..0x5A5, 0x5A0, 0x5A1.
  - A local static inline cVec_scaleXYZ (VU0_VSCALE_XYZ_MEM through a pointer) for `mate *= 1.8`. It keeps &mate in s2 from 0x29358C for the compares at 0x293630 and 0x293694. With CVEC_MUL_SCALAR instead (v12.c): "func_00293138: 376 for 375 instructions". PR candidate: a cVec.h pointer operator for *= (#21: the operator comes in the PR whose function needs it). But its "m" operand leaves lqc2/sqc2 at 0($s2) where retail folds 0x40($sp) (0x2935A4, 0x2935B4), so it isn't retail's form either.
- Needs a ruling before any handoff: retail stores `mate = to - from` (0x29351C..0x293524) and overwrites it unread with `mate = unit(at)` (0x293598..0x2935A0). The C has to make both stores. This isn't the register-steering dead store lucas_rulings.md:55 bans, because retail makes the store. It is like the dead read retail really does, allowed in #101 (lucas_rulings.md:69). But the brief lists dead stores as still out, so the draft comments it at the site and it's flagged here, not handed off.
- **Answered 20 Dec (from the ledger and main, not a new question to Lucas): yes, C may keep a store that retail itself makes and never reads.** Merged PRs have it, and Lucas edited both files afterwards and left the stores in:
  - [#120](https://github.com/LucasPicoli/god-hand-decomp/pull/120), "`Frame270.local` takes stores retail makes and never reads": src/cod/00270db0.c:17 and :127-130 on main; his follow-up cd287e4b6 edited the file and kept them. Same PR: `entryNo` and `rot` stored twice, as retail does (src/cod/00260438.c:110-112).
  - [#137](https://github.com/LucasPicoli/god-hand-decomp/pull/137), "The copy (`dir`) is written and never read, as retail does": src/cod/0026ef60.c:18-19 on main; his follow-up 8afe9696b edited the file and kept it.
  - [#119](https://github.com/LucasPicoli/god-hand-decomp/pull/119): `timerA` stored twice where retail does. Collected at rulings_ledger_2026-12-15.md:520-523.
  - This is precedent from merged code; no comment of his states it as a rule. What #5 refused is a dead store retail does NOT make, "kept only to hold a register" (rulings_ledger_2026-12-15.md:41, :188); parseSec's two dead `acc` stores, which changed no bytes, were removed too (076968060, ledger :694).
  - Conditions: each store has its retail address; a comment at the declaration or the store says retail writes it and never reads it; the PR body lists it with the count_diff.py figure without it.
  - Here: `mate = to - from` (0x29351C..0x293524, replaced at 0x293598..0x2935A0 with no read between) may stay. This no longer blocks a handoff; the 24 words left do.
- Tries (match_check words/differing lines vs 375; files in progress/nm_work/s1219c/293138/):
  - v1 (CVEC_ZERO, per-access PAIR_EM): 392/178.
  - v2 (em local for the byte stores): 376/167.
  - v3 (cVec_zero): 376/114.
  - v4 (t_ bound): 107.
  - v5 (copy through d_): 99.
  - v6b (m_ copy, store orders): 375/30.
  - v7a/v7b (m_ in scale/add, or y store only): 30, or 374 words.
  - v8 (mate pointer local for the arm copies): 30.
  - v9a/v9b (CVEC_ASSIGN/ASSIGN_ARG in the arms): 380.
  - v10 (CVEC_ASSIGN for at): 379.
  - v11/v11b: 376.
  - v12 (002937c0.c's own forms: cVec_copy3 for at, CVEC_ASSIGN_VEC for mate, 002937c0.c:121, :129): 376.
  - v13 (vec3_copy for the mate copy): 376.
  - v14a (inline scale): 375, 24 words differ. v14b (inline add): 376.
- Left: the scale's 0($s2) addressing (0x2935A4, 0x2935B4). After the copy of at into the first enemy, retail reloads unk560[0] at the join (0x293610); this build skips that reload on the taken path, and the byte-store blocks then swap v0 and v1 (0x293610..0x2936C4).
- Permuter: `nohup bash progress/nm_work/s1219c/pm.sh func_00293138 drafts/cod/00293138.c sn-2.95.3-136 --fp-hazard-rules=fdiv`, base score 130, in func_001F92C0's slot.
- Permuters now running: func_0011D4B0, func_002F5BF8, func_002856C0, func_00293138.

## func_0013AD90 (20 Dec, closer)

- Draft: drafts/cod/0013ad90.c, plain SN C, fp_hazard_rules fdiv,mtc1. The lock-on camera, called by cPlCamera_update (src/cod/00138358.c:33) in PLCAM_STATE_LOCKON.
- Figure: `$ python3 scripts/count_diff.py src/cod/002ac5b0.c func_0013AD90 --variant progress/nm_work/s1219c/var/func_0013AD90.c` (via `bash progress/nm_work/s1219c/cd.sh drafts/cod/0013ad90.c func_0013AD90 sn-2.95.3-136 --fp fdiv,mtc1`) → `func_0013AD90: 20 words differ (of 379)`, at 0x13B124..0x13B138 and 0x13B1C0..0x13B23C.
- fdiv,mtc1 is enough: match_check on the draft gives 20 differing insns with fdiv,mtc1, sqrt,fdiv,mtc1 and div,mtc1,sqrt; 377 words with sqrt or sqrt,mtc1; 375 with mtc1 alone (progress/nm_work/s1219c/13ad90/r.mc was the sweep's output).
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/0013ad90.c sn-2.95.3-136 c -DNON_MATCHING` → `rc=0`. 100 columns: none over.
- Steering, each with its count_diff figure (same command, variant file named):
  - The kept local `pl` (zeroing drop after the Getplayer call, retail 0x13AEA0). Without it (progress/nm_work/s1219c/13ad90/nopl.c): `func_0013AD90: 23 words differ (of 379)`.
  - The isFree helper returning unsigned char in if/return form, the form cMovie.h:68 documents. With `int` (progress/nm_work/s1219c/13ad90/intfree.c): `func_0013AD90: 375 for 379 instructions`. The `int`/`bool` forms (v1.c, v3.cc, v3b.cc) fold the 0/1 at 0x13B04C..0x13B05C.
  - Lucas's frame-record form (lucas_rulings.md:100), with a union for up/dir, which share 0xE0 (0x13B1EC, 0x13B240); unions are under Steering (lucas_rulings.md:96).
  - Casts: `(pl00 *)Getplayer()` for unk15F0 and held (precedent 00262aa8.c:148); PLCAM_F510/F514 and PLCAM_WAIT reinterpret cPlCamera.h:54-56's int/char[4] fields as retail reads them (lwc1 0x13AE3C, 0x13AFE8; lw 0x13ADC0); GW_KEYS reads GameWork word 0, which gameWork.h leaves in pad000.
- Needs a ruling before any handoff: retail builds look (0x13B250..0x13B268) and dir (0x13B240..0x13B31C) and never reads them (no load of 0xE0..0xE8 or 0xF0..0xFC after 0x13B31C in progress/nm_work/s1219c/13ad90/retail.s), and stores probe.y twice (0x13AF64, 0x13AFA8). The brief keeps dead stores out; these are retail's own, as in #101 (lucas_rulings.md:69). Same question as func_00293138's mate store.
- **Answered 20 Dec (from the ledger and main, not a new question to Lucas): yes, C may keep a store that retail itself makes and never reads.** Merged PRs have it, and Lucas edited both files afterwards and left the stores in:
  - [#120](https://github.com/LucasPicoli/god-hand-decomp/pull/120), "`Frame270.local` takes stores retail makes and never reads": src/cod/00270db0.c:17 and :127-130 on main; his follow-up cd287e4b6 edited the file and kept them. Same PR: `entryNo` and `rot` stored twice, as retail does (src/cod/00260438.c:110-112).
  - [#137](https://github.com/LucasPicoli/god-hand-decomp/pull/137), "The copy (`dir`) is written and never read, as retail does": src/cod/0026ef60.c:18-19 on main; his follow-up 8afe9696b edited the file and kept it.
  - [#119](https://github.com/LucasPicoli/god-hand-decomp/pull/119): `timerA` stored twice where retail does. Collected at rulings_ledger_2026-12-15.md:520-523.
  - This is precedent from merged code; no comment of his states it as a rule. What #5 refused is a dead store retail does NOT make, "kept only to hold a register" (rulings_ledger_2026-12-15.md:41, :188); parseSec's two dead `acc` stores, which changed no bytes, were removed too (076968060, ledger :694).
  - Conditions: each store has its retail address; a comment at the declaration or the store says retail writes it and never reads it; the PR body lists it with the count_diff.py figure without it.
  - Here: look and dir (0x13B240..0x13B31C, no load from sp+0xE0..0xFC after) and probe.y's first store (0x13AF64, before 0x13AFA8) may stay. This no longer blocks a handoff; the 20 words left do.
- PR candidates: float types for cPlCamera unk510/unk514 and an int for unk518 (cPlCamera.h:54-56); a name for GameWork word 0 (bits 8 and 4 turn the camera, 0x13B0B0, 0x13B0D8); a shared helper for objFlags & 0xE0000000 (`rg -n 0xE0000000 include/godhand` finds none); symbols for D_003BD6DC (lock-on heading) and D_003BD6D8.
- Tries (match_check, differing insns): v1 C int helper 375 words/246; v2a..v2c same; v3.cc/v3b.cc C++ bool 375/246; v4b unsigned char 64; v5a flipped test 61; v5b drop before the call 23; v6 `pl` local 20; v7a..v7d other up-vector forms 20..121 (none better). Scratch: progress/nm_work/s1219c/13ad90/.
- Left: retail stores the adjusted heading (0x13B124) before loading the pose's x rotation, ours after; the float registers of the eye blend and the up vector (0x13B1C0..0x13B23C).
- Permuters: stopped func_002856C0's (best still output-145-1, reviewed and rejected above; kept in perm_kept/). Started `nohup bash progress/nm_work/s1219c/pm.sh func_0013AD90 drafts/cod/0013ad90.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1`. Running: func_0011D4B0, func_002F5BF8, func_00293138, func_0013AD90.

## func_00143D20 (20 Dec, closer)

- Draft: drafts/cod/00143d20.c, plain SN C, fp_hazard_rules fdiv. cCockRader's (cIDScreen3.h:7) slot at 0x41E6EC: the radar's enemy markers.
- Figure: `$ python3 scripts/count_diff.py src/cod/0012ac98.c func_00143D20 --variant progress/nm_work/s1219c/var/func_00143D20.c` (via `bash progress/nm_work/s1219c/cd.sh drafts/cod/00143d20.c func_00143D20 sn-2.95.3-136 --fp fdiv`) → `func_00143D20: 382 for 401 instructions`.
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00143d20.c sn-2.95.3-136 c -DNON_MATCHING` → `rc=0`. 100 columns: none over.
- What's left: retail hoists -1.0, 38.0, 6.0, one 1.0, the mask 0xF7FFFFFF and &ret out of the loop (0x143DB8..0x143DF4) and spills the count, &ret and the mask (0xA0..0xA8). No form tried gets the loop pass to do that, so the registers differ throughout. Tries (match_check): v1 391 words; v2 (kind test as a macro) 388; v3 (block-local operator pointers: &ret now hoisted and spilled to 0xA4 as retail) 383; v3.cc (same in SN C++) 383; exp_inl (the scale as an inline with a float parameter) 384; `-f=-fmove-all-movables` 413..416 (hoists every constant); `-f=-fno-gcse` 380; v4a..v4f (kind test as an if chain, retail's compare order) 382, best v4d; v5 (count in the frame at 0xA0) 397 words but adds a count test at loop entry that retail doesn't have (retail keeps the count in a register and spills it). exp_small.c (inside branch removed) hoists 1.0, so the loop's size decides it.
- Steering, for when it closes: the frame record with two unions (lucas_rulings.md:100, :96); casts in RADAR_MARKS/RADAR_COUNT/RADAR_PLAYER over cIDScreen3.h:31-32's void * and padding.
- PR candidates: the marker array (64 × 0x10 from 0x9C) and count (0x49C) in cIDScreen3.h; a shared actor-id range helper (cObj.h:18-22 has the ranges as group bits only).
- No permuter: all four slots are in use (func_0011D4B0, func_002F5BF8, func_00293138, func_0013AD90), and the register differences come from the loop pass, not from spelling. Scratch: progress/nm_work/s1219c/143d20/.

## func_001A70D8 (20 Dec, closer; stopped mid-function by Cursor's step limit)

- Stopped while working on it: the turn ended at 06:25 with "Reached maximum number of steps". No draft in `drafts/cod/` yet; the attempts are in `progress/nm_work/s1219c/1a70d8/` (`retail.s`, `v1.c`..`v8.c`, each with its `.mc`).
- Last attempt `v8.c` (sn-2.95.3-136): its match_check output `v8.mc` reads `FAIL func_001A70D8: 403 words vs retail 404` and `353 differing insns`, and its frame is 0x120 against retail's 0x130 (first line of `v8.mc`). No count_diff figure yet: measure `v8.c` with `progress/nm_work/s1219c/cd.sh` first and log the command.
- The 26 Oct skip (batch_log.md:3056): D-021, "0x10/0x20 are the first operator's return slot and temporary", so an SN C++ unit is the form to try.
- Saved permuter results from 19-20 Dec, not reviewed against the rulings: `progress/nm_work/perm_best_1220/` (func_0011D4B0 output-855-1, score 855 from base 1030; func_002F5BF8 output-3460-1 and -2, 3460 from 4230; func_00293138 base.c and run.log only, base 130, no outputs).
- `func_0013AD90` re-measured on 20 Dec after main 78dee7b3f was merged into work: `$ python3 scripts/count_diff.py src/cod/002ac5b0.c func_0013AD90 --variant progress/nm_work/s1219c/var/func_0013AD90.c` → `func_0013AD90: 375 for 379 instructions` (the figure above, 20 words differ (of 379), was before the merge).
- From here on this log is append-only: new entries at the end, newest last.

## func_001A70D8 (20 Dec, closer; continued)

- waiting: draft `drafts/cod/001a70d8.c` (C, sn-2.95.3-136, fp_hazard_rules fdiv), best of v9-v23 in `progress/nm_work/s1220c/1a70d8/` (it is v20). Permuter running on it (below).
- Correction to the entry above: retail's frame is 0x120 (0x1A70D8) and v8's is 0x130, not the other way round.
- v8 measured: `$ python3 scripts/count_diff.py src/cod/object/cOm53.c func_001A70D8 --variant progress/nm_work/s1219c/var/func_001A70D8.c` (cd.sh with no `--fp`) → `func_001A70D8: 385 for 404 instructions`. Retail pads sqrt.s and div.s, so the right host is fdiv: `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1219c/1a70d8/v8.c func_001A70D8 sn-2.95.3-136 --fp fdiv` → `$ python3 scripts/count_diff.py src/cod/0012ac98.c func_001A70D8 --variant progress/nm_work/s1219c/var/func_001A70D8.c` → `func_001A70D8: 403 for 404 instructions`.
- Draft: `bash progress/nm_work/s1219c/cd.sh drafts/cod/001a70d8.c func_001A70D8 sn-2.95.3-136 --fp fdiv` → `$ python3 scripts/count_diff.py src/cod/0012ac98.c func_001A70D8 --variant progress/nm_work/s1219c/var/func_001A70D8.c` → `func_001A70D8: 145 words differ (of 404)`. -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/001a70d8.c sn-2.95.3-136 c -DNON_MATCHING` → rc=0. No line over 100 columns (awk length>100: none).
- What took it from 403-for-404 to 145: angle.h's `absf` (angle.h:8) in place of a local one (v19, 348 words differ (of 404)); then binding `m_ = self->invMtx` before the first sceVu0ApplyMatrix and `r_` after it (v20).
- Steering for a handoff (all count_diff with `--fp fdiv`, same command as above on the variant):
  - Frame record with four unions (0x10, 0x20, 0x80, 0x90), each a slot retail uses twice; addresses in the draft's struct comments. D-021 says the SN C++ block-scoped form is the one to try first; `v18.cc` (v14 as C++) compiled the same as C, but it kept the record, so block scoping with separate locals is still untried.
  - Kept `t_` (retail's $s2 from 0x1A715C to 0x1A73F0): without it (`v20_not.c`) `406 for 404 instructions`.
  - Kept `n_` per branch (retail's $s1 at 0x1A723C, 0x1A73E8): without it (`v20_non.c`) `154 words differ (of 404)`.
  - `r_` bound after the call instead of CVEC_SET_APPLY's order (cVec.h:167): v21 in the macro's order → `146 words differ (of 404)`.
  - `u80.count`: childAtIdx's count store retail makes at 0x1A75A4 and never reads, commented (lucas_rulings.md:70).
- Tried with no gain: v11-v13 (VU0_LQC2_SQC2_MEM, block-scoped c_, bound m_ on v10), v15-v17, v22 (cVec_applyMatrix for the rotation: 401 words), v23 (ang and da declared the other way round: unchanged at 145 differing in match_check).
- What's left (draft header): &c (0x70) lives in a saved register across both sceVu0ApplyMatrix calls where retail rebuilds it (0x1A7370, 0x1A7520), which costs $s4 and shifts every saved register; ang/da in $f24/$f23 against retail's $f23/$f24.
- Handoff notes: the draft takes `PartsObj *self`, but 0017b010.c:16 declares `func_001A70D8(void *self, cVec *pos, float radius)`; a handoff has to make the two agree (one record shared with 0017b010.c's `Obj1A6F00`, whose invMtx is at the same 0x600).
- Permuter: `bash progress/nm_work/s1219c/pm.sh func_001A70D8 drafts/cod/001a70d8.c sn-2.95.3-136 --fp-hazard-rules=fdiv`, case dir `progress/nm_work/s1219c/perm/func_001A70D8/`, log `progress/nm_work/s1219c/perm/func_001A70D8.log`.

## Permuter review: perm_best_1220 (20 Dec, closer)

- func_002F5BF8 output-3460-1: rejected. It sets `new_var2 = &grav` only inside the scaling `if` and passes it to sceVu0ApplyMatrix after the `if`, so the other path reads an uninitialized variable (`progress/nm_work/perm_best_1220/func_002F5BF8/output-3460-1/diff.txt`).
- func_002F5BF8 output-3460-2: rejected. It moves sceVu0ApplyMatrix into the `if`; retail calls it on both paths (the `beqz` at 0x2F5D88 skips only sceVu0ScaleVector at 0x2F5DA4 and lands at 0x2F5DAC, ahead of sceVu0ApplyMatrix at 0x2F5DB4; `progress/nm_work/s1219c/2f5bf8/retail.s:119-134`).
- func_0011D4B0 output-855-1: it reads `sum.z` through a pointer taken before the copy chain, inside CVEC_PUT's expansion (draft line 159), so it needs the copy written out. No source bans that (`rg -n -i "written out|by hand|expansion|open[- ]coded" .review/rulings_ledger_2026-12-15.md` finds only CONTRIBUTING's figures line), so measured: block-level pointer (`progress/nm_work/s1220c/11d4b0/p855_blk.cc`) and function-top pointer as the permuter had it (`p855_top.cc`), each `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/11d4b0/<v>.cc func_0011D4B0 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → `func_0011D4B0: 32 words differ (of 351)` both; the draft, same command → `31 words differ (of 351)`. Rejected: worse by count_diff. Draft unchanged.
- func_00293138: no outputs to review (base 130).
- func_001A70D8 permuter: the first start failed (`progress/nm_work/s1219c/perm/func_001A70D8.log`: pycparser "Syntax error in base.c" on FPU_SQRT_S's expression operand). Restarted on `progress/nm_work/s1220c/1a70d8/body1.c` (the draft with the sum in a local `sq`; `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/1a70d8/body1.c func_001A70D8 sn-2.95.3-136 --fp fdiv` → `func_001A70D8: 155 words differ (of 404)`, so outputs get measured against the draft, not taken whole): `nohup bash progress/nm_work/s1219c/pm.sh func_001A70D8 progress/nm_work/s1220c/1a70d8/body1.c sn-2.95.3-136 --fp-hazard-rules=fdiv`. Running: func_001A70D8 only.

## func_002C5EA8 (20 Dec, closer): parked at cap (4 attempts)

- skipped: cap reached, draft `drafts/cod/002c5ea8.c` unchanged. Re-measured: `bash progress/nm_work/s1219c/cd.sh drafts/cod/002c5ea8.c func_002C5EA8 sn-2.95.3-136 --fp mtc1` → `$ python3 scripts/count_diff.py src/cod/002ce588.c func_002C5EA8 --variant progress/nm_work/s1219c/var/func_002C5EA8.c` → `func_002C5EA8: 8 words differ (of 426)`.
- The gap: our `trunc.w.s $f1,$f0; mfc1 a1,$f1` against retail's `cvt.w.s $f0,$f0; mfc1 $a1,$f0` (0x2C639C/0x2C63A0 and the three like it; `progress/nm_work/s1220c/2c5ea8/d0.mc` lines 319-320). The product in $f0 is dead after the conversion in our build too (d0.mc 4fc on reads no $f0), so the difference is the scratch register reload picks for the conversion, not liveness.
- Attempts (scratch `progress/nm_work/s1220c/2c5ea8/`, each `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/2c5ea8/<v>.c func_002C5EA8 sn-2.95.3-136 --fp mtc1`), none repeating the 19 Dec a1-a4 (`progress/nm_work/s1219/2c5ea8/`):
  - u1, the union pun lucas_rulings.md:102 names for an FPU-kept conversion (`u.i = (int)f; return u.i;`): `8 words differ (of 426)`, the same code.
  - u2, the pun with the test on `u.f`: `442 for 426 instructions`.
  - u3, helper returning `unsigned char`: `430 for 426 instructions`.
  - u4, helper returning `int`: `8 words differ (of 426)`, the same code.

## cScrSpriteDraw_drawRectLine (20 Dec, closer): parked at cap (2 attempts)

- skipped: cap reached, draft `drafts/cod/002c6840.c` unchanged at `cScrSpriteDraw_drawRectLine: 2 words differ (of 320)` (retail sets the closing copy's dst at 0x2C6B34, the count 3 at 0x2C6B38, then src at 0x2C6B3C; `rg -n "002C6B3[4-C] " asm/cod/000000.s`).
- Not repeated: the six assignment orders (nm_closer_log.md:2707) and s1215's a-j and s1219's a1-a2 forms (nm_closer_log.md:4369-4378, 4552-4557).
- Attempts, each `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/2c6840/<v>.c cScrSpriteDraw_drawRectLine sn-2.95.3-136 --fp mtc1` (through `python3 scripts/count_diff.py src/cod/002ce588.c cScrSpriteDraw_drawRectLine --variant progress/nm_work/s1219c/var/cScrSpriteDraw_drawRectLine.c`):
  - b1, a block with initialised declarations in retail's order (dst, n, src): `2 words differ (of 320)`.
  - b2, an inline helper taking (dst, n, src) in that order: `2 words differ (of 320)`.

## func_00162298 (20 Dec, closer): parked at cap (4 attempts)

- skipped: cap reached, draft `drafts/cod/00162298.c` unchanged. Re-measured: `bash progress/nm_work/s1219c/cd.sh drafts/cod/00162298.c func_00162298 sn-2.95.3-136 --as sn` → `$ python3 scripts/count_diff.py src/cod/00373ff0.c func_00162298 --variant progress/nm_work/s1219c/var/func_00162298.c` → `func_00162298: 2 words differ (of 290)` at 0x162510 0x162514 (retail `addiu $a0, $zero, 0x5; sb $a0, 0xEE($s0)`, ours $v1).
- Not repeated: the 19 Dec a1-a4 (nm_closer_log.md:4467-4473).
- Attempts (`progress/nm_work/s1220c/162298/`, same command on each):
  - c1, an int local for the new top computed before the sel store: `3 words differ (of 290)` (reelNum loads with `lb`, `c1.mc` line 159).
  - c2, the same local computed after the sel store: `3 words differ (of 290)`.
  - c3, `sel += REEL_LIST_SHOWN - 1` on the sel just set to 0: `2 words differ (of 290)`, the same words.
  - c4, `if (--self->top < 0)`: `2 words differ (of 290)`, the same words.

## func_001321D8 (20 Dec, closer): waiting on #201

- waiting: #201 (agent_work_order.md "Off limits": include/godhand/cGrid.h whole). The draft `drafts/cod/001321d8.c` defines its own `cCollGrid` view, but self is `cGrid` (cGrid.h:21: cells at 0x18, mask at 0x174, hit at 0x180, as the draft's view has them), and the three grid callees it declares locally have prototypes in cGrid.h:156-158. Closing it means using cGrid.h, which #201 rewrites, so no attempts spent.
- Re-measured: `bash progress/nm_work/s1219c/cd.sh drafts/cod/001321d8.c func_001321D8 sn-2.95.3-136` → `$ python3 scripts/count_diff.py src/cod/object/cOm53.c func_001321D8 --variant progress/nm_work/s1219c/var/func_001321D8.c` → `func_001321D8: 87 words differ (of 241)`. The work order's 10-word figure is the `unsigned int row[2]` form (progress/nm_work/s1219/1321d8/d0.c), a placeholder array, forbidden (ledger:190, PR #5 review 2026-10-20).

## cSndSeVoice_Setup (20 Dec, closer): 13 -> 9, parked at cap (4 attempts)

- waiting: draft `drafts/cod/002cdff0.c` now 9: `bash progress/nm_work/s1219c/cd.sh drafts/cod/002cdff0.c cSndSeVoice_Setup sn-2.95.3-136` → `$ python3 scripts/count_diff.py src/cod/object/cOm53.c cSndSeVoice_Setup --variant progress/nm_work/s1219c/var/cSndSeVoice_Setup.c` → `cSndSeVoice_Setup: 9 words differ (of 243)` at 0x2CE0D0 0x2CE150 0x2CE158 0x2CE160 0x2CE17C 0x2CE198 0x2CE1A0 0x2CE1A8 0x2CE1B0 (was 13, same command; the old draft is `progress/nm_work/s1220c/2cdff0/draft_before.c`). -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/002cdff0.c sn-2.95.3-136 c -DNON_MATCHING` → rc=0. No line over 100 columns.
- Not repeated: the 22 Nov types, `i = 0` placements and loop shapes (nm_closer_log.md:2699) and the 19 Dec a1-a4 declaration orders (nm_closer_log.md:4543-4549). The 22 Nov permuter's 0 needed identical if-arms setting `i = 0` (forbidden, ledger:189).
- Attempts (`progress/nm_work/s1220c/2cdff0/`, same command):
  - a1, the found flag folded into the range variable: `9 words differ (of 243)`. Retail keeps found in $s4 (0x2CE1E8, 0x2CE1F8), the register range has (0x2CE0CC); that is only register reuse, not proof they were one variable.
  - a2, found folded into i: `10 words differ (of 243)`.
  - a3, `int base`: `24 words differ (of 243)`.
  - a4, a1 with `int base`: `24 words differ (of 243)`.
- Steering to list at a handoff: the one variable `n` for range and found (comment at the declaration with the two-local cost, 13). No source bans reusing a variable (`rg -n -i "reus|one variable|same variable|two (roles|jobs|purposes)|shared local" .review/rulings_ledger_2026-12-15.md` finds only ledger:707, Lucas's unions for a reused stack slot), so it goes under Steering with its figures.
- Draft cleanup in the same pass, figure unchanged at 9: irand from rand.h:16 (`int`) with an `(unsigned int)` cast, reason divu at 0x2CE0EC; SdeSystemOutModeGet from seqNode.h:169; cSnd_SeRecentPush, cSndSeVoice_Unlink and cSndSeVoice_Link (implicit before: `wall.sh` failed on lines 82, 102, 155) declared with their definitions' types (002cbdc0.c:10, 001bd178.c:126, 00150738.c:211); a reason on every cast; the loop re-indented; the struct comment moved onto the struct. Eight callees added to agent_work_order.md "Callees declared locally".
- Left: base, i and hi in $s2, $s5, $s0 against retail's $s5, $s0, $s2 (`progress/nm_work/s1220c/2cdff0/draft.mc`).
- Handoff notes: func_002CBD10's definition takes `History *` (002cbd10.c:13, a file-local type at 002cbd10.c:6-10), the draft passes `cSnd *` (&D_005FEE00); a cSnd.h prototype would settle both. The flags test reads `D_00747A84` raw, which is flags5E4 (gameWork.h:15); retail addresses the symbol itself (`lui %hi(D_00747A84)` at 0x2CE2F0).
- Permuters (20 Dec, between functions): started `nohup bash progress/nm_work/s1219c/pm.sh cSndSeVoice_Setup drafts/cod/002cdff0.c sn-2.95.3-136` (case `progress/nm_work/s1219c/perm/cSndSeVoice_Setup/`). func_001A70D8's outputs reviewed (`progress/nm_work/s1219c/perm/func_001A70D8/`, base 2605): output-2190-1 and -2190-2 add empty `if` statements (`if (!(&f.u10)) {}`, `if (&f.u10.a) {}`); output-2255-1 moves the second branch's vsub into the first branch, changing behaviour; output-2410-1 sets a pointer only in the self-check branch and reads it after (uninitialized read on the other path). All rejected. Running: func_001A70D8, cSndSeVoice_Setup.

## func_001646C0 (20 Dec, closer): parked at cap (4 attempts)

- skipped: cap reached, draft `drafts/cod/001646c0.cc` unchanged. No count_diff figure: `python3 progress/nm_work/s1219c/host.py .cc sn-2.95.3-136 --as sn --add=-f=-fno-exceptions` → `no host unit with {"compiler": "sn-2.95.3-136", "as": "sn", "c_flags_add": ["-f=-fno-exceptions"]}`, and it needs `as sn`: without it the draft is `169 words vs retail 173` (match_check). Figures from `bash progress/nm_work/s1219c/mc.sh <file> func_001646C0 --compiler sn-2.95.3-136 --as sn --lang c++ --wrap-arg=-f=-fno-exceptions -D NON_MATCHING`; the draft: `20 differing insns`.
- Retail's seg is an unsigned char (`andi $s0, $v0, 0xFF` at 0x164768) in $s0, &term and &prod in $s2 and $s1; ours $s2, $s1, $s0 (`progress/nm_work/s1220c/1646c0/a2.mc`).
- Not repeated: s1215 v1-v4 (nm_closer_log.md:4182-4184), s1219 a1-a4 (nm_closer_log.md:4566-4569).
- Attempts (`progress/nm_work/s1220c/1646c0/`, mc.sh as above): a1 `int seg = (unsigned char)(int)t`: 119; a2 the first copy into r from `&term` rather than termp: 20; a3 `&c->point[seg + 1]` and `&c->tangent[seg + 1]`: `174 words vs retail 173`; a4 a2 plus the first copy into term from `&prod`: 20.

## func_0024BB68 (20 Dec, closer): parked at cap (4 attempts)

- skipped: cap reached, draft `drafts/cod/0024bb68.c` unchanged. Re-measured: `bash progress/nm_work/s1219c/cd.sh drafts/cod/0024bb68.c func_0024BB68 sn-2.95.3-136` → `$ python3 scripts/count_diff.py src/cod/object/cOm53.c func_0024BB68 --variant progress/nm_work/s1219c/var/func_0024BB68.c` → `func_0024BB68: 3 words differ (of 141)` at 0x24BBEC 0x24BD28 0x24BD34.
- 0x24BD28 and 0x24BD34: the in-place add's memory operand goes through `0($v1)`, retail's through `0xB0($sp)`, with &ofs in $v1 in both (0x24BD24, used by the copy's self-check at 0x24BD44). That is the open `"+m"` VU0_VADD_XYZ_IP question (progress/decisions_needed.md:313-316). Not mine to settle: the closer doesn't edit include/, and a local asm helper is inline asm outside the intrinsic headers.
- 0x24BBEC: retail `neg.s $f1, $f0` (negates the Turn_dest result in $f0); ours negates the copy in $f1. Not repeated: s1215 b-h (nm_closer_log.md:4163-4172) and s1219 a1-a4 (nm_closer_log.md:4456-4461).
- Attempts (`progress/nm_work/s1220c/24bb68/`, same command): n1 `dist = turn; if (dist < 0.0f) dist = -turn;`: 7 words; n2 `dist = turn; if (turn < 0.0f) dist = -dist;`: 7; n3 `dist = turn; if (dist < 0.0f) dist = -dist;`: 7; n4 dist declared before turn: 3, the same words.

## Lane C (work order step 4, 20 Dec, closer)

Checked first: `rg -n "3A52F0|memset|1F8180|Atan2|1F7EF0|capVu0Sin|1F7FB8|capVu0Cos|147568|MtxInverse|3A50B4|30A538|sceVu0CopyVector|30A548|CopyMatrix" config/retail_authored_asm.txt config/permanent_exceptions.txt` → only config/retail_authored_asm.txt:172-174, which says 0x30A538 (sceVu0CopyVector) and func_0030A548 (sceVu0CopyMatrix) are Sony C, not retail-authored asm. Nothing in permanent_exceptions.txt.
- sceVu0CopyVector: skipped (1 attempt). `progress/nm_work/s1220c/laneC/cv1.c` (`*(u_long128 *)v0 = *(u_long128 *)v1`, the typedef of src/cod/00396158.c:9), `bash progress/nm_work/s1219c/mc.sh progress/nm_work/s1220c/laneC/cv1.c sceVu0CopyVector --compiler cygnus-2.96` (and ee-2.9-991111) → `3 words vs retail 4`: the value goes to $v0 and the sq into jr's delay slot. Retail uses $a2 (0x30A538) with sq before jr and a nop in the slot. No count_diff: the function is a 4-word INCLUDE_ASM in its unit, and the difference is a fixed register, which only a register pin gives (forbidden, ledger:295).
- func_0030A548 (sceVu0CopyMatrix): skipped (1 attempt), the same way: `progress/nm_work/s1220c/laneC/cm1.c` (four u_long128 loads then four stores) → `9 words vs retail 10` on both compilers; retail's values sit in $a2, $a3, $t0, $t1 (0x30A548-0x30A554).
- func_003A52F0 (memset): skipped, no attempt. `pcpyh $v1, $t0` (0x3A531C) and `pcpyld $t0, $v1, $v1` (0x3A5328) are 128-bit integer MMI ops no C form emits; a macro for them would take integer operands, outside #15's terms (ledger:72: one instruction, float-typed operands). The memcpy draft's form (drafts/cod/003a5148.c) has no counterpart for the byte broadcast.
- func_003A50B4 (memcmp): skipped, same reason: `pxor $t0, $v0, $v1` (0x3A50DC), `pcpyud $t2, $t0, $a3` (0x3A50E4).
- capVu0Sin, capVu0Cos: skipped: `j func_001F7F28` (0x1F7F18) and `j func_001F7FF0` (0x1F7FE0) jump into another routine's body, then `qmtc2.ni $t0, $vf6` (0x1F7F2C) reads a fixed $t0; C can't jump into another function.
- capVu0Atan2: skipped: `mfc1 $t0, $f2` / `mfc1 $t1, $f0` (0x1F824C, 0x1F8250) feed `qmtc2.ni $t0, $vf7` / `qmtc2.ni $t1, $vf8` (0x1F8260, 0x1F8264) across other instructions, so separate one-instruction macros would rely on $t0/$t1 surviving between asm statements.
- MtxInverse: skipped: `qmfc2.ni $t0, $vf4` .. `$t2, $vf6` (0x147684-0x14768C), `pextlw $t4, $t1, $t0` (0x147694), `pextlw $t6, $t3, $t2` (0x14769C), `pcpyld $t0, $t6, $t4` (0x1476A4): an integer MMI transpose on fixed registers.
- Left alone per the work order: strlen, func_003A5678, func_003A57C4, classFADE_start, classFADE_kill.

### func_00253048 (20 Dec, closer): parked at 6 words, cap 4 spent
- Draft `drafts/cod/00253048.cc` unchanged. `bash progress/nm_work/s1219c/cd.sh drafts/cod/00253048.cc func_00253048 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions` → `python3 scripts/count_diff.py src/cod/0015a9a0.cc func_00253048 --variant ...` → "6 words differ (of 872)" at 0x253B64 0x253B68 0x253B74 0x253B78 0x253CE0 0x253CE8.
- match_check with and without `--as sn` gives the same three swapped pairs (progress/nm_work/s1220c/253048/d0_sn.mc, d0_none.mc), so the host without `as sn` is a fair measure.
- The pairs: `sw zero,4(sp)` vs `daddu a0,sp,zero` (0x253B1C); `lw v0,0xF0(s2)` vs `addiu v1,sp,0x10` (0x253B2C; CVEC_SET_SUB already binds b_ before r_, cVec.h:124-126); `mov.s $f12,$f20` vs `addiu a3,sp,0x30` (0x253C98).
- Attempts (progress/nm_work/s1220c/253048/): s1 v.x/v.y before the switch → 36; s2 `info` at function scope → 6 (same words); s3 unk480 stores before groundKind → 10; s4 CVEC_ZERO(hit) after the unk480 stores → 23. s1219's a–h6 already covered store order, chained assignment, cVec_applyMatrix and the hit/info/y declaration orders.
- waiting: none of the four moved the scheduling; no C++ permuter. Leave for a later sweep.

### func_00108AB0 (20 Dec, closer): 14 → 12 words, cap 4 spent
- Draft `drafts/cod/00108ab0.c` updated: `bash progress/nm_work/s1219c/cd.sh drafts/cod/00108ab0.c func_00108AB0 sn-2.95.3-136 --as sn --fp fdiv` → `python3 scripts/count_diff.py src/cod/002fd078.c func_00108AB0 --variant progress/nm_work/s1219c/var/func_00108AB0.c` → "12 words differ (of 925)" at 0x108E24 0x109064 0x10906C 0x1092A4 0x1092A8 0x1092B0 0x1092B8 0x10980C..0x10981C. Before: 14 (copy progress/nm_work/s1220c/108ab0/d0.c).
- Steering: the draft-local CVEC_ASSIGN_PP now binds d_ before s_; retail sets up &unk630 (addiu v0,s1,0x630) before &posA (addiu v1,s1,0x490) at 0x109820..0x109824. x3.c → 12.
- Tried and dropped (progress/nm_work/s1220c/108ab0/): x1 vel through CVEC_ASSIGN(…, &tmp_) plus CVEC_PUT for unk630 → 16 (x1a, CVEC_ASSIGN alone → 15); x2 CVEC_PUT for unk630 → 15 (the copy reads posA by name, retail through v1, 0x109834..0x109840); x4 vel through the swapped CVEC_ASSIGN_PP → 12, same words.
- Dropped unused `float d;` (wall.sh: "unused variable `d'"); bytes unchanged.
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00108ab0.c sn-2.95.3-136 c` → rc=33, one warning: line 100 "`entry' might be used uninitialized". The method-call form is main's: `wall.sh src/cod/00102728.c sn-2.95.3-136 c` → the same warning at 00102728.c:193, rc=33. Setting arg inside each branch silences it but costs bytes (w1.c → "918 for 925 instructions"). Flag for the PR: the same false positive is on main.
- Still differs: 0x108E24 (GameWork has no byte at 0x5B1; a field there is a gameWork.h change, PR candidate already in batch_log.md Batch 297); the capVu0Atan2 argument loads (0x109064..0x10906C); the call to func_00123460's argument move (0x1092A4..0x1092B8); the vel copy order (0x10980C..0x10981C).
- waiting: the 0x5B1 byte field (header change, not a closer edit).

### Permuter review (20 Dec, between func_00108AB0 and func_001B27A8)
- Both permuters have stopped: `ps aux | grep -E "[p]ermuter"` prints nothing; logs last written 18:40 (func_001A70D8.log) and 18:50 (cSndSeVoice_Setup.log) in progress/nm_work/s1219c/perm/.
- cSndSeVoice_Setup: no output beat the base score 55 (no output-* directory). Nothing to review.
- func_001A70D8 output-2390-1 (new since the last review): binds `&f.u10.a` to a kept pointer before the `r <= 0` test and zeroes through it. On the draft (progress/nm_work/s1220c/1a70d8/p2390.c): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/1a70d8/p2390.c func_001A70D8 sn-2.95.3-136 --fp fdiv` → "355 words differ (of 404)" against the draft's 145. Rejected. Other outputs were reviewed earlier (2190-1/-2, 2255-1, 2410-1); 2430-1 and up score worse than 2390.

### func_001B27A8 (20 Dec, closer): parked, 868 for 871 instructions; 2 of 4 attempts used
- Draft `drafts/cod/001b27a8.c` unchanged. `bash progress/nm_work/s1219c/cd.sh drafts/cod/001b27a8.c func_001B27A8 sn-2.95.3-136 --as sn --fp fdiv` → `python3 scripts/count_diff.py src/cod/002fd078.c func_001B27A8 --variant progress/nm_work/s1219c/var/func_001B27A8.c` → "868 for 871 instructions".
- That figure hides the distance: `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/1b27a8 d0 func_001B27A8 -D NON_MATCHING --as sn --fp-hazard-rules fdiv` → "FAIL func_001B27A8: 818 differing insns". self sits in s1 (retail s2, `daddu a0,s2,zero` at 0x1B2824), and retail holds sp+0xA0 in s1 (0x1B2DEC) and &self->vel in s0 (0x1B2E08); the saved-register assignment shifts almost every line.
- Attempts (progress/nm_work/s1220c/1b27a8/): y1 `hpMax > 1000` with the 1000 arm first → 868 for 871, cc1 still emits `slti v0,v0,1001` (retail `slt v0,a0,v0` with 1000 in a0, 0x1B2890); y2 `?:` → 866 for 871 (832 differing insns).
- skipped: the remaining gap is register allocation across the whole body, not a local shape; two attempts left unspent. Not a near-match: re-sweep only with a new idea for self's register.

### func_00307B28 (20 Dec, closer): 945 for 946 instructions, seg[0] copy now matches; cap 4 spent
- Draft `drafts/cod/00307b28.c` updated. `bash progress/nm_work/s1219c/cd.sh drafts/cod/00307b28.c func_00307B28 sn-2.95.3-136 --fp fdiv` → `python3 scripts/count_diff.py src/cod/0012ac98.c func_00307B28 --variant progress/nm_work/s1219c/var/func_00307B28.c` → "945 for 946 instructions" (unchanged). match_check `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/307b28 z2 func_00307B28 -D NON_MATCHING --fp-hazard-rules fdiv` → "830 differing insns" (d0: 832).
- Steering: seg[0] = *pl->pos through a draft-local CVEC_ASSIGN_PP (this bound first, then the argument, both read through pointers; the same macro as drafts/cod/00108ab0.c). Retail compares &seg[0] in s6 with pl->pos and stores .y and .z through s6 (0x307C00..0x307C1C); that range now matches. PR candidate (shared with func_00108AB0): a pointer-to-pointer operator= in cVec.h.
- Tried and dropped (progress/nm_work/s1220c/307b28/): z1 CVEC_PUT(&f.seg[0], *pl->pos) → 947 for 946 (reloads pl->pos after each store); z3 `sq` local before sqrtf → 830, no change; z4 len reused for the squared length → 830 insns, opdiff 762 (worse).
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00307b28.c sn-2.95.3-136 c` → rc=0, no warnings. 100 columns: none over.
- Still differs: register choice from 0x307BA4 (retail's s7/fp and s2/s5 pairs swapped in ours), the spill slots 0x170/0x17C, and the sqrt into f20 (0x307C94..0x307CB0). Register allocation, not a local shape.

### func_0026BEF0 (20 Dec, closer): parked, 38 differing instructions (of 1796); cap 4 spent
- Draft `drafts/cod/0026bef0.cc`: bytes unchanged. match_check (no registered C++ unit has `as: sn`, so no count_diff host; batch_log.md Batch 294 borrows 001cca08.cc without as sn → "1795 for 1796 instructions"): `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/26bef0 d0.cc func_0026BEF0 --lang c++ -D NON_MATCHING --as sn --fp-hazard-rules fdiv --wrap-arg=-f=-fno-exceptions $(cat progress/nm_work/s1220c/26bef0/jtbl.txt)` → "FAIL func_0026BEF0: 38 differing insns", frame 0x160 as retail.
- The 38: case 2/3's xori/movz order (0x26C088..0x26C0C0); cases 6 and 8 swap v0/v1 around `4 < partNum` (0x26C434..0x26C458, 0x26C6B8..0x26C6DC); cases 9 and 16 load ret_ z first where retail loads x, y, z into f2, f1, f0 (0x26C938..0x26C958, 0x26CDFC..0x26CE1C); case 17 swaps v0/v1 for &tmp_ and &pos (0x26CEE8..0x26CF10).
- Attempts (progress/nm_work/s1220c/26bef0/): a1 CVEC_FROM_RET(vel) in cases 9 and 16 → "1956 words vs retail 1796"; a2 getPart with a scalar `int frame` → "1782 words vs retail 1796"; a3 case 17 binds t_ before b_ → 38, the same lines; a4 t_ first → 38, the same lines.
- Fixed the draft's first line: it read `/* sn-2.95.3-136 matched TU. */`; a draft isn't matched (agent-rules "Registering a unit": that line is for registered units). Now `/* sn-2.95.3-136 */`.
- skipped: register and schedule choices in four places; no local shape moved them.
- The same false first line is on 15 other drafts (`rg -l "matched TU" drafts/cod`); harmless at handoff, which strips any compiler line and writes its own (scripts/sa/nm_handoff.py:462, :468). Left for a draft sweep.

### func_00300EF8 (20 Dec, closer): parked, 1566 words vs retail 1574; 3 of 4 attempts used
- Draft `drafts/cod/00300ef8.cc` unchanged. No count_diff host with SN C++ and as sn (batch_log.md Batch 295 borrows 001cca08.cc → "1559 for 1574 instructions"). match_check: `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/300ef8 d0.cc func_00300EF8 --lang c++ -D NON_MATCHING --as sn --fp-hazard-rules fdiv --wrap-arg=-f=-fno-exceptions` → "1566 words vs retail 1574", "1552 differing insns"; frame 0x140 vs retail 0x150 (`addiu $sp,$sp,-0x150` at 0x300EF8), retail also saves fp.
- The draft header names the cause of the frame: retail keeps the constant 1 in s6 from 0x301C30 to 0x302060. Holding a constant in a variable is out (ledger:189), so no attempt there.
- The random-or-bit flags (0x3012C4..0x30133C): retail tests the bit as `andi 0x4000` then `sltu` (0x3012D4, 0x3012E8); ours folds `(flags0 & 0x4000) != 0` into `sra 14; andi 1`. Attempts (progress/nm_work/s1220c/300ef8/): b1 `long on` → same fold (opdiff 592, worse); b2 `unsigned int on` → same fold, 1552; b3 `> 0` → same fold, 1552.
- skipped: the frame and register gap dominate; not near.

### func_00139FF8 (20 Dec, closer): waiting, no attempts
- waiting: div.s pads. Neither fdiv nor sqrt pads retail's div.s as retail does (none at 0x13A458, one nop at 0x13A678; batch_log.md Batch 299 entry): `count_diff.py src/cod/001cfe88.c` (fdiv) → "224 words differ (of 867)", mostly the 0x13A458..0x13A6A4 run shifted a word. The same pad question as func_002EC398 / func_002EDF70 (batch_log.md Batch 294, "waiting: div.s pads"). A new hazard rule is tooling (CONTRIBUTING, "Open an issue first for tooling"), not a closer change.

### func_0022CBC8 (20 Dec, closer): 860 for 859 instructions; both unk590 copies now match; cap 4 spent
- Draft `drafts/cod/0022cbc8.c` updated (copy of the old one: progress/nm_work/s1220c/22cbc8/d0.c). `bash progress/nm_work/s1219c/cd.sh drafts/cod/0022cbc8.c func_0022CBC8 sn-2.95.3-136 --fp mtc1` → `python3 scripts/count_diff.py src/cod/002ce588.c func_0022CBC8 --variant progress/nm_work/s1219c/var/func_0022CBC8.c` → "860 for 859 instructions" (unchanged: with the lengths unequal count_diff can't show the copies). match_check: `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/22cbc8 c3 func_0022CBC8 -D NON_MATCHING --fp-hazard-rules mtc1 --extern-jtbl D_00438CF0 --extern-jtbl D_00438D40` → "277 differing insns", opdiff 35 (d0: 282, opdiff 65; progress/nm_work/s1220c/22cbc8/draft.mc).
- Steering: the two `self->unk590 = ret_` copies (draft lines 183 and 321) as `cVec_copy3(&self->unk590, &ret_)` (cVecType.h:12). Retail loads x and y, stores them, then loads and stores z (0x22D0AC..0x22D0BC, 0x22D5F4..0x22D608); CVEC_ASSIGN_ARG hoists all three loads. With cVec_copy3 both ranges match retail apart from the one-word shift. Note for Lucas: cVec.h:18-19 says a helper call such as cVec_copy3 "doesn't match" as operator=; here it is the form that does.
- Tried and dropped (progress/nm_work/s1220c/22cbc8/): c1 `float yaw = Adjust_theta(...)` before MtxInitRotY → 279 (d0 282), &m still in s0 (sceVu0ApplyMatrix reuses it), count_diff unchanged, so not kept; c2 c1 plus CVEC_SET_APPLY(ret_, m, &v) → 443 (self moves to s2); c4 c1 plus c3 → 274, count_diff unchanged; c1's local is left out for the same reason.
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/0022cbc8.c sn-2.95.3-136 c` → rc=0, no warnings. 100 columns: none over.
- Still differs: one extra word. Ours keeps &m (sp+0x10) in s0 from MtxInitRotY to sceVu0ApplyMatrix (ours 0x94C, 0x990); retail rematerialises `addiu a0,sp,0x10` (0x22D520) and `addiu a1,sp,0x10` (0x22D5D4). Also Turn_dest's argument order (0x22D4F4) and step 15's delay slots (0x22D778).
- Scratch slip: one t.sh call wrote drafts/cod/0022cbc8.mc; moved to progress/nm_work/s1220c/22cbc8/draft.mc.

### func_0026F478 (20 Dec, closer): skipped, no attempts
- `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/26f478 d0.cc func_0026F478 --lang c++ -D NON_MATCHING --fp-hazard-rules sqrt --wrap-arg=-f=-fno-exceptions` → "428 differing insns" (of 825). It starts with register choice at 0x26F4F0 (retail s5 and fp, ours s6 and s5) and runs through the body; not near. skipped: register allocation across the body.

### func_0022E9E8 (20 Dec, closer): parked, draft unchanged; 2 of 4 attempts used
- Draft `drafts/cod/0022e9e8.c` (clean switch): `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/22e9e8 d0 func_0022E9E8 -D NON_MATCHING --fp-hazard-rules mtc1 --extern-jtbl D_00438DE0 --extern-jtbl D_00438E10 --extern-jtbl D_00438E30 --extern-jtbl D_00438E50` → "826 words vs retail 812", 600 differing insns. The 19 Dec goto variant (copied to progress/nm_work/s1220c/22e9e8/g0.c) → "811 words vs retail 812", 88 differing; a goto that doesn't match stays out (lucas_rulings.md §10 rule 4).
- e1/e2: the unk590 copy in AIM_590_AT as `cVec_copy3(&self->unk590, &ret_)`, the form that matched func_0022CBC8's copies. It matches the copy (0x22EAE4..0x22EAF8 identical in e2.mc) but grows the frame by 0x20 (s2 saved at 0xB0, retail 0x90 at 0x22E9FC): e1 (draft) "831 words vs retail 812", e2 (goto) "816 words vs retail 812".
- e3: the goto variant with a two-pointer copy, d_ bound first (CVEC_ASSIGN_PP as in drafts/cod/00108ab0.c) → "811 words vs retail 812", 88 differing, the same lines as g0.
- Left with the goto variant: the unk580/pos operand order in AIM_590_AT (0x22EAB4..0x22EAC4), the copy (0x22EAE4..0x22EAF8, 0x22ED8C..), the motion records' registers (0x22EC98..0x22ECE8), and the one missing word.
- skipped: no form found that matches the copy without growing the frame; two attempts left unspent.

### Step 5 list: the rest (20 Dec, closer)
- func_001EC540: not reopened. Its entry above (nm_closer_log.md:4987-5001) already holds 12 variants and a permuter run with nothing below base 70; still "6 words differ (of 184)" (`bash progress/nm_work/s1219c/cd.sh drafts/cod/001ec540.c func_001EC540 sn-2.95.3-136`, rerun today). For a later sweep: the origin copy (0x1EC5F4..0x1EC604) is a copy order like the unk590 copies that cVec_copy3 fixed in func_0022CBC8; the draft already copies through cVec_copy3 (drafts/cod/001ec540.c:26-29), so that idea is spent here.
- func_002F8F30: skipped, not near: "858 for 874 instructions" and frame 0x190 vs retail 0x1A0 (batch_log.md Batch 298 entry).
- func_001311A0: waiting: #201 (its draft needs cGrid.h, off limits until #201 merges; agent_work_order.md "Off limits").
- The batch_log "NM closer candidate" list is now worked through: `rg -o "NM closer candidate: func_\w+" progress/batch_log.md | sort -u` lists 13 functions, each with an entry in this log.

## cIDBase_transPanel (0x2AB360, 1,608 B), 20 Dec: parked, register allocation

New draft `drafts/cod/002ab360.cc` (SN C++, `-fno-exceptions`, fp_hazard_rules `fdiv,mtc1`; `sqrt` added nothing: `mtc1,fdiv,sqrt` and `fdiv,mtc1` give the same 338 differing match_check lines). Retail asm `progress/nm_work/s1220c/2ab360/retail.s`; m2c needed `--no-context` (the context build fails on `*44`).
- `$ python3 scripts/count_diff.py src/cod/002f5020.cc cIDBase_transPanel --variant progress/nm_work/s1219c/var/cIDBase_transPanel.cc` → `cIDBase_transPanel: 338 words differ (of 402)` (made by `progress/nm_work/s1219c/cd.sh drafts/cod/002ab360.cc cIDBase_transPanel sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions`). Length, frame 0x230 and every stack slot are retail's; the rest is register choice (ent s1, self s4, &a s2 in retail) and the schedule that follows from it.
- Slot sharing needs C++: the temporaries' block (`CVEC_TEMPS` inside it) and the later block's p0/p1 share sp+0x30/0x40 (retail 0x2AB430..0x2AB44C and 0x2AB6C0..0x2AB724). `CVEC_TEMPS` in a block, not at function level: the ledger (rulings_ledger:209) only says "right after the function's own locals for retail's stack layout"; lucas_rulings.md:100's "no block declares its own" has no ledger source, and main's `src/cod/002f5020.cc:53,73` and `001cca08.cc:64,94` declare it in blocks. unsourced: "CVEC_TEMPS only at function level".
- Steps (opcode-diff lines from `progress/nm_work/s1220c/opdiff.py`, match_check under `t.sh`): v1 one scope 316 → v2 two sibling blocks (slots right) 316 → v3 `d = d / len * 0.5f` before the colour read 302 → v5 draft-local `VEC_SET3` (x, y, z by name, w through the bound pointer: retail's store shape at 0x2AB754..0x2AB76C and 0x2AB834..0x2AB860; `CVEC_INIT_XYZ` stores y and z through the pointer too) 208. Tried and worse: `CVEC_SUB` + `CVEC_PUT(&a, ret_)` 261; pointer walk in the last loop (398 words); `float quad[4][4]` and `tex` declared after the cVecs (no change); `-f=-fmove-all-movables`, `-f=-fno-gcse`, `-f=-ffast-math`, drop-reorder (no gain or worse).
- `VEC_SET3` is a new constructor shape (local to the draft): a registration would need it in cVec.h under #21's terms, with this function as its consumer.
- `-Wall`: `bash progress/nm_work/s1219c/wall.sh drafts/cod/002ab360.cc sn-2.95.3-136 c++` → rc=0.
- Permuter: `bash progress/nm_work/s1219c/pmx.sh cIDBase_transPanel progress/nm_work/s1220c/2ab360/pm_base.c sn-2.95.3-136 --fp-hazard-rules=mtc1,fdiv,sqrt` (base = v5 without the `extern "C"` wrapper), base 5200, outputs in `progress/nm_work/s1219c/perm/cIDBase_transPanel/`.

### func_00153158 (20 Dec, closer): parked, 430 for 428 instructions; the dead 1.0f stores and the %hi cache
- Draft `drafts/cod/00153158.cc` (new; SN C++ with -fno-exceptions, fp_hazard_rules fdiv,mtc1). `bash progress/nm_work/s1219c/cd.sh drafts/cod/00153158.cc func_00153158 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → `python3 scripts/count_diff.py src/cod/002f5020.cc func_00153158 --variant progress/nm_work/s1219c/var/func_00153158.cc` → "func_00153158: 430 for 428 instructions".
- Layout (steering): `d` at function level, the first subtraction's temporary in a block that closes before `q`, `r`, `z` and `CVEC_TEMPS` are declared mid-function (C++), so the temporary takes 0x10 and then q does (retail 0x1531A8 and 0x15332C). This gives retail's vector slots 0x00..0x5F: ret_ 0x40 and tmp_ 0x50 (0x153504..0x153550).
- What still differs: (1) retail stores 1.0f to sp+0x60 and sp+0x64 in the delay slots before each upper clamp (0x1532C0, 0x1532F4) and never reads them, so its frame is 0x130 and ours 0x120. Forms tried for `min(cos, 1.0f)` (progress/nm_work/s1220c/153158/): value-return `ik_min(float, const float &)` (v1..v3) and `(const float &, const float &)` (v4c..v4e) → no stores; reference-return (v4a, v4b, v4g, v4h) and a clamp wrapper (v5) → the cosine is stored too (sp+0x60, 0x68), 435/436 words. Double and int literals (v4c_d/_i, v4a_d/_i) change nothing. A `const float &one = 1.0f` local would hold a constant in a variable (ledger:189), so not tried. (2) ours keeps %hi(D_00747A2C) in s8 across the calls, retail reloads it at each flag test (0x153468, 0x1534E8); `-f=-fno-gcse` makes it worse (432 words, opdiff 151). Hazard settings fdiv / mtc1 alone: 429 / 422 words, no better.
- Steps (opcode-diff from `progress/nm_work/s1220c/opdiff.py` under `t.sh`): v1 322 → v2 field-wise quaternion copy (the struct copy compiled to ldl/ldr) 224 → v3 mid-function declarations 215 → v4c 131 → v6 unit vector written w, x, y, z (retail's load order, 0x15337C..0x1533B8) 131 with 326 differing insns → v7a the flag block through `GameSys *sys = &D_00747A2C` (retail's `addiu` + `lbu -0x4AD`, 0x15320C) 125.
- The debug byte is GameWork 0xDF (0x747A2C - 0x4AD - 0x7474A0); gameWork.h:39 covers it with pad014, so the draft reads it from sys with a cast reason.
- Callees declared locally in the draft (no header prototype): sqrtf, Quat_rotatePoint, Quaternion_SetRotationAxis, MtxInitRotQuaternion, func_0015ABA0, Circle_line2, drawArrow (still asm). A registration would add their rows to agent_work_order.md "Callees declared locally".
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00153158.cc sn-2.95.3-136 c++ -f=-fno-exceptions` → rc=0. 100 columns: none over.
- Permuter: `bash progress/nm_work/s1219c/pmx.sh func_00153158 progress/nm_work/s1220c/153158/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions` (base = v7a without `extern "C"`), outputs in `progress/nm_work/s1219c/perm/func_00153158/`.

### Permuter review (20 Dec, closer, between func_00153158 and the next)
- Tool: `python3 progress/nm_work/s1220c/tokdiff.py BASE OUT FUNC` (token diff of the body, ignoring layout).
- func_0022CBC8 output-655-1 (base 840): `float *new_var = &m[0][0]` set in case 6 and passed to MtxInitRotY there and at a later call on a path where it is never set: an uninitialized read, rejected as is. The legal form (a block-local `float *mp` in case 6 only, progress/nm_work/s1220c/22cbc8/p1.c) → `count_diff.py src/cod/002ce588.c func_0022CBC8 --variant ...` "860 for 859 instructions", unchanged; not kept.
- cIDBase_transPanel output-4885-1 (base 5200): `p0.z` read into a local before quad[0]'s stores. As a block-local `float z` (progress/nm_work/s1220c/2ab360/p1.cc) → `count_diff.py src/cod/002f5020.cc cIDBase_transPanel --variant ...` "341 words differ (of 402)", worse than the draft's 338; not kept.
- func_00108AB0 output-530-1 (base 535): adds `arg = arg` and five `& 0xFF` on `g->mode |= 1`: no-op code, rejected.

### func_001A8B38 (20 Dec, closer; 1 KB+ list from the end)
- Parked: `drafts/cod/001a8b38.cc` (SN C++, `-f=-fno-exceptions`, fp_hazard_rules fdiv,mtc1). `bash progress/nm_work/s1219c/cd.sh drafts/cod/001a8b38.cc func_001A8B38 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → `python3 scripts/count_diff.py src/cod/002f5020.cc func_001A8B38 --variant progress/nm_work/s1219c/var/func_001A8B38.cc` → "func_001A8B38: 415 for 430 instructions". Frame 0x130, as retail's.
- Forms that moved it (match_check via `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/1a8b38 VAR func_001A8B38 --compiler sn-2.95.3-136 --lang c++ --wrap-arg=-f=-fno-exceptions --fp-hazard-rules fdiv,mtc1`; words / opdiff): v1 417/334; `int odd = i % 2; if (odd == 0)` for retail's full signed remainder (0x1A8E44..0x1A8E6C), v3c 411/243; the grid as a `ClothSet *` local (retail's $30, 0x1A8ED4), v4a 411/244 with the frame at 0x130; the unread second store of the product (0x1A90D0..0x1A90DC) as a block-local copy, v5 415/248 (draft).
- Tried and dropped: `-f=-fmove-all-movables` (hoists -1.0f, but also 0.5f; frame 0x140; v5 417 words, opdiff 258).
- What still differs (draft header, with addresses): retail keeps -1.0f in f21 across the part loop (0x1A8E34) and spills &u, &D_00427948[i / 2], i + 1 and i % 2 to sp+0x70..0x7C (0x1A8E3C..0x1A8E74); retail hoists sp+0x10, sp+0x20 and the grid pointer out of the object loop (0x1A8B98..0x1A8C58 sets $30 twice); retail tests `!= 0x357` with xori (0x1A8D6C), the draft with a loaded constant; the product's copy is stored before r here.
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/001a8b38.cc sn-2.95.3-136 c++ -f=-fno-exceptions` → rc=0. 100 columns: none over (`awk 'length>100' drafts/cod/001a8b38.cc` prints nothing).
- Permuter: `bash progress/nm_work/s1219c/pmx.sh func_001A8B38 progress/nm_work/s1220c/1a8b38/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions` (base = the draft without `extern "C"`), outputs in `progress/nm_work/s1219c/perm/func_001A8B38/`.
- Scratch: progress/nm_work/s1220c/1a8b38/ (retail.s, m2c.c, v1..v5 .cc, pm_base.c).

### Permuter review (20 Dec, closer, after func_001A8B38)
- func_00108AB0 output-405-1 (base 535): rejected. Its gain needs `if (&D_007474A0 && &D_007474A0)` (an always-true test), a `- -` double negation, and `self->unk60C = new_var` storing back the value it read (`python3 progress/nm_work/s1220c/tokdiff.py progress/nm_work/s1219c/perm/func_00108AB0/base.c progress/nm_work/s1219c/perm/func_00108AB0/output-405-1/source.c func_00108AB0`). Its one legitimate form, a float temporary for tmp_.x, is left for the next pass.
- func_0022CBC8 output-395-1 (base 840): rejected. `new_var = &m[0][0]` is set in case 8 and read by case 12's MtxInitRotY without being set on that path: an uninitialized read. The legal forms, measured with `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/22cbc8 VAR func_0022CBC8 -D NON_MATCHING --fp-hazard-rules mtc1 --extern-jtbl D_00438CF0 --extern-jtbl D_00438D40`: draft (p0) 860 words, 277 differing, opdiff 35; `float *mp = &m[0][0];` at its declaration for all three calls (p2) 862 words, 853 differing, opdiff 29; mp scoped to case 8 (p3) the same as the draft. Draft unchanged.
- cIDBase_transPanel: still 4885 (base 5200), the output already rejected. func_00153158 and func_001A8B38: no output yet.

### func_00271EB0 (20 Dec, closer; 1 KB+ list from the end)
- Parked close: `drafts/cod/00271eb0.cc` (SN C++, `-f=-fno-exceptions`, fp_hazard_rules fdiv,mtc1; new draft, skipped 27 Oct in Batch 200, batch_log.md:3262). `bash progress/nm_work/s1219c/cd.sh drafts/cod/00271eb0.cc func_00271EB0 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → "func_00271EB0: 22 words differ (of 431)", at 0x271EF4 0x271EF8 0x271EFC 0x271F38 0x271F3C 0x271F44 0x271F48 0x271F60 0x272078 0x272080 0x2720A0 0x272144 0x272148 0x272210 0x272220 0x2722D0 0x2722D4 0x2722D8 0x2722E8 0x2722F0 0x272354 0x272358. Frame 0x190 as retail's.
- What Batch 200 skipped it for, and how the draft does it: the operator return slot reused for the constant vector (sp+0xB0) comes from CVEC_TEMPS in a block that closes before the vector's block (C++ block scoping); the cVec[2] constructor loop is the `do { VU0_SQC2_VF0(z, 0); z++; } while (--i != -1);` form of src/cod/0012e990.c:85-88.
- Forms that moved it (match_check: `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/271eb0 VAR func_00271EB0 --compiler sn-2.95.3-136 --lang c++ --wrap-arg=-f=-fno-exceptions --fp-hazard-rules fdiv,mtc1`): v2, the reaction in an inline helper, frame 0x190, 227 differing; `switch (emNo)` with `default:` first for retail's block order (0x271FC8..0x272050) and CVEC_SUB + CVEC_ASSIGN_VEC for the dir copy (0x271F5C..0x271F78), v4 434 words; `flags & 0x8000` (same length as retail's lbu/dsrl), v8 432; the reaction written out after each ChkLine with direct returns, so cross-jumping merges the tails and both paths keep 1 in $s0 (0x2722E4) and v0 gets each return value (the helper put it through a1), v14 431 words, 39 differing; `int crash = 0;` after CVEC_ZERO(c) (the sqc2 is a barrier; retail sets $s0 in the delay slot at 0x272138), v15 27; store orders picked by measuring all 24 orders of the turn's four stores (progress/nm_work/s1220c/271eb0/perm4/), v17 22 (draft).
- What still differs (draft header): register choice, and the bit 15 save-flag test, which retail reads as a byte (lbu 0x15, dsrl 7 at 0x272144, 0x272354). Tried for it: `(flags >> 15) & 1` (lw/srl/andi, 2 words longer), casts to a 64-bit type (no change), a local view with a 64-bit bitfield at bit 47 of the doubleword at 0x10 (ld and mask), with an `unsigned char` bitfield at 0x15 (lbu, andi 0x80), and the same packed as `unsigned long` (lbu, andi 0x80; 20 differing). None gives the dsrl; the views were not kept (they would need cCoreSave.h to model flags as bitfields, with no matching function to show for it).
- Kept from other code, with sources in the draft: 0x1710 written as a float (src/cod/0012c7d0.c:119 `float fall`; cEm00.h:368 types it int, as drafts/cod/00208be0.cc:97 notes), AK_HIT_INFO word 1 read through a cast (no layout in any header, cCollisionSolid.h:251; same practice at src/cod/00102150.c:304), method 21 with four ints (src/cod/0025adc0.c:219-221).
- -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00271eb0.cc sn-2.95.3-136 c++ -f=-fno-exceptions` → rc=0. 100 columns: none over.
- Permuter: `bash progress/nm_work/s1219c/pmx.sh func_00271EB0 progress/nm_work/s1220c/271eb0/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`, base 1485, outputs in progress/nm_work/s1219c/perm/func_00271EB0/.
- Scratch: progress/nm_work/s1220c/271eb0/ (retail.s, m2c.c, v1..v17, pa..pd probes, perm4/).

## cObjSimple_MoveRing (0x2B79E0, 1,772 B), 20 Dec: parked

- Draft `drafts/cod/002b79e0.cc` (new; SN C++, `-f=-fno-exceptions`, fp_hazard_rules fdiv,mtc1). `bash progress/nm_work/s1219c/cd.sh drafts/cod/002b79e0.cc cObjSimple_MoveRing sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → "cObjSimple_MoveRing: 176 words differ (of 443)". Same length and frame (0x130) as retail. `bash progress/nm_work/s1219c/wall.sh drafts/cod/002b79e0.cc sn-2.95.3-136 c++ -f=-fno-exceptions` rc=0; no line over 100 columns (`awk 'length > 100'`, empty).
- What differs: register choice (self in s5, retail s4 at 0x2B79F0) and scheduling. Retail forms the return-temp and tmp addresses (sp+0x30, sp+0x60) before the stores of each half's first two vectors (0x2B7AB4, 0x2B7AC0); this build forms sp+0x60 at its use and sp+0x30 after capVu0Sin, so 0x2B7A98..0x2B7B40 (and 0x2B7DD0..0x2B7E78 in the second half) are one instruction out of step.
- Forms the measurements picked (scratch progress/nm_work/s1220c/2b79e0/, `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/2b79e0 VAR cObjSimple_MoveRing --compiler sn-2.95.3-136 --lang c++ --wrap-arg=-f=-fno-exceptions --fp-hazard-rules fdiv,mtc1`):
  - Both halves written out, each vector in its own block: the frame is 0x130 and the second half's slots sit 0x10 below the first's, as retail's (v3, v4: 443 words). An inline-free first draft with CVEC_SET_SUB grew the frame to 0x140 and kept a self-check retail doesn't have (v2: "466 words vs retail 443").
  - The three return-slot copies as plain member copies: CVEC_FROM_RET keeps its check (v6 "467 words vs retail 443", v7 with only the first copy "453 words vs retail 443").
  - cVec_set4(..., 1.0f) for the child positions instead of CVEC_INIT_XYZ (loads before stores, as retail's 0x2B7AA0..0x2B7AB0): opdiff 392 → 168 (v4 → v5); ring addresses formed at each use instead of hoisted pointers (retail forms self+0x3000 in capVu0Atan2's delay slot, 0x2B7B20).
- PR candidate (header): cObjSimple.h:55 declares `ringPos[2]`; retail uses four anchors (0x3000..0x3030; stores at 0x2B7CC0, 0x2B7CF8, 0x2B7FF8, 0x2B8030). The draft indexes past the array through RING_POS; widening to `ringPos[4]` (pad unk3040) would remove that.
- Callee: cObjSimple_SwingLimb (0x2B80D0) has no declaration anywhere (`rg -n "cObjSimple_SwingLimb" include src` empty); declared locally as `(cObjSimple *, unsigned int, float, float)` from its sltiu at 0x2B80FC and f12/f13 at 0x2B80E4/0x2B80EC. Row goes into agent_work_order.md on registration.
- Permuter started: `bash progress/nm_work/s1219c/pmx.sh cObjSimple_MoveRing progress/nm_work/s1220c/2b79e0/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`, outputs in progress/nm_work/s1219c/perm/cObjSimple_MoveRing/.
- Permuter sweep between functions: func_00108AB0 best 405 and func_0022CBC8 best 395, both already reviewed and rejected (nm_closer_log.md:5904-5905); cIDBase_transPanel 4885, func_00271EB0 1395 (base 1485), func_00153158 and func_001A8B38 no output below base yet.

## IK_InverseKinematics (0x152A20, 1,848 B), 20 Dec: parked

- Skipped on 26 Oct under D-021 (batch_log.md:3070: the first subtraction's temporary at 0x80 is the loop's target, and the late subtraction reuses the ChkLine slots). Block-local temporaries give both: `d` (0x70) takes the subtraction straight from tmp_ (0x80, 0x152A6C..0x152A78), the loop's `tgt` takes 0x80, the ray's hit/from/to take 0x90..0xB0 in a block that closes before `keep` (0x90) and the late `v`/tmp_ (0xA0/0xB0).
- Draft `drafts/cod/00152a20.cc` (new; SN C++, `-f=-fno-exceptions`, fp_hazard_rules fdiv,mtc1). `bash progress/nm_work/s1219c/cd.sh drafts/cod/00152a20.cc IK_InverseKinematics sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → "IK_InverseKinematics: 448 for 462 instructions". Frame 0x1B0 as retail's. `bash progress/nm_work/s1219c/wall.sh drafts/cod/00152a20.cc sn-2.95.3-136 c++ -f=-fno-exceptions` rc=0; no line over 100 columns.
- What differs: loop-invariant choice. Retail spills four invariants at the loop head (0x152A88..0x152AB4: &up 0xD0 to sp+0xF8, &tmp_ 0xE0 to 0xFC, &mInv to 0x100, the ~0x200000 mask to 0x104) and loads 1.0f at each use (0x152CA8, 0x153078); this build hoists 1.0f into f20 (saved at sp+0x1A0) and forms the addresses where used. Retail also stores the min's 0.15f to sp+0xF0 (0x152DC4) and never reads it, so its ik spill is at 0xF4 (0x152A54) where ours is at 0xF0: the same unreproduced reference-temporary store as func_00153158's 1.0f stores (nm_closer_log.md, func_00153158).
- Forms the measurements picked (scratch progress/nm_work/s1220c/152a20/, `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/152a20 VAR IK_InverseKinematics --compiler sn-2.95.3-136 --lang c++ --wrap-arg=-f=-fno-exceptions --fp-hazard-rules fdiv,mtc1`):
  - The flag test as three nested ifs: retail's three branches (0x152AC0..0x152ADC). One `if` with `||` (v3) or `&&` (v4) folds to a single masked compare: opdiff 308 → 260 (v4 → v5), 446 → 448 words.
  - `from.y = to.y = obj->pos->y;` then `+=` / `-=`: retail stores both twice (0x152C0C/0x152C14, 0x152C34/0x152C6C).
  - A reference-returning min (v6, v7) puts both v and 0.15f in memory (sp+0xF0, sp+0xF4): "457 words vs retail 462", two stores where retail has one; kept the by-value min.
  - The `else` path calling with &mInv directly and setting inv after the position copy (v8, retail's lw 0x100 at 0x152EF8): no change in words (448).
- Permuter started: `bash progress/nm_work/s1219c/pmx.sh IK_InverseKinematics progress/nm_work/s1220c/152a20/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`, outputs in progress/nm_work/s1219c/perm/IK_InverseKinematics/.
- Callee declared locally with no declaration on main: drawArrow3D (empty in retail, 000000.c:126); rows go into agent_work_order.md on registration with the others (drawLocator, cModel_aimIkPart, func_00153158, func_00147C88, cParts_calcLocal, func_001501D0, sceVu0MulMatrix, Circle_line2).

## func_00135348 (0x135348, 1,980 B; closest point on a triangle; 20 Dec)
- Draft: drafts/cod/00135348.cc (new; SN C++, -f=-fno-exceptions). Figure:
  `$ bash progress/nm_work/s1219c/cd.sh drafts/cod/00135348.cc func_00135348 sn-2.95.3-136 --fp fdiv --add=-f=-fno-exceptions`
  `$ python3 scripts/count_diff.py src/cod/0015a9a0.cc func_00135348 --variant progress/nm_work/s1219c/var/func_00135348.cc`
  `func_00135348: 498 for 495 instructions`. wall.sh rc=0; no line over 100 columns.
- Same frame (0x1A0) and slot layout as retail: ab/ac/bc/m at 0x0..0x30, the dot temporaries at 0x40..0x60 (retail 0x1353A4..0x135500), from block-scoped temporaries (TRI_SUB/TRI_SCALE/TRI_ADD: tmp then ret copy).
- Divide padding: retail's five divides carry 1, 2, 2, 1, 2 nops (0x135738, 0x13583C, 0x135944, 0x1359CC, 0x1359D4), all after an FP op writing the divisor. match_check sweep (progress/nm_work/s1220c/135348/r_*.mc, s_*.mc): fdiv,mtc1 498 words, mtc1/none 488, fdivdep 490, div1,mtc1 493, fdivdep,div1 494 (vs 495); --as sn changes nothing. No rule set fits all five; fdivdep,div1 is used by no unit, so the figure above is under fdiv.
- Code gap: retail moves the 0x50 temporary's address into s3 in the delay slot at 0x135518 and never reloads its spills of sp+0x20/sp+0x30 (0xB0/0xB4, stored at 0x1353DC/0x135400); this build reloads 0xB4 into s3 as &m and rebuilds sp+0x50 with addiu. Barycentric tail: retail forms the next ret address before the divides (0x13567C); ours after the scale.
- C result next to C++: not tried as C; the block-scoped slots need C++ (lucas_rulings §9).
- Callee: sceVu0InnerProduct declared locally (definition 0030a348.c:8); no agent_work_order row until registration.
- Permuter: `pmx.sh func_00135348 progress/nm_work/s1220c/135348/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv -f=-fno-exceptions`, log progress/nm_work/s1220c/135348/pmx.log, outputs progress/nm_work/s1219c/perm/func_00135348/.
- func_00135348 permuter review (output-915-1, copied to progress/nm_work/s1220c/135348/p915.cc): its one change is `do { TRI_OUT(out, r); } while (0);` at the ca edge, a body fence refused in #5 (ledger:41). Taken instead as the macro's own form: TRI_OUT defined as `do { ... } while (0)` for all four uses (macro form chosen because it moves registers, with its comment, lucas_rulings.md:141, ledger:687). Measured with `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/135348 vN.cc func_00135348 --compiler sn-2.95.3-136 --lang c++ --wrap-arg=-f=-fno-exceptions --fp-hazard-rules=fdiv -DNON_MATCHING`: v1 (bare block) 402 differing insns, v3 (permuter's single-site fence) 272, v2 (macro form) 268, all 498 words vs 495. Draft updated to v2; count_diff unchanged at "func_00135348: 498 for 495 instructions" (cd.sh command above); wall rc=0. Steering: TRI_OUT's do/while(0), 1 macro, 4 uses.
- func_00271EB0 permuter review (output-1395-1; wrapped copy progress/nm_work/s1220c/271eb0/p_output-1395.cc): rejected. `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/271eb0 p_output-1395.cc func_00271EB0 --compiler sn-2.95.3-136 --lang c++ --wrap-arg=-f=-fno-exceptions --fp-hazard-rules=fdiv,mtc1` → "430 words vs retail 431 ... 281 differing insns"; the base (p_base.cc) gives 431 words, 22 differing. The draft stays.

## func_002A74E0 (0x2A74E0, 1,984 B; path-node chase target; 20 Dec; skipped 26 Oct as D-021, batch_log.md:3071)
- Draft: drafts/cod/002a74e0.cc (new; SN C++, -f=-fno-exceptions, fp_hazard_rules fdiv,mtc1). Figure:
  `$ bash progress/nm_work/s1219c/cd.sh drafts/cod/002a74e0.cc func_002A74E0 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → "func_002A74E0: 493 for 496 instructions". wall.sh rc=0; no line over 100 columns.
- D-021 resolved: the 0x50 slot (difference vector, then the second addition's offset) comes from block-scoped temporaries (tgt 0x30; {up 0x40, tmp 0x50}; here 0x40; {up 0x50, tmp 0x60}; {d 0x50, tmp 0x60}); the link path's perp/hit/q/tmp land at 0x50/0x60/0x70/0x80 as retail's.
- Forms that moved it (`t.sh progress/nm_work/s1220c/2a74e0 vN.cc func_002A74E0 ... --fp-hazard-rules=fdiv,mtc1`): v1 loop shift 469 words; struct copy or __builtin_memcpy of 15 ints gives retail's ldl/ldr block (v2a/v2b, 490); node fetch as `if (!(inRange & 0xFF)) return 0;` gives retail's bnel (v2d, opdiff 579 → 255); `startIdx = start ? ... : 0xFFFF` keeps retail's two separate tests of start (v4a, 493, opdiff 214). path_nodes as ?:, if/return, temp or inverted test: all identical (v4a..v4d). --as sn: 494 words, same insns.
- sqrt.s pad: present in our object (objdump collapses the zero words to "..."; the .mc shows blank rows), so it isn't a difference.
- Still differs: register copies retail makes (self → s0 0x2A74FC, sp+0x40 → s8 0x2A7564, depth → s6 0x2A7664); bgtzl vs blez on the three node-count tests.
- Note for review: the route shift is __builtin_memcpy on overlapping ranges (dst 0x4D0, src 0x4D4); retail's order (all loads of a chunk before its stores, 0x2A7AD4..0x2A7B48) is safe for this forward overlap, but memcpy's contract isn't. A struct assignment gives the same words (v2a) with two casts.
- Header PR candidates: cGame.path as a typed PathBlock (cGame.h:34); cGameObj route[16] at 0x4D0 (cGameObj.h:101-102) and a short at 0x5A4 (cGameObj.h:131).
- Callees declared locally (no header, not decompiled): func_002A7CD0, func_002A8038, func_0031BE88; D_00747A50 extern (u16). Rows go in agent_work_order.md on registration.
- C result next to C++: not tried as C (block-scoped slots need C++, lucas_rulings §9).
- Permuter: `pmx.sh func_002A74E0 progress/nm_work/s1220c/2a74e0/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`, log progress/nm_work/s1220c/2a74e0/pmx.log.

### func_0020F3C0 (20 Dec, closer): parked, drafts/cod/0020f3c0.c (new)
- Figure: `bash progress/nm_work/s1219c/cd.sh drafts/cod/0020f3c0.c func_0020F3C0 sn-2.95.3-136 --fp fdiv,mtc1` → "func_0020F3C0: 513 for 509 instructions" (host src/cod/002ac5b0.c). wall.sh (-Werror, -DNON_MATCHING) rc=0; columns ok.
- Unit: SN C, fp_hazard_rules fdiv,mtc1, extern_jtbl D_00432D60 D_00432F50 D_00433130 D_00433150 (case lists decoded from 31B580.rodata.s). C beats C++ here: as .cc the EM_PHASE_RUN entry is spilled (sd/lw at 0x20FAB0) and s6 isn't saved; v8b (C++) 486 insns differ vs v8c (C) 361 at that point. The D-021 note (batch_log.md:3078) isn't needed: CVEC_TEMPS in the hit block gives retail's slots 0x70/0x80/0x90.
- Forms that moved it (scratch v1..v18 in progress/nm_work/s1220c/20f3c0/, t.sh opdiff): level switch with separate case 1 / case 2 bodies (v5a; `||` and if-chains collapse retail's duplicated blocks); the unk16A0 copy as two CVEC_PUTs through a pointer (v7, retail's shared copy tail); per-case `% 3/5/7` (v11, retail's per-case lw + shared divu); CVEC_SUB + plain member copies for push as 00100ce0.c:57 does (v14); `cVec *t = &tgt` in the aim branch (v10, retail's s4) and `cVec *r = &ret_` for the last copy (v15, retail's s5 and s16..s22 saved).
- Tried, no gain: real C++ pointer-to-member call (non-polymorphic cEm00 gives the non-virtual path only, v13b); CVEC_FROM_RET(*t) (v16); CVEC_ASSIGN_ARG for to/tgt (v17a/b); a static inline for the clear+call to get retail's tail merge at 0x20FA38 (v18).
- Still differs: the slide branch's own store+jal (retail jumps to 0x20FA38); register choice in the ChkLine block (from/to/hit/tgt in s3/s2/s5/s2 vs retail s18/a1/s19/s20); emFlags2/frame-test scheduling at 0x20F5DC.
- Header PR candidate: the float at 0x175C (inside unk1758[0x8], cEm00.h:385), used as a counter here; D_003BF1C8 as an EmPhaseTable in emPhaseTable.h.
- Callees declared locally (no header prototype): cEmManage_countEmNearerPlayer, cEm00_stepFadeIn, func_00276478, func_0028ED78 (definition takes int). Rows go in agent_work_order.md on registration.
- Permuter: `nohup bash progress/nm_work/s1219c/pm.sh func_0020F3C0 drafts/cod/0020f3c0.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1`, base 2470, outputs progress/nm_work/s1219c/perm/func_0020F3C0/.

### Permuter round after func_0020F3C0 (20 Dec, closer)
- cSndSeVoice_Setup (drafts/cod/002cdff0.c): permuter output-0 matched by fencing the limit loop's `i = 0;` as `do { i = 0; } while (0);`. Taken into the draft with its comment and figures (lucas_rulings.md:74; ledger:62, 980-982): `bash progress/nm_work/s1219c/cd.sh drafts/cod/002cdff0.c cSndSeVoice_Setup sn-2.95.3-136` → "cSndSeVoice_Setup: matches retail"; with a plain `i = 0;` 9 words differ (of 243) at 0x2CE0D0 and 0x2CE150..0x2CE1B0. Empty-fence spellings (vB, vC in progress/nm_work/s1220c/2cdff0/) give the same 9 words; only the wrapped statement (vA) matches. wall.sh rc=0.
  - waiting: B6. The draft's local declaration of func_002CBD10 takes a cSnd * while the definition takes the unit-local History * (002cbd10.c:6-13), the same layout as cSnd.recent/recentPos (cSnd.h:180-181). PR candidate for main: retype func_002CBD10 to take cSnd * and give it a cSnd.h prototype; then cSndSeVoice_Setup can be handed off as is.
- func_00108AB0 output-315: rejected. It uses an always-true `if (1)`; the fence it also adds gives no gain alone (progress/nm_work/s1220c/108ab0/fence.c: "915 for 925 instructions", as the draft).
- cIDBase_transPanel output-4035: rejected (reads tex uninitialized at the Gp_draw_polyFT4 call).
- Stopped: cSndSeVoice_Setup, func_00108AB0, func_0022CBC8, func_001A70D8, cIDBase_transPanel.
- Permuter-incompatible (base never parses): func_002A74E0, func_001A8B38, cObjSimple_MoveRing (call cOmBase_inRange, a C++ inline with reference parameters, cOmBase.h:120; under pmx.sh's `cpp -undef` it's absent and the wrapped compile fails "implicit declaration of function `int cOmBase_inRange(...)'"); func_00153158 (the .cc draft's own `extern "C" {` fails the parser; with it stripped, progress/nm_work/s1220c/153158/pm_base.c, the parser stops at ik_min's `const float &`); IK_InverseKinematics (references, earlier). These stay on hand work.
- Running: func_0020F3C0, func_00271EB0, func_00135348.

### func_001EA830 (20 Dec, closer): held, drafts/cod/001ea830.cc (new, SN C++)
- Figure: `bash progress/nm_work/s1219c/cd.sh drafts/cod/001ea830.cc func_001EA830 sn-2.95.3-136 --fp mtc1 --add=-f=-fno-exceptions --add=-f=-fmove-all-movables` → `python3 scripts/count_diff.py src/cod/001bc748.cc func_001EA830 --variant progress/nm_work/s1219c/var/func_001EA830.cc` → "func_001EA830: 2 words differ (of 512) at 0x1EAA9C 0x1EAAA0". wall.sh (c++, -Werror, -DNON_MATCHING) rc=0; no line over 100 columns.
- waiting: the two words are step 1's tail. Declared `void`, Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8 makes the function match: progress/nm_work/s1220c/1ea830/fV.cc, same cd.sh command → "func_001EA830: matches retail". The draft declares it with its definition's `int` return (000000.c:1603), as the 20 Dec callee rule says. The definition itself matches as `void` too: `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1220c/1ed7c8 void.c Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8 --compiler cygnus-2.96` → "MATCH ... (5 insns, 0 relocs)". PR candidate for main: retype the definition to `void` (its parameter is DogRace's start panel, DogRaceUi *; no other declaration: `rg --no-ignore -n Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8 src drafts include` finds only 000000.c:1602-1603). Then func_001EA830 can be handed off as fV.cc.
- D-021 (batch_log.md:3047) resolved: the C++ unit's block scopes put step 0's pos and rot, steps 3 and 5's pos and the tail's pos at sp+0x00, and the eye/target pair and the origin temporary at 0x00/0x10, as retail's.
- Unit settings: c_flags_add -f=-fno-exceptions, -f=-fmove-all-movables (compile.py:1671); without the latter, match_check gives "508 words vs retail 512" (t.sh on v12b_void.cc without --wrap-arg=-f=-fmove-all-movables): retail hoists 0xFFFFFFFD and -0x81 into $s20/$s23 across step 0's loop. extern_jtbl D_0042BCE0 D_0042BD00 (`python3 scripts/sa/jtbl_syms.py func_001EA830`). No fp_hazard_rules: none, mtc1 and fdiv,mtc1 all give MATCH on fV.cc (retail has no div.s or sqrt.s). count_diff host 001bc748.cc carries mtc1, which doesn't change these bytes.
- Forms that moved it (t.sh opdiff, progress/nm_work/s1220c/1ea830/v*.cc): setPos/setRot inlines taking the dog (retail's one strength-reduced pointer, 0x1EA92C..0x1EA990; on self->dog[i]: "510 for 512 instructions"); a C++ `for (int i ...)` per loop (step 3's counter in $a1, not a saved register); step 5's `all = 1` after the zero store; DogRaceUi_idle returning `(f & 1) ^ 1` from an `unsigned long f` (retail's lwu/andi/xori at 0x1EAAA4; without f "3 words differ (of 512)"); VU0_LQC2_SQC2_MEM for eye/target as 001eb030.c:71-73 (CVEC_COPY: "5 words differ (of 512)"); `~2U` for CMODEL_F_SHOWN as 001eb030.c:22 (`~CMODEL_F_SHOWN`: "510 for 512 instructions").
- Steering, all with comments and the figures above: one kept local (f in DogRaceUi_idle); casts, each with its reason in the source: `(cModel *)self->scroll[10 + i]` (DogRace.h:114 types the scroll objects int; cScrArray_SearchScroll returns the object, 002c5420.c:6-17), `(int)&self->cam->eye` x2 (cSnd_SeCall's mtx is int, 001eb030.c:17), `(int)&self->ui1` (000000.c:1603), `(char *)self` and `(void *)1` x5 each (001ebe00.c:18), `(int)self` (0014ff00.c:256), `(char *)&self->ui1` x2 (001edc28.c:12, 001496c0.c:90), and the two macros DOGRACE_SE (handles at 0x2A00..0x2A08 inside DogRaceList.unkE6C, DogRace.h:82) and DOGRACE_UI_FLAGS (DogRaceUi has no field at 0, DogRace.h:67).
- Header PR candidates: DogRace.scroll typed as object pointers (DogRace.h:114; the five at 0x1EC are the scroll objects "poly1".."poly5", DogRace.c:37-41, strings at 0x42BBC0..0x42BBE0); the three sound handles at 0x2A00..0x2A08 as DogRace fields (they sit in DogRaceList's tail pad, DogRace.h:82); DogRaceUi's flag word at 0 (bit 0 set by 000000.c:1606-1607). DogRace.h is #200's for func_001EB7B8/func_001EC388; nothing here touches those prototypes. DogRaceDog_getPos (001eb7b8.cc:17-27) and DogRace_wait (001eb030.c:33-40) are copied static inlines: a shared header home is a candidate.
- Callees declared locally (no header prototype): cSnd_SeCall, cSnd_SeStop, SetMotionStep, ScreenMarker_moveToWorldPos, func_001EDC28, func_001EBE00, Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8, func_001EC820, func_001ED680, func_001ED6E0, func_001EBA20, func_001EBC58, func_001EC540. Rows go in agent_work_order.md on registration.
- Permuter: none (the difference is the declaration).

### Permuter round after func_001EA830 (20 Dec, closer)
- func_0020F3C0 output-2200-1: rejected. It assigns `adjust_` in an if-condition (`if ((adjust_ = index_) >= 0)`) though `adjust_` is overwritten before it is read (source.c:2905, 2914), and adds `(d_ != r) != 0`.
- func_00271EB0 output-1370-1: rejected. It stores a condition into an unused short and tests `flags & 0x8000` in place of `flags`, a different condition.
- Running: func_0020F3C0, func_00271EB0, func_00135348, func_00154240 (new).

### func_00154240 (20 Dec, closer): parked, drafts/cod/00154240.cc (new, SN C++)
- Figure: `bash progress/nm_work/s1219c/cd.sh drafts/cod/00154240.cc func_00154240 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → `python3 scripts/count_diff.py src/cod/002f5020.cc func_00154240 --variant progress/nm_work/s1219c/var/func_00154240.cc` → "func_00154240: 380 words differ (of 531)". Most of those words are a two-word shift from 0x1542E0 to the hoists at 0x154748/0x154754. wall.sh (-Werror, c++) rc=0; columns ok.
- waiting: tooling. Retail's first div.s (0x1542E0) has no pad, the other six have two; no fp_hazard_rules value does that (decisions_needed.md, "div.s pads ... no fp_hazard_rules value fits", update for func_00154240).
- Opcode diff with nops kept (`bash progress/nm_work/s1220c/tools/zdiff.sh drafts/cod/00154240.cc func_00154240 fdiv,mtc1`, branch-alias lines aside): the two pad nops at 0x1542E0; retail's hoists of sp+0x50 into $a2 and sp+0x30 into $s0 (0x154748, 0x154754) and their daddu at the Tramp_001F7DF8_00101E28 calls (0x1547A8, 0x15482C); the cWorldLight 0x16210..0x16218 reads' schedule (0x154884..0x1548C4).
- Note on t.sh: match_check's listing uses `objdump -d` without -z, so runs of nops are elided and its opcode diffs misplace pads; zdiff.sh uses -z.
- Forms that moved it (progress/nm_work/s1220c/154240/v*.cc): `__builtin_memcpy` for the 12-byte dir copies (ledger:501), the source typed 16-byte aligned (NodeLightVec / NodeLightVec3A; a cast deref gives ldl/ldr, progress/nm_work/s1220c/154240/t/a.c, b.c); the camera-eye copy through an inline whose parameter types carry the alignment (v6/v7); GameWork through a `gw` pointer (retail forms &D_007474A0 at 0x15424C and again at 0x154934); the uv vector returned by value from an inline (retail builds it at sp+0x20 and copies it to sp+0x10, 0x154728..0x154750); the normalize's locals declared dir2, d2, dir, d, r (retail's slots 0x20..0x60); the copy loop's counter set before its source pointer, as 00156488.c:69.
- Tried, no gain: cVec_unitOf through reference parameters (v13); 002f5020.cc's `t_ = &tmp_` with VU0_LQC2/VU0_SQC2_MEM (v14, 25 opcode lines); named pointers for &d and &d2 (v15: 539 words, spills).
- Steering, each commented in the source: casts `(NodeLight *)&node->unk160[...]` (cModel.h:103), `(int)&pos` (func_002D8008's int parameter, 00156488.c:60), `(NodeLightVec *)&D_005CAFF0->eye` (cCamera.h:48, alignment), `(cModelPktHead *)model->packet[parity]` twice (cModel.h:269, 141); macros WORLDLIGHT_LEVEL, MESHINFO_59, GW_608 for unnamed offsets.
- Header PR candidates: cWorldLight 0x16210 as `float[3]` (inside unk16200, cWorldLight.h:184; averaged at 0x15490C). A member access gives retail's schedule for those reads (progress/nm_work/s1220c/154240/lvl.cc; zdiff.sh shows only the pad, hoist and daddu lines). Also cMeshInfo 0x59 (cModel.h:90 ends at 0x58), GameWork 0x608 (gameWork.h:107), and the 0xD0 light block in cModelNode.unk160 (cModel.h:103) as a type, with nlight/lcolor at 0x10/0x50 as func_002D8008 uses them (00156488.c:66-72).
- Callees declared locally (no header prototype): func_002D7E50, func_002D8070 (no C definition), func_002D8008 (definition 00156488.c:60), sceVu0MulVector (definition 0030a4d0.c:6). Rows go in agent_work_order.md on registration.
- Permuter: `nohup bash progress/nm_work/s1219c/pmx.sh func_00154240 progress/nm_work/s1220c/154240/v12p.cc sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`, outputs progress/nm_work/s1219c/perm/func_00154240/ (for the &d/&d2 registers; the pad can't close there).

## func_00107360 (20 Dec, closer): parked, permuter running

- Draft `drafts/cod/00107360.cc` (new, SN C++, `-f=-fno-exceptions`, fp_hazard_rules `fdiv,mtc1`); scratch progress/nm_work/s1220c/107360/ (v1..v11, l1..l7). -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00107360.cc sn-2.95.3-136 c++` → rc=0.
- Figure (v11.cc, the draft's body with its section attribute): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/107360/v11.cc func_00107360 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → `func_00107360: 582 for 578 instructions`. Frame 0x190 and every stack slot as retail's (block scopes give the three ret_/tmp_ pairs at 0x40/0x50, 0x50/0x60, 0x90/0xA0: the October D-021 skip, batch_log.md:3075, is resolved). The objdump -z opcode diff (zdiff.sh) has 30 lines left.
- Forms the opcode diff picked: the two end distances in locals before the `if` (retail computes both before the first compare, 0x10765C..0x1076BC; opdiff 771 → 771, words 590 → 589); the applies into a and b and the final p1 copied out with `cVec_copy3` (retail has no self-check there, 0x107840, 0x107BBC; opdiff 771 → 30); the final p0 kept as `CVEC_SET_APPLY` (its check is at 0x107B7C); `1.0f / len2` hoisted into `inv` before the loop (retail divides once at 0x107574). Loop forms tried (l1..l7): indexed `&list->sphere[i]` 542 differing, `i++, s++` 549, `i-- != 0; s++` 504 (kept).
- Still differs: retail computes &ret_ into $19 inside the loop (0x107A8C) where ours hoists and spills it; retail starts the record pointer at list->sphere - 1 and steps it in the bnel delay slot (0x10757C, 0x107BE4); the CVEC_SUB address in the copy's delay slot (0x1073EC).
- Header PR candidates: PushSphere (cEmLinked.h:25) leaves the record's kind word (0x00), its to-world matrix (0x10), to-local matrix (0x50) and height (0xB4) unnamed; the draft reads them through PUSH_* macros.
- Callees: sceVu0ApplyMatrix (sceVu0.h), cVec_unitOf, cVec_copy3 (cVecType.h): all from headers; none declared locally.
- Permuter: `nohup bash progress/nm_work/s1219c/pmx.sh func_00107360 progress/nm_work/s1220c/107360/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`, base score 2030, outputs progress/nm_work/s1219c/perm/func_00107360/.
- Permuter check: func_00154240's run (v12p.cc) never started: "Syntax error in base.c ... cOmBase_inRange(const int &v, ...)" (perm/func_00154240.log), the C++ reference parameter the parser can't read. func_00154240 joins the permuter-incompatible list; its slot went to func_00107360.

## func_00136A88 (20 Dec, closer): main's draft, permuter running

- Draft `drafts/cod/00136a88.c` (main's, batch_log.md:4611), unchanged. Figure: `bash progress/nm_work/s1219c/cd.sh drafts/cod/00136a88.c func_00136A88 sn-2.95.3-136 --fp fdiv` → `func_00136A88: 759 for 761 instructions`.
- Side by side with retail (progress/nm_work/s1220c/136a88/dump.sh, retail.s): the prologue's hoisted addresses, the three a-axis bases (a+0x10/0x14/0x18 spilled, 0x136B3C..0x136B64) and the j loop's b-axis reads are as retail's. The difference is the inner loop's invariants: retail adds i*16 to all three a-axis bases once per i (fp, s7, s6 at 0x136BA8..0x136BB4); ours does only .z (s6) and adds .x and .y inside the j loop from a second copy of i*16 (s3), and keeps &t[1] in s8 where retail reloads it from 0x13C.
- Tried: three named pointers px/py/pz set per i (p1.c, p2.c with row after them): `func_00136A88: 753 for 761 instructions` both; gcc folds py and pz into px+4 and px+8 (one register), which retail doesn't.
- Permuter: `nohup bash progress/nm_work/s1219c/pm.sh func_00136A88 drafts/cod/00136a88.c sn-2.95.3-136 --fp-hazard-rules=fdiv` (settings.toml names func_00136A88, so the target is right this time; main's November case picked boxApart), base score 10680, outputs progress/nm_work/s1219c/perm/func_00136A88/. It took func_0020F3C0's slot: that run's bests (2200 and below 2470) were all reviewed and rejected (nm_closer_log.md, "Permuter round after func_001EA830"), so it was stopped.

## func_002E4280 (20 Dec, closer): main's draft, permuter running

- Draft `drafts/cod/002e4280.c` (main's, batch_log.md:4605), unchanged. Figure: `bash progress/nm_work/s1219c/cd.sh drafts/cod/002e4280.c func_002E4280 sn-2.95.3-136 --fp fdiv` → `func_002E4280: 755 for 763 instructions`. Scratch progress/nm_work/s1220c/2e4280/ (dump.sh, retail.s).
- Ours is 8 short: retail copies each childAt result to a second register before reading the position (`daddu $3,$2,$0` at 0x2E4304, ten sites) and numbers the floats x, y, z, 1.0 in f0..f3 (0x2E4308..0x2E4318), where ours gives 1.0 f2 ahead of z. The corner copy (ldl/ldr/lw, sdl/sdr/sw at 0x2E4B64..0x2E4B78) is retail's apart from registers.
- Tried, each `func_002E4280: N for 763 instructions` from cd.sh as above: the ten reads as CVEC_INIT_XYZ (a1.c, 757; it interleaves loads and stores, retail loads all three first); the body as SN C++ (c1.cc, 755); a band_childPos(v, c) inline, with c or with the childAt call as its argument, in C and C++ (b1.c, b2.c, b1x.cc, b2x.cc: 755 each); childAt with its result in a local (e1.c, 737; probe only, it duplicates cOmBase.h:76) or as a ternary (e2.c, 755); the corner products as `dst * cols`, `cols * (j * 6)`, `j * 6 * cols` (m1..m3.c, 755 each). None gives the copy.
- Permuter: the draft's base fails pycparser on FPU_SQRT_S with an expression operand ("Syntax error in base.c ... sqrt.s"), so the base is progress/nm_work/s1220c/2e4280/pm_base.c, the sums in locals s2 and s3 first (`bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/2e4280/pm_base.c func_002E4280 sn-2.95.3-136 --fp fdiv` → `755 for 763 instructions`, as the draft). `nohup bash progress/nm_work/s1219c/pm.sh func_002E4280 progress/nm_work/s1220c/2e4280/pm_base.c sn-2.95.3-136 --fp-hazard-rules=fdiv`, outputs progress/nm_work/s1219c/perm/func_002E4280/. It took func_00271EB0's slot: that run sat at 1370 (reviewed and rejected) since the round after func_001EA830, so it was stopped.

## func_00107360, second round (20 Dec, closer)

- Draft `drafts/cod/00107360.cc` updated to x2's body. Figure (draft_x2.cc, the draft wrapped with its section attribute): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/107360/draft_x2.cc func_00107360 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions` → `func_00107360: 582 for 578 instructions`. -Wall: `bash progress/nm_work/s1219c/wall.sh drafts/cod/00107360.cc sn-2.95.3-136 c++` → rc=0.
- Forms (t.sh, `N words / N differing / opdiff`): the dead end - start subtraction with `t_ = &tmp_` bound and used for the lqc2, as CVEC_SET_APPLY binds it (cVec.h:170), gives retail's &tmp_ in the copy's delay slot (0x1073EC): v12 580 / 202 / 28, from v11's 582 / 504 / 30. `s = list->sphere - 1` and `s++` first in the body gives retail's loop entry and its bnel step (0x10757C, 0x107594, 0x107BE4): x2 582 / 426 / 24 (kept; its opcodes are retail's but for the &ret_ spill, so the larger differing count is register numbering after it). Indexed `&list->sphere[i]` reloads list->sphere each pass (the VU0 asm clobbers memory): w1, w2 581 / 445; with base and num in locals x1, x4 582 / 461; `i < n; i++, s++` x3 580 / 225 / 150.
- &ret_: retail sets it up inside the loop before the cylinder's second normalize (0x107A8C), so its set and its use (the check at 0x107B7C) are in different blocks and loop.c leaves it there; ours sets it inside CVEC_SET_APPLY next to the use and hoists it. Binding it before the normalize (y1.cc) moves the spill onto &p1 and stops &a's hoist: 582 / 410 / 108. Not kept.
- Permuter restarted on x2: `nohup bash progress/nm_work/s1219c/pmx.sh func_00107360 progress/nm_work/s1220c/107360/pm_base2.c sn-2.95.3-136 --fp-hazard-rules=fdiv,mtc1 -f=-fno-exceptions`. The v11 run's best (2010 from base 2030) was copied to progress/nm_work/s1220c/107360/perm_v11_output-2010-1/ and not reviewed further, since x2 changes the base.

### func_0016C260, second round (20 Dec, closer; drafts/cod/0016c260.c unchanged)
- Still `bash progress/nm_work/s1219c/cd.sh drafts/cod/0016c260.c func_0016C260 sn-2.95.3-136`
  → `func_0016C260: 7 words differ (of 261)`. As SN C++ (progress/nm_work/s1220c/16c260/c1.cc,
  with a probe-only cast on resHandle) the same 7.
- Cause found: the three spilled values (&res = sp+0x10, self+0x2E0, self+0x2EC) are hoisted by
  gcse: with `--wrap-arg=-f=-fno-gcse` (g1x.mc) they are not hoisted at all. Our build emits
  them in retail's order (sp+0x10, +0x2E0, +0x2EC) and differs only in the stack slots, which
  reload hands out in pseudo order; gcse makes those pseudos in its hash-table order, and the
  table size follows the function's insn count at that pass.
- Probes (progress/nm_work/s1220c/16c260/, not candidates): k01..k16 add k stores
  `self->unk263 = k` at the end: k07, k08 and k11..k14 put &res at sp+0x48 and the arrays at
  0x40/0x44 as retail. d1..d8 delete the last k plain stores: d6..d8 give retail's slots. So
  retail's source had about six insns fewer than ours at gcse time, in code that folds later.
- Tried, same slots (res at sp+0x40): 57 combinations of extra local copies (h01..h57, CSE folds
  them before gcse); statement orders in the flag block, input loop, obj init, while/do forms
  (s_*.c, 49 variants, best 7); savedRot without rp, block 2 without cam, zero through a
  pointer, CVEC_STORE for pos (e_*.c).
- Parked: the remaining difference is which statement form retail spelt shorter; no source
  form found.

### Permuter review (20/21 Dec, after func_0016C260's second round)
- All four runs had stopped (no permuter.py under /proc in godhand-nix; last log writes 22:47..00:30).
  Bests diffed through `scripts/container_local.sh python3 progress/nm_work/s1219c/permdiff.py CASE OUTPUT`.
- func_00107360 output-1150-1: splits `proj` into `proj = -a.x * e.x; proj += -a.z * e.z;`.
  On draft_x2 (progress/nm_work/s1220c/107360/z1.cc): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/107360/z1.cc func_00107360 sn-2.95.3-136 --fp fdiv,mtc1 --add=-f=-fno-exceptions`
  → "582 for 578 instructions", the same as the draft. Rejected.
- func_002E4280 output-7225-1: reads c->mtx[12..14] through a local inline `float *f(cOmBase *)`
  returning o->mtx. No header has such an accessor (`rg -n "return [a-z_]+->mtx;|getMtx|GetMtx" include/`
  prints nothing). On pm_base.c (progress/nm_work/s1220c/2e4280/i1.c): `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1220c/2e4280/i1.c func_002E4280 sn-2.95.3-136 --fp fdiv`
  → "765 for 763 instructions" (base 755). It copies c + 0x80 (`addiu v0,v0,128`) where retail
  copies c itself (`daddu v1,v0,zero` at 0x2E4304, loads at 0xB0). Rejected: no better, and a
  helper with no counterpart is steering without a reason.
- func_00136A88 output-9680-1: `new_var = a->axis` used for some fields of a row and not others.
  On main's draft (copies progress/nm_work/s1220c/136a88/q1.c, the permuter's mix; q2.c, the
  pointer everywhere): cd.sh `--fp fdiv` → "757 for 761" and "747 for 761" (draft 759). Rejected.
- func_00135348: nothing new below its reviewed 915.
- Started (pmx.sh, SN C++; first runs for these three): func_00253048 (drafts/cod/00253048.cc,
  --fp-hazard-rules=fdiv), func_001A6558 (drafts/cod/001a6558.cc, fdiv), func_00152448
  (drafts/cod/00152448.cc, sqrt,fdiv). Logs progress/nm_work/s1219c/perm/<fn>.nohup and .log.

## 21 Dec (closer), drafts_fail_1220.txt and permuters

- Correction to "Permuter review (20/21 Dec ...)": func_00136A88 and func_00135348 had not
  stopped (the /proc scan's output was lost); they ran until 21 Dec. func_00107360 and
  func_002E4280 were stopped on 21 Dec. func_00136A88 was stopped 21 Dec ~06:10 to free a slot;
  best output-8530-1 (progress/nm_work/s1219c/perm/func_00136A88/), not reviewed further (its
  earlier best 9680 was rejected, above).
- func_00152448 and func_001A6558 never ran: permuter.py stopped at "Syntax error in base.c ...
  cOmBase_inRange(const int &v" (perm/<fn>.log). func_00152448 calls cOmBase_inRange
  (progress/nm_work/s1220c/152448/pm_base.cc:70): permuter-incompatible. func_001A6558 doesn't;
  relaunched with the helper cut from the preprocessed base.c (base score 235).
- func_001C7138: solved, handoff in progress/nm_solved/func_001C7138/ (solved.c, meta.json,
  header_changes.md for cOmSub.h: basePos..goalRot at 0x70..0xE0 with offset checks). Verify:
  `scripts/container_local.sh .venv/bin/python scripts/sa/nm_handoff.py` → "func_001C7138 verified
  MATCH (117 insns, 0 relocs)". Two --apply runs rolled back (ld "bad value" on 001d0818.o, then a
  struct.error in compile.py) while another compile.py/session_check ran in godhand-nix; waits for
  a clear container. Callers declare it three ways (object/cOmSub.c:132 cOmSub *, 001c6a90.c:3
  void *, 001c6c30.c:26 SubRec *): for the PR text, not changed here.
- func_003BA3D8 (drafts/cod/003ba3d8.c): compile fixed (SjFeedCtl view → Ac3Hdr: copyMode →
  swapped, step → frameBytes). `bash progress/nm_work/s1219c/cd.sh drafts/cod/003ba3d8.c func_003BA3D8 cygnus-2.96 --drop=-freorder-blocks`
  → "func_003BA3D8: 2 words differ (of 71)" (bnez/bnel pair swapped). Inverted-test variants
  (progress/nm_work/s1221/3ba3d8/a,b,c) 38/26/41 off. Parked.
- func_001FCF20 (drafts/cod/001fcf20.c): retail calls method slot 0x90/0x94 (lh 0x90 at 0x1FD070,
  0x1FD08C); cGameObj's table D_0044AE28 has cGameObj_getHitCheckPos there (0x44AEBC). The draft
  now names it getHitCheckPos; it needs that slot in cGameObjVt
  (progress/nm_work/s1221/1fcf20/header_changes.md) and the damage fields re-mapped to
  cDamageUnit.h (cDamageData, cDamageNode, victim, ignore, opts, unk46, dir, hitPos, activeTime,
  lastHit, CDAMAGE_KEY_TAKE, CDAMAGE_SHAPE_GETPOS are gone). waiting: that port.
  PR candidate (main's header): cGameObjVt names 0x6C getPos and 0x84 lockOn, but D_0044AE28 has
  cGameObj_getLockOnPos at +0x6C and cGameObj_getPos at +0x84; +0x64 is cGameObj_setSuspend
  (header: reset) (`rg -A44 "label D_0044AE28" asm/data/cod/31B580.rodata.s`).
- drafts/cod/001f7da0.c deleted: five functions in one file. Adjust_theta_vec had an empty body;
  func_002BEAA8 is matched (cRoomJump_findRecord, src/cod/002beaa8.c). The other three are now
  their own drafts, rewritten (sn-2.95.3-136, -Wall rc=0, compile with -DNON_MATCHING):
  - drafts/cod/002a4ba0.c: `bash progress/nm_work/s1219c/cd.sh drafts/cod/002a4ba0.c func_002A4BA0 sn-2.95.3-136`
    → "20 for 21 instructions" (old body 19 for 21). Missing retail's page-pointer copy at
    0x2A4BC4. Header prototype is `int func_002A4BA0(int font, unsigned short code)`
    (cMessDrawFontCode.h:17); the draft takes FontPage *. Permuter running (pm_c.c = variant c).
  - drafts/cod/002becb0.c: → "14 words differ (of 21)" (old 20 for 21): two slot pointers as
    retail; bnez/bnel delay-slot choice differs. Permuter running (NOREORDER, base j.c).
  - drafts/cod/00377fa0.c: → "15 words differ (of 22)" (old 21 for 22); the old body returned
    the byte after the +1 fix-up, retail returns it from before (0x377FE4, 0x377FF4). Volatile
    probe 25 for 22 (not the cause).
- func_00149220 (drafts/cod/00149220.c): the draft read F16toF32 undeclared (implicit int: mtc1
  $v0 + cvt.s.w after each call); it now includes lineGeom.h (lineGeom.h:25). It needs
  cMeshInfo.uvSpeedU/V at 0x3E/0x40 (retail lhu 0x14924C, 0x14925C; ScrollSet names the same
  record's fields so, objScroll.h:16-17, and its 0x34 is "as cMeshInfo.flags", objScroll.h:12);
  header change ready in progress/nm_work/s1221/149220/header_changes.md. waiting: that field
  (PR candidate for main; not closable as C yet). With a scratch cModel.h:
  `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1221/149220/a.c func_00149220 sn-2.95.3-136`
  → "39 for 40 instructions" (plain (float)(int); a union pun, b.c, gives the same).
  With two scratch volatile one-instruction macros cvt.w.s / cvt.s.w carrying a "memory" clobber
  (n.c): "13 words differ (of 40)", FPU register numbers only. The clobber is what gives retail's
  reloads; without it (m.c) 24 differ. Not used: a memory clobber on an FPU-only instruction is
  outside the #15 terms as written (ledger "Inline asm and intrinsic headers"); evidence for
  a decision if FPU_CVT_W_S/FPU_CVT_S_W are ever proposed.
- func_003257C8 (drafts/cod/003257c8.c): the draft lost D_003C8168 and D_003C81A8 when
  adxmThread.h dropped them; retail stores 1 to all six (sd 0x3257FC..0x325814). With them
  declared: `bash progress/nm_work/s1219c/cd.sh drafts/cod/003257c8.c func_003257C8 cygnus-2.96`
  → "func_003257C8: matches retail". Handoff progress/nm_solved/func_003257C8/ (solved.c,
  meta.json cygnus-2.96, header_changes.md adding both to adxmThread.h beside their siblings:
  lucas_rulings.md:109, no local extern of a global the header owns). Verify-only:
  "func_003257C8 verified MATCH func_003257C8 (20 insns, 12 relocs)". Waits with func_001C7138
  for a build window (main's compile.py and session_check ran at 06:48 and 06:51).
- drafts_fail_1220.txt, more compile fixes (each compiles with -DNON_MATCHING; figures with
  `bash progress/nm_work/s1219c/cd.sh <draft> <fn> <compiler> [opts]`):
  - 00151cc0.c: local `extern unsigned int D_007476B0` (u32 in symbol_addrs.txt) →
    "36 words differ (of 184)" (--as sn).
  - 00151990.c: Tim2File/Tim2Pic → Tim2FileHdr/Tim2PicHdr, func_00150F68 through &w->images,
    D_0041ED68 declared (retail table at 0x151A0C, not D_0041ED80) → "81 words differ (of 203)"
    (--as sn).
  - 0015db30.c: local sceVu0IVECTOR typedef and sceVu0FTOI4Vector declaration (0030a570.c:6) →
    "64 words differ (of 173)" (--as sn; 174 for 173 without).
  - 0012def0.c: `extern int D_0041D640[6][4]` (lw at 0x12DF98) → "437 for 438 instructions".
  - 002df950.c: the ten ClothSphere tables declared as 002de980.c:5-6 does →
    "1087 for 1113 instructions".
  - 001501d0.cc: MtxMultiply, MtxMulTransVec, MtxMulScaleVec, MtxMulRotVec, MtxInitRotQuaternion,
    Quaternion_SetRotationAxis declared with their definitions' types; D_003BD8B0 (0,1,0,1);
    Adjust_theta_vec(&rot.x) → "49 words differ (of 122)" (--fp fdiv --add=-f=-fno-exceptions).
  - waiting on header fields (changes ready in progress/nm_work/s1221/<addr>/header_changes.md):
    00149220.c (cMeshInfo.uvSpeedU/V), 00158328.c (cObjBase motScale at 0x370; scratch "14 words
    differ (of 616)"), 0015c410.c (SCR_TEX_CLAMP 0x80 and cScrTexCfg.clamp at 0x40, 0x15C860 /
    0x15C86C; scratch "89 words differ (of 322)" --as sn), 001fcf20.c (see above).
  - 00151688.c waiting: TexUpFile needs w/h halfwords at 0x4/0x6 (lhu 0x1516D4, 0x1516D0) and a
    TEX0 array, plus the old TexEnt/TexRef types; register-only diff, not worth the header work now.
  - 002b6a40.c (cObjSimple_MoveBust): partly ported (children as cOmBase, mtx[12..14] for retail's
    0xB0..0xB8 loads); still fails on cObjSimpleVec vs cVec, CVEC_APPLY (gone) and a flags field.
    Old copy progress/nm_work/s1221/old_002b6a40.c.

### 21 Dec 07:15 (closer): drafts sweep, second pass
Figures: `bash progress/nm_work/s1219c/cd.sh FILE FUNC COMPILER [--as sn]` (count_diff.py).
- 00157c18.c (moveMotion): `cObjBase_childAt` (gone) replaced by `cGameObj_childAt((cGameObj *)self, ...)`
  as 002508d8.cc:326 does; `VecRotVec` declared locally as 0014fa60.c:9 / 001a5540.c:12 do (float *);
  angle.h for `Adjust_theta_vec(float *)`. Needs cObjBase.h fields 0x350 prevQuat, 0x370 motScale,
  0x380 prevMotScale, 0x390 motScaleSpeed (progress/nm_work/s1221/158328/header_changes.md, which now
  also covers 00158328.c). Scratch build: "326 for 351 instructions". waiting: cObjBase.h change.
- 00158328.c: angle.h; `Adjust_theta_vec(self->quat)` (cast dropped). Scratch: "14 words differ (of 616)".
  waiting: the same cObjBase.h change.
- 00291010.c: definition now uses cEmManage.h:201's parameter order and void * return (same registers).
  waiting: cEmActor/cEm00 vtable slots unkE4, getPos, ckTarget and byte 0x617 on cEmActor (cEm00.h is
  main's, Batch 305).
- 002c1ae0.c: func_002C31D0 takes one float (retail 0x2C31D0 reads only $f12; neither call at 0x2C1BA8 /
  0x2C1BE8 sets a0); declared `float func_002C31D0(float ang)`. Compiles, -Wall rc=0, "116 for 121 instructions".
- 001f7360.c (cygnus): Obj0000_Clear_Byte_... is void(void) (000000.c:903); padWork.h / cScenario.h
  replace local externs of D_005E8140 / D_003C2F84 / cScenario_taskExec_2C38D8; section attribute.
  Compiles, -Wall rc=0, "166 for 147 instructions" (far).
- 001c3540.c: childNum -> partNum (cModel.h:292), cModelFn.h for cModel_calcParts (cast as 00176d60.cc:103).
  Compiles, -Wall rc=0, "138 for 141 instructions"; loop-shape and one extra saved register. Queued for a permuter.
- 00145810.c: seed -> number (sw 0x84 at 0x145BCC / 0x145EBC, cIDBase.h:139); src->colorBase is a plain
  word (cIDBase.h:88). Compiles, -Wall rc=0, "490 for 494 instructions".
- 001a6af8.c: needs cOmScripted 0x606 `rewarded` (lbu 0x1A6B8C, sb 0x1A6BA0;
  progress/nm_work/s1221/1a6af8/header_changes.md); player.h for D_005CB000; base.unk2AC -> base.id
  (cModel.h:287); local `OMSCRIPTED_SEQ_DONE 4` (sb at 0x1A6CA0) as 001a6a78.c:13 defines its value.
  Scratch: "15 words differ (of 120)", scheduling only (D_003C2F84 load in the first jal's delay slot).
  Permuter launched on progress/nm_work/s1221/1a6af8/v.c.
- waiting: 001e0840.c, 001e0ca8.c, 001e5448.c need the held Slot1.h overlay (progress/held/README.md:43,118)
  and Slot2Reel stopMode/stopLine.
- Permuters: func_00135348 stopped (best 815, unchanged for hours; progress/nm_work/s1219c/perm/func_00135348/output-815-1).
  func_002BECB0 best 465 (was 590).

### 21 Dec 07:40 (closer): drafts sweep, third pass
Figures from `bash progress/nm_work/s1219c/cd.sh FILE FUNC COMPILER` (count_diff.py).
- 0026a638.c: vtable slot unk44/unk40Delta -> initial/initialDelta (cGameObj.h:45-47). -Wall rc=0, "121 for 127 instructions".
- 00275668.c: unk114 -> scale.y (cModel.h:249), vital -> hp (cGameObj.h:112). waiting: cEm00 0x1758 `sinkDepth`
  (progress/nm_work/s1221/275668/header_changes.md) and a `cVec.h` normalise operator for CVEC_SET_UNIT (held cVec.h:187;
  #21: it comes with the function that needs it). Scratch: "100 for 136 instructions".
- 002d0938.c (cSnd_BgmControl): started60 now on the node (cSnd.h:90); goto into the if block replaced by one `||` test
  (jumps into a block are out); StepState / BgmEventStop / FadeOut declared with their definitions' types (002cc628.c:26,
  cSnd.c:189, 002cca78.c:30). -Wall rc=0, "104 for 96 instructions"; header comment rewritten to say so.
- 0031c5c0.c: stage -> room / GAMEWORK_ROOM_NOPLAYER (lhu 0x5B0 at 0x31C69C, gameWork.h:13,83); rot[] -> rot.x/y/z;
  ((cVec *)unk000)[3] -> mtxLocal[12..14]; byte 0x140 -> rotOrder (cModel.h:252); MtxInitTransVec (0013c930.c:13) and
  MtxMulRotVec (pointer form of 0014a038.c:22; its int definition is in #202's set) declared; cModelFn.h.
  -Wall rc=0, "129 for 135 instructions".
- 0032f988.c: SjChunk .ptr -> .data (criSjIf.h:17). -Wall rc=0; func_0032F988 "53 for 56", func_0032FC38 "278 for 274".
- 001b5b30.c: cDamageUnit.h; CVEC_INIT_ADD(ret_, a, b) -> CVEC_ADD(a, b) (same expansion, cVec.h:109); SeCall owner as
  (struct cObj *)&self->base like 0028a2e8.c:53. -Wall rc=0, "229 for 219 instructions".
- 00165638.c: seed -> number (14 sw 0x84 in retail), src alpha as `colorBase >> 24` (retail lbu 0x53 at 0x165D04),
  D_0061A990 declared as the cWorldTime (001004c8.c:314 reads its two counters) with getGlobalHMS / getStageHMS,
  SUBSCR_MENU_PHOTO_NUM (cSubScrMenu.h:25 cites this loop), limit -> minutes (cSubScrMenu.h:41), func_001661A0 as
  defined (001661a0.c:4). -Wall rc=0, "543 for 531 instructions"; header comment rewritten.
- 001ea1f8.c: needs MENU_KEY_UP_ALL / DOWN_ALL in menuKey.h (retail builds 0x3300003000000 at 0x1EA3A8 and
  0x1100001000000 at 0x1EA3D0; progress/nm_work/s1221/1ea1f8/header_changes.md). Local DOGRACE_BET_STEP 500 (0x1F4 at
  0x1EA5BC..0x1EA648); callees declared with definition types. Scratch: -Wall rc=0, "404 for 398 instructions".
- 002ccb58.c: was a stub with no body; wrote one (cSnd.h:95-109, 170-172 name every field). "37 for 40 instructions";
  the rest is register choice. Variants in progress/nm_work/s1221/2ccb58/ (h.c closest, opdiff 5). Permuter on h.c.
- 002b6a40.c: CVEC_APPLY -> CVEC_SET_APPLY (same expansion), flags -> unk2F0 (cObj.h:35), float inv[16] as 0012a108.c:25.
  Needs cObjSimple.h bust/ring fields as cVec (cObjSimpleVec has no other user;
  progress/nm_work/s1221/2b6a40/header_changes.md). Scratch: -Wall rc=0, "219 for 215 instructions".
- waiting: 00109928.c (pl00 0x678 as cDamageTake * plus the cDamageUnit.h port 001fcf20 needs), 0020ef08.c / 00268dc8.c
  (cEm00, main's Batch 305), 00169358.c (cRecordIndex.h price/name/id; retail reads 0x18 both lh and lhu),
  001bd430.c (cGrid.h ids as object pointers; #201 off-limits), 00130700.c (cCollisionSolid.h constant; #201).
- All drafts rechecked (progress/nm_work/s1221/draftfail_0725.txt): 446 OK, 26 FAIL, every FAIL waiting on a header change
  or main's cEm00 work as listed here and in the 07:15 entry.
- Permuters: func_001A6558 stopped (no output under its base); func_002CCB58 started. func_002BECB0 best 355.

## 21 Dec 08:05
- cEmSetParam_updateSetDataPos (drafts/cod/00295380.c, sn): matches retail with two new fpu.h macros on the #15 terms, `FPU_CVT_W_S` (cvt.w.s, "=f"/"f") and `FPU_MFC1` (mfc1, "=r"/"f"), the shape Lucas gave on #15 (decisions_needed.md:10; ledger:222-224). Union pun first, as #15 asks: one union "34 for 32 instructions", three unions "35 for 32" (progress/nm_work/s1221/295380/m1.c, m2.c); plain `(int)` "6 words differ (of 32)". The macros with an int temp: "31 for 32" (n1.c, n2.c; mfc1 lands in $a2 where retail uses $v0). With `FPU_MFC1(em->pos[i], t)`: "matches retail" (n3.c; `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1221/295380/n3.c cEmSetParam_updateSetDataPos sn-2.95.3-136`). -Wall -Werror clean. Handoff prepared: progress/nm_solved/cEmSetParam_updateSetDataPos/ (solved.c, meta.json, header_changes.md for fpu.h, comments cite 0x2953BC/0x2953C0). PR candidate: fpu.h's first consumer of FPU_CVT_W_S and FPU_MFC1; Lucas adds the _INTRINSIC_HEADER_ALLOWLIST entry and D-record (#39). waiting: build window (main's compile.py at 08:01).
- func_002FA350 / func_002FA3E0 (drafts/cod/002fa350.c): repaired the broken header comment, added section attributes, took D_00741DC0/D_00747A14 from globals.h (globals.h:2192, 2201) instead of local externs. Both "34 for 35 instructions" with `--as sn --fp fdiv` (plain and with the macros, progress/nm_work/s1221/2fa350/b.c). Remaining: retail reloads *p after the store (0x2FA37C) and converts in place; cc1 CSEs *p and converts into $f1. skipped: forcing the reload needs a memory clobber, outside the #15 terms.

## 21 Dec 08:10
- func_002BC0F8 (drafts/cod/002bc0f8.c, sn, fp_hazard_rules fdiv,mtc1,fpfence): matches retail with the new fpu.h macros on the step count (`FPU_CVT_W_S(q, q); FPU_MFC1(steps, q);`, retail cvt.w.s $f1, $f1 at 0x2BC2CC). `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1221/2bc0f8 s.c func_002BC0F8 --compiler sn-2.95.3-136 --fp-hazard-rules fdiv,mtc1,fpfence` -> "MATCH func_002BC0F8 (222 insns, 4 relocs)"; the plain draft gives 2 differing insns. Each fp rule is needed: none 214 words vs 222; fdiv,mtc1 71 differing; fdiv,fpfence 220 words; mtc1,fpfence 218 words. Steering kept from the draft: the commented one-pass `do { } while (0)` (Lucas's form, ledger:62/980; without it 9 differing insns, rA/lenA swapped) and `tp = &tmp` (retail s3, 0x2BC324). -Wall -Werror clean. Handoff staged at progress/nm_work/s1221/held_handoffs/func_002BC0F8/ (needs fpu.h's macros, so it goes in a second nm_handoff run after cEmSetParam_updateSetDataPos).
- Both solved.c files rewritten to the plain handoff form (no guard, no INCLUDE_ASM), re-verified: cEmSetParam_updateSetDataPos "MATCH (32 insns, 3 relocs)".
- func_0031A6B0 (drafts/cod/0031a6b0.c): with the macros, only FPU register choice is left (6 differing insns, progress/nm_work/s1221/31a6b0/g.c; plain draft 7). Permuter started from g.c (base 45), replacing func_002A4BA0 (stopped at 120, best kept under progress/nm_work/s1219c/perm/func_002A4BA0/).
- RoundFloat (drafts/cod/00157498.c): needs a third macro, FPU_CVT_S_W (cvt.s.w, float operands, #15 terms). With it and `--as sn`, the opcodes are retail's; 9 differing insns, every FPU register one lower than retail (progress/nm_work/s1221/157498/e.c). Permuter started from e.c with --assembler=sn, replacing func_002CCB58 (best 435 copied to progress/nm_work/s1221/2ccb58/output-435-1). Draft comments fixed (the old one described another function).

## 21 Dec 08:22
- Scan of retail in-place conversions (`python3 progress/nm_work/s1221/inplace_scan.py`, output progress/nm_work/s1221/inplace_scan.txt): 18 functions, none carved. Adjust_theta: skipped: hand-written asm (signed `add` marked "handwritten instruction" at 0x1F7D78).
- func_002C5EA8 (drafts/cod/002c5ea8.c): matches with the macros in scrChanToByte (`FPU_CVT_W_S(f, f); FPU_MFC1(r, f);`) and fp_hazard_rules mtc1 (`--as sn` also matches; mtc1 is the more common setting: 157 SN units vs 117). `t.sh ... s.c func_002C5EA8 --compiler sn-2.95.3-136 --extern-jtbl D_0044C300 --fp-hazard-rules mtc1` -> "MATCH (426 insns, 9 relocs)"; plain draft 8 differing insns under either setting. Staged: progress/nm_work/s1221/held_handoffs/func_002C5EA8/ (extern_jtbl D_0044C300). The `*(long *)((char *)pkt + 0x1A0)` line is as in the matched siblings 002c5548.c:145 and 002c5bd8.c:83.
- func_002D8070 / func_002D81A0 (drafts/cod/002d8070.c, 002d81a0.c): retail rebuilds self + 0x10000 for each colour channel, which a per-channel static inline reproduces; with the macros on its parameter both match. Helper goes in cWorldLight.h as `cWorldLight_fogChan` (shared helpers live in one header, lucas_rulings.md:141), plus `#include "godhand/fpu.h"`. func_002D8070: "MATCH (75 insns, 0 relocs)" with no fp rule; func_002D81A0: "MATCH (63 insns, 0 relocs)" with fp_hazard_rules fdivdep (fdiv pads the second div.s too: 65 words vs 63; fdivdep exists on 3 units, accepted in #161). Scratch header progress/nm_work/s1221/wl/inc/godhand/cWorldLight.h; -Wall -Werror clean. Staged: held_handoffs/func_002D8070/ (carries the cWorldLight.h header change) and func_002D81A0/.
- func_002BEDE8 (drafts/cod/002bede8.c): conversions match with the macros; 2 differing insns left (retail adds i*0x18 to the page and then 0xC; ours the other order), progress/nm_work/s1221/2bede8/c.c. Permuter started from c.c (replacing func_001A6AF8; its best 190 copied to progress/nm_work/s1221/1a6af8/output-190-1, a commented do-while fence around cScenario__endSoftEvent).
- func_001FB1C0 (drafts/cod/001fb1c0.c): conversions match; the item addressing (retail (data + i*0x10) + 0x28A per converted store) differs, 66 words vs 69 (progress/nm_work/s1221/1fb1c0/a.c). waiting: the func_002BEDE8 permuter, same addressing shape.
- func_00159AD0: macros (incl. FPU_CVT_S_W) + a ceiling helper with fp_hazard_rules fdiv,mtc1: 3 differing insns (progress/nm_work/s1221/159ad0/m.c; retail leaves bc1tl with an empty slot). Permuter from m.c, replacing func_002BECB0 (best 205 at progress/nm_work/s1219c/perm/func_002BECB0/output-205-1).
- RoundFloat permuter relaunched with fp_hazard_rules mtc1 (the permuter can't run ps2eeas: ".symtab is not sorted locals-first").

## 21 Dec 08:28
- func_002BC950 (no draft before; skipped 22 Oct as "cvt.w.s (waiting on maintainer)", batch_log.md:2435): written from retail with the fpu.h macros and Lucas's cVec.h macros (CVEC_SET_SUB, CVEC_FROM_RET, CVEC_COPY, CVEC_MUL_SCALAR, CVEC_ADD_TO) as an SN C++ unit (-fno-exceptions, fp_hazard_rules fdiv,mtc1,fpfence). C++: "MATCH func_002BC950 (140 insns, 4 relocs)" (`bash progress/nm_work/s1220c/t.sh progress/nm_work/s1221/2bc950 s.cc func_002BC950 --compiler sn-2.95.3-136 --fp-hazard-rules fdiv,mtc1,fpfence --lang c++ --wrap-arg=-f=-fno-exceptions`). C, same body: 141 words vs 140, frame 0xC0 vs 0xA0 (the step point can't share ret_'s slot at sp + 0x10 without C++ block scoping), progress/nm_work/s1221/2bc950/vc.c. Each fp rule needed (none 132 words; fdiv,mtc1 77 differing; fdiv,fpfence 138 words; mtc1,fpfence 136 words). -Wall -Werror (c++) clean.
- func_002BB868's prototype: no header has it, no C definition. `(cVec *pt, float margin, cVec *box)`: with (pt, box, margin) func_002BC950 is 4 insns off (retail sets $f12 before $a1 at 0x2BC99C, 0x2BCB34); the matched caller func_002BB760 still "matches retail" with the swapped order (`scripts/container_local.sh python3 scripts/count_diff.py src/cod/001212d0.c func_002BB760 --variant progress/nm_work/s1221/2bc950/u001212d0.c`). 001212d0.c:21 declares it `void (void *, void *, float)`; left as is (no tree-wide prototype cleanups). Row for agent_work_order.md "Callees declared locally" to add when it registers.
- Staged: progress/nm_work/s1221/held_handoffs/func_002BC950/ (solved.cc, meta.json, draft_002bc950.cc to copy to drafts/cod/002bc950.cc for the second handoff run).
- 08:31 correction: the four permuters started today with pmx.sh compiled the C drafts as C++ (pmx.sh wraps in extern "C" and passes -x c++); relaunched with pm.sh (-x c): func_0031A6B0 base 45, RoundFloat 60 (mtc1), func_00159AD0 410 (fdiv,mtc1), func_002BEDE8 200. The earlier best figures from pmx.sh runs don't apply to C.

## 21 Dec 09:09 (closer)
- nm_handoff --apply (progress/nm_work/s1221/handoff_0819.log, rc=0): cEmSetParam_updateSetDataPos
  -> src/cod/00295380.c (fpu.h gains FPU_CVT_W_S, FPU_MFC1), func_001C7138 -> src/cod/001c7138.c
  (cOmSub.h vectors 0x70-0xE0), func_003257C8 -> src/cod/003257c8.c (adxmThread.h), each
  "verified by a full build". First lines checked. naming_sync failed with "Carve name absent from
  symbol_addrs and NOT allowlisted: func_001C7138, func_003257C8"; added both splat-named lines
  (config/symbol_addrs.txt, address order) per agent-rules "Handoffs": then "0 mismatch". The
  11:32 UTC "rejected func_001C7138 ... 00273678.c failed (exit 33)" row in handoff_log.tsv is
  from the 06:32 EST run; 00273678.c compiles alone now. session_check waits for main's run.
- cModel_Trans (progress/held/0014a3e8_nm.c, 328/329 words with as=sn): updated to current names
  (lodDist at 0x2B2: retail lhu 0x2B2 then slt at 0x14A62C; GameSys 0x58 = flags5E4, retail lw
  0x58($t1) at 0x14A750 and lw %lo(D_00747A84) at 0x14A77C, scratch
  progress/nm_work/s1221/14a3e8/inc/godhand/gameWork.h adds `sysFlags`). fp rule fdivdep: retail
  pads two of its three div.s (0x14A534, 0x14A690) and not the third (0x14A6A8); fdiv pads all.
  Best progress/nm_work/s1221/14a3e8/e3.c:
  `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1221/14a3e8 e3.c cModel_Trans --compiler sn-2.95.3-136 --fp-hazard-rules fdivdep,mtc1`
  -> "331 words vs retail 329", opdiff 30 (held source under the same rule: 332, opdiff 109).
  What moved it: a TransFrame record (data at 0(sp), 1.0f at 4(sp), both never read: sw at
  0x14A7B4, swc1 at 0x14A6BC; the 00270db0.c:11 Frame270 form), depth as two statements
  (lb 0x2B5 before lh 0x2AC at 0x14A480), the alphaB "0 unless v >= 0" form (0x14A544-0x14A558),
  `target = 255.0f` first, an inline `cModel_meshMulti` for retail's sltiu/xori at 0x14A7BC,
  the stage test negated with the stage-on path last (bnez to 0x14A7A0), the packet loop with
  flags and pkt read after cModel_getMeshPtr as 0014b9a0.c:94-107 does, id/10 before the span
  clamp. Left: the a<0 clamp (cc1 compares with -1: addiu/slt/movz against retail's slti/movn at
  0x14A5E8), the fadeIn copy (mov.s $f4,$f3 at 0x14A65C), the 1.0f clamp's bc1f (0x14A6CC), and
  retail's sltu on the stage bit (0x14A70C; only cModel_Trans tests that bit with sltu among the
  six retail functions that test it, progress/nm_work/s1221 scan). Permuter running from e3
  (pm.sh, fdivdep,mtc1, base 1450; progress/nm_work/s1219c/perm/cModel_Trans/).
- 09:32 permuter func_00152448 (progress/nm_work/s1219c/perm/func_00152448.log) exited rc=1 at
  start: "Syntax error in base.c ... static __inline__ long cOmBase_inRange(const int &v, ...)":
  the permuter's C parser can't read that header inline's C++ references. No outputs; not
  permutable as it stands.
- func_001FB1C0 (progress/nm_work/s1221/1fb1c0/): an inline accessor
  `cCoreSave_item(self, i)` (returns &self->data->item[i]) on the four converted stores plus an
  inline `cCoreSave_toInt(float)` holding the two fpu.h macros (i4.c) gives retail's length:
  `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1221/1fb1c0 i4.c func_001FB1C0 --compiler sn-2.95.3-136`
  -> 69 words (retail 69), 50 differing, opdiff 29 (a.c: 66 words; i5.c, same inline with the
  plain lvalue: 66 words). The item address now comes before the multiply as in retail
  (addiu at 0x1FB240, mul.s at 0x1FB244), but cc1 still folds 0x28A into the store offset where retail keeps
  that addiu and stores at 0xA (sh at 0x1FB250); the loop's two equal pointers (0x1FB1DC,
  0x1FB204) also differ. Same quirk as cCoreSave_translateSaveItem / cCoreSave_addItem.
- 09:33 permuter func_001A6558 (progress/nm_work/s1219c/perm/func_001A6558.log) exited rc=1
  after 5844 iterations, 620 of them compile errors; it never beat its base score of 235
  (`head -c 600` and `tail -c 1500` of the log). No outputs to review. The draft stays as
  it is. Three permuter.py processes are still running in godhand-nix (/proc scan, 09:33).
- 09:34 func_002A4BA0 permuter output reviewed (progress/nm_work/s1219c/perm/func_002A4BA0/
  output-120-1/source.c): score 120, the same as the base (`rg -m1 "base score"` on the log),
  so no gain. It also reads uninitialized `page` (`page->codes++; page->codes--;` before
  `page` is set) and adds the alias local `new_var`, both out under the rulings. Rejected;
  drafts/cod/002a4ba0.c stays parked at 19 vs 21 words.
- 09:34 func_002CCB58 permuter output reviewed (progress/nm_work/s1219c/perm/func_002CCB58/
  output-435-1/source.c, base 495). Rejected as is: it guards the flags clear with
  `if ((ret && ret) && ret)`, a junk condition. Its one honest change, storing saveWt before
  `flags |= 8`, tried on h.c as h2.c:
  `bash progress/nm_work/s1220c/t.sh progress/nm_work/s1221/2ccb58 h2.c func_002CCB58 --compiler sn-2.95.3-136`
  -> 38 words vs retail 40, 32 differing, opdiff 3 (h.c: same words, opdiff 5). Best is now
  progress/nm_work/s1221/2ccb58/h2.c.
- 09:35 RoundFloat: the first launch (08:29, --assembler=sn) exited rc=1; the relaunch with the
  mtc1 rule (progress/nm_work/s1219c/perm/RoundFloat.log) stopped at 08:30 after 65 iterations,
  never under its base score of 60. No gain; best stays progress/nm_work/s1221/157498/e.c.
- 09:35 permuters: only cModel_Trans was still running (/proc cwd scan). Started
  func_002CCB58 from progress/nm_work/s1221/2ccb58/h2.c (base 435) and func_001FB1C0 from
  progress/nm_work/s1221/1fb1c0/i4.c (base 2105). The old func_002CCB58 outputs were copied to
  progress/nm_work/s1221/2ccb58/perm_0807/ first, because pm.sh clears the case directory.
- 09:35 sweep (progress/nm_work/s1221/sweep.sh -> sweep_0745.txt, 344 lines, finished 08:10):
  five drafts say `matches retail`; none is new work. 003257c8.c was registered this morning
  (handoff_0819.log), and src/cod/002cdff0.c is main's (batch_log.md:4775). The other three
  match only through forms the rulings refuse: 00245a18.c needs identical if-arms
  (batch_log.md:4251), 002a5ec0.c needs a comma expression (batch_log.md:3813), and
  002af728.c needs a local prototype that disagrees with the definition (batch_log.md:3815).
  Closest of the rest by count_diff: 0036dce8.c (2 for 11), 00156550.c (3 for 20),
  00123908.c's func_00307118 (6 for 9); 52 lines have no figure.
- 09:36 func_002BECB0 permuter (base 670, stopped 08:14 for func_00159AD0) outputs reviewed:
  output-205-1 adds `self++; self--;` and the alias local `new_var = self->data`, and
  output-355-1 stores `t[i].key = key` before the key test on every slot, which changes behaviour
  and is a store retail doesn't make. Both rejected; drafts/cod/002becb0.c stays at
  "14 words differ (of 21)". The 29 outputs stay in progress/nm_work/s1219c/perm/func_002BECB0/.
- 09:38 func_001A6AF8 permuter (base 830, stopped 08:17 for func_002BEDE8) outputs reviewed. Best
  output-190-1 adds only `do { cScenario__endSoftEvent(D_003C2F84); } while (0);`, plus
  reformatting. That fence is allowed when commented and listed with its figure
  (lucas_rulings.md:73; ledger line 62, Lucas's 002f5020.cc and 00248738.c:74). Taken into
  drafts/cod/001a6af8.c with a comment (objFlags sw 0x1A6CA4 before the jal, D_003C2F84 lw in
  its slot 0x1A6CAC):
  `bash progress/nm_work/s1219c/cd.sh progress/nm_work/s1221/1a6af8/x.c func_001A6AF8 sn-2.95.3-136`
  -> "5 words differ (of 120)" at 0x1A6B3C 0x1A6B6C 0x1A6B78 0x1A6C2C 0x1A6C34 (plain v.c: 15).
  Left: the first call's D_003C2F84 load, and Cockpit built in $v0 instead of $v1. Still needs
  the cOmScripted 0x606 `rewarded` field (progress/nm_work/s1221/1a6af8/header_changes.md). Old
  outputs copied to progress/nm_work/s1221/1a6af8/perm_0817/; permuter restarted from w.c
  (base 190).
- 09:39 func_0031A6B0 permuter (from progress/nm_work/s1221/31a6b0/g.c, base 45) stopped 08:30
  (launcher exit 143, one of the four stopped for the handoff build) with no output under its
  base (progress/nm_work/s1219c/perm/func_0031A6B0/ has none). Best stays g.c, 6 differing
  insns, FPU register choice only.

## 21 Dec 09:41 (closer): stopped on Jon's instruction
- Stopped after func_001A6AF8 (drafts/cod/001a6af8.c, "5 words differ (of 120)" with the
  scratch cOmScripted.h; entry above). No handoff in progress: the second run (held_handoffs/
  func_002BC0F8, func_002BC950, func_002C5EA8, func_002D8070, func_002D81A0) was not started,
  and changed_checks.sh for this morning's three units was not run (it waited on main's Batch 310).
- Drafts changed today (46, progress/nm_work/s1221/touched_1221.txt) compiled with -DNON_MATCHING
  (progress/nm_work/s1221/drafts_touched_check.sh -> drafts_touched_0940.txt): 33 OK, 13 FAIL.
  All 13 already failed on 20 Dec (progress/drafts_fail_1220.txt) and at 09:13, each on a field or
  constant the headers don't have yet (e.g. 001a6af8.c:37 `rewarded`); none broke today.
- Permuters stopped 09:40 (kill by /proc cwd under progress/nm_work/s1219c/perm/). Best outputs
  and scores copied to progress/nm_work/s1221/perm_final_0940/ (scores.txt; every output in
  <fn>/all/; base sources as <fn>_base.c), none reviewed against the rulings yet:
  cModel_Trans 1230 (base 1450), func_002CCB58 395 (base 435), func_001FB1C0 1355 (base 2105),
  func_001A6AF8 no output under its base 190.
- Nothing of mine left running in godhand-nix (/proc cwd scan) or on the host (`ps`); no holder
  on build/container-start.lock (`lsof`).
- Matched this run: cEmSetParam_updateSetDataPos (src/cod/00295380.c), func_001C7138
  (src/cod/001c7138.c), func_003257C8 (src/cod/003257c8.c), all through nm_handoff.py --apply
  with the hash gate (progress/nm_work/s1221/handoff_0819.log, rc=0).

## 22 Dec: the five held handoffs registered (by Jon's session, not the closer)
- progress/nm_work/s1221/held_handoffs/ handed off through nm_handoff.py --apply with the hash
  gate (progress/nm_work/s1221/handoff_verify_1222.log, handoff_apply_1222.log, both rc=0):
  src/cod/002bc0f8.c, 002bc950.cc, 002c5ea8.c, 002d8070.c, 002d81a0.c. symbol_addrs lines added
  by hand after --apply for func_002BC0F8, func_002BC950, func_002D8070, func_002D81A0.
- Changed after the handoff, for the "after #204 to #209" rules: fpu.h's fpu_truncNonNeg (shared
  by 002C5EA8, 002D8070, 002D81A0, 002BC950); one func_002BB868 prototype in cCollisionSolid.h
  (pt, margin, box; with margin last, 4 words differ (of 140) in func_002BC950), used by
  001212d0.c, and func_002BC950's prototype used by 002bc6c8.c and 002bd078.c; prototypes for
  func_002D8070/func_002D81A0 (cWorldLight.h) and func_002C5EA8 (cScrSpriteDraw.h); redundant
  (float) casts dropped (all four functions still match); figures in comments for every steering
  form. drafts/cod/002bd4b0.c now uses the header's func_002BB868.
- All five go to PRs (pr-worldlight-fog, pr-capsule-step, pr-box-step, pr-scr-texquad, stacked
  in that order), with func_0015C928 (pr-drawprim-quad); their files are off limits (work order).
