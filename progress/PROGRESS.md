# Matching progress

## Batch 35 — 2026-10-14T21:03:58Z

- **% fully linked:** 44.7959% (1270584 / 2836384 code bytes)
- **% decompiled:** 45.1129% (1279576 / 2836384); 8992 B NON_MATCHING (from NM sources; `score_nm.sh` failed on missing build-nm object)
- **Data %:** 83.0150%
- **Since last entry:** +2412 B, +25 functions; 1378 B/h over 1.75 h (batches 26–35)
- **Permuter:** 70 queued; 2 promoted to matching since last entry (`func_00374CB8` / `func_00375AB0`)
- **Notes:** Incremental carve live (typical reseed ~10–17 units rebuilt). Cold at batch 35: both retail hashes OK. `batch_log` now rejects <0.25s finish.

## Batch 45 — 2026-10-14T22:13:17Z

- **% fully linked:** 44.9319% (1274440 / 2836384 code bytes)
- **% decompiled:** 45.3449% (1286156 / 2836384); 11716 B NON_MATCHING (NM source sizes; score_nm deferred)
- **Data %:** 83.0150%
- **Since last entry:** +3856 B, +31 functions; 1542 B/h over 2.50 h (batches 36–45)
- **Permuter:** 91 queued; 0 promoted since last entry (active: `func_002D4248`)
- **Notes:** Per-TU hash gates after batch38 incident. Batch38 kept 2/4; batch39 kept 1/3. Batches 40–45 all hash-OK.

## Batch 50 — 2026-10-14T23:47:09Z

- **% fully linked:** 44.9933% (1276184 / 2836384 code bytes)
- **% decompiled:** 44.9933% (1276184 / 2836384); 0 B NON_MATCHING
- **Data %:** 83.0150%
- **Since last entry:** +1744 B, +11 functions; 1118 B/h over 1.56 h
- **Permuter:** 0 queued; 1 promoted since last entry

- **Notes (halt):** Stopped matching. Permuters killed; bests kept (`func_00170338` best=715, `func_002BEB00` best≈50 base, `func_002D4248` no score artifact). `score_nm.sh` did **not** finish a NON_MATCHING rebuild (log stopped at seed step); `report.nm.json` fuzzy equals matching (0 B NON_MATCHING credited) — decompiled % above is **not** a trusted NM measurement. batch51 removed from `compile_units` (never linked). Retail ELF+overlay hashes OK. No compile/reseed/permuter running.
- **Unfinished:** see halt inventory in chat / below.

### Unfinished at halt
- Scratch-matched, **not registered:** `func_00144B50` (184; `build/b50_try*.c`), `func_002E8318`+`func_001ED3C0` (`src/cod/phase_a_sn_batch51.c`), `func_0037FC28`+`func_00313030` (`src/cod/phase_a_sn_batch52.c`), `func_001B5430` (180; `build/b53_try*.c`).
- **NON_MATCHING files since Batch 45:** `src/cod/batch46_nm.c` … `batch52_nm.c` (plus touch on `batch27_nm.c` for `001B8030` extract).
- **score_nm:** fix/re-run needed for measured decompiled % (`scripts/score_nm.sh` seed+NM-rebuild path incomplete this session).

## Batch 51 — 2026-10-15T00:20:53Z (integrator setup)

- **% fully linked:** 45.0254% (1277092 / 2836384 code bytes)
- **% decompiled:** score_nm rebuild in progress (prior summary stale); linked 45.0254%
- **Data %:** 83.0150%
- **Since last entry:** +908 B, +5 functions; 1615 B/h over 0.56 h
- **Permuter:** daemon on (2×-j3); 0 promotions this entry
- **Integrated:** `func_001B5430`, `func_002E8318`, `func_001ED3C0`, `func_0037FC28`, `func_00313030` (reloc+hash OK). `func_00144B50` scratch PASS / link-false → `batch50_nm.c`.
- **Workers:** 8 launched on slices (~2010 funcs / ~1.49 MB). Inbox → `integrate_inbox.py`. 
- **Hashes:** ELF `1742f95b…` OK · overlay `ea599323…` OK

## Halt — 2026-10-15T03:43:00Z

- **% fully linked:** 45.0349% (1277364 / 2836384 code bytes)
- **% decompiled:** score_nm not run at halt; linked figure above. ~1000 inbox_nm_*.c NON_MATCHING files on disk (not retail-linked)
- **Data %:** 83.0150%
- **Since Batch 51:** +272 B, functions now 8314
- **Permuter:** daemon STOPPED; bests kept under progress/permuter/; queue notes preserved
- **Inbox drain:** near-misses filed under NON_MATCHING + permuter queue (no reseed). Large asm-wrap match batch failed link (empty ELF) → demoted to NM without carve. Final small batch kept 2 matches (`func_003062A8`, `func_00306330`) with retail hashes OK.
- **Workers:** halted; no relaunches. Containers stopped.
- **Hashes:** ELF `OK` · overlay `OK`
- **Stopped:** integrate_inbox, integrator_loop, permuter_daemon, all worker batches. Safe stop.


## Checkpoint (single-agent, batches 1-10) — 2026-10-16T15:45:00Z

- **% fully linked:** 45.3916% (1287480 / 2836384 code bytes); 8371 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (Halt, 2026-10-15T03:43Z):** +10116 B, +57 functions
- **Bytes per hour:** ~7700 B/h (10116 B over 1.31 h, first logged function 14:26Z to this checkpoint; setup time not counted)
- **Areas worked:** clone clusters (exhausted), 0035e8.c, CustomID panels 0x1DE4F8 / 0x1ECE30, cIDBase 0x2ABCE8, 0x30D190 (exhausted: 1 hard-tail, 2 NM, 1 jump table left), 0x31A300 (done), 0x31C350 (done; C5C0 NM, VU0 copy macro), ADX 0x324C90 (done), Sofdec 0x347008 (done), Sofdec 0x34F7A0 (F8D0 NM). Next area: 0x3525F0.
- **Headers:** pending_headers.md moved into include/godhand/ (new: adxm.h, mwsfd.h, gameWork.h, player.h, sfxlib.h, flagList.h, eh.h, cIDBaseAnim.h, CustomIDPanel.h, cMessDrawFontCode.h, cDamageVec.h); local duplicates removed; every affected TU re-checked with match_check.
- **Cold build:** PASSED (compile.py --cold, 252 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK
- **Permuter:** single run at a time; found func_0031A538 and pointed at func_00324D18 (both real fixes were int-returning callee prototypes). func_001DEB08 run ended at 290. Idle at checkpoint.

## Checkpoint (single-agent, batches 11-20) — 2026-10-16T17:27:00Z

- **% fully linked:** 45.5597% (1292248 / 2836384 code bytes); 8392 / 10573 functions
- **Data %:** 83.0150% (unchanged; no data work this stretch)
- **Since last entry (checkpoint batches 1-10, 15:45Z):** +4768 B, +21 functions
- **Bytes per hour:** ~2800 B/h (4768 B over 1.70 h)
- **Areas worked:** Sofdec 0x3525F0 / 0x353928 (done), cObj 0x14E5D0, pack 0x152340, texture/packet 0x151688..0x155AE8 (mostly blocked on SN-assembler dli expansion, NM), 0x1573C8 (NM), Motion 0x1594A0 (done), 0x1ABB58 (done), 0x1B19E0 (done), blackjack 0x1D4720 (done), poker 0x1DBEB0 (3 matched, 3 NM). Current area: next from areas.py (0x1E8EB8).
- **Headers:** pending_headers.md moved into include/godhand/ (new: sftim.h, pack.h, tim2.h, mdlPkt.h, motion.h, unkObj.h; extended: BlackJack.h card suit/rank/unk104, Poker.h straight table, cDataManager.h isLoaded/resetKind + instances, cObj.h cObj_setId, player.h PlSub). Local duplicates removed; every affected registered TU re-checked with match_check, NM files compile-checked. `int Rnd(void)` kept local (other TUs declare it unsigned).
- **Cold build:** PASSED (compile.py --cold, 260 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK
- **Flagged matches:** func_001D4720 / func_001D47E8 need `score++` wrapped in `do { } while (0)` (permuter hint; changes register priority). Reported for review.
- **Permuter:** single runs; func_00155AE8 (best 335, junk-only, rejected), func_001D4720 (found the do/while(0) form). Idle at checkpoint.

## Checkpoint (single-agent, batches 21-30) — 2026-10-16T18:43:00Z

- **% fully linked:** 45.7198% (1296788 / 2836384 code bytes); 8420 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint batches 11-20, 17:27Z):** +4540 B, +28 functions
- **Bytes per hour:** ~3580 B/h (4540 B over 1.27 h)
- **Areas worked:** 0x1E8EB8, Coliseum 0x1F08B8, CustomID 0x1F32A0, cActionButton 0x1F70C8, cMessage 0x2AEE40 / 0x2B1090 / 0x2B4228, 0x2C0B38 (NM), cSnd 0x2CA558 / 0x2CA910 / 0x2D0B88 (NM), 0x2FA350 (NM: cvt.w.s), espSys 0x306030 / 0x307060, stage set data 0x31D2B8, libgcc2 ctors/dtors 0x31DA48, exception.cc 0x321308 (into 00321240.cc as C++). Next area: 0x324EB0.
- **Headers:** pending_headers.md moved into include/godhand/ (new: DirSel.h, espSys.h, stageSet.h, stlAlloc.h; extended: ColiseumBattle.h enemy list/IsEntryActive, CustomIDPanel.h disp setters, cActionButton.h entry next/unk0C/unk2C/unk32/unk36 + manager layout + ActBtnGame + protos, cMessage.h prio/prev/free/serial + protos, cMessDrawFontCode.h message protos, cSnd.h fA4, unsigned unk5F, cSndKindEnt). Kept local because other TUs declare them differently: func_001F0498, ColiseumBattle_DefeatAllEnemies, cMessageWin_close, the CustomIDWork by-value colour setters, the cSnd method prototypes; MsgWinAnim fields stay in the NM file because cMessageWin is embedded at offset 0 in other structs. Every affected registered TU re-checked with match_check (only pre-existing .rodata-reloc cases unresolved in isolation), NM files compile-checked.
- **Cold build:** PASSED (compile.py --cold, 277 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK
- **Permuter:** func_001F3488 run ended at base 320, no improvement; stopped for the cold build, no permuter processes left in godhand-nix.

## Checkpoint (single-agent, batches 31-40) — 2026-10-16T20:15:00Z

- **% fully linked:** 46.0701% (1306724 / 2836384 code bytes); 8479 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint batches 21-30, 18:43Z):** +9936 B, +59 functions (18 NON_MATCHING, 2 hard-tail)
- **Bytes per hour:** ~7550 B/h (9936 B over 1.32 h, 18:43Z to the last logged function at 20:02Z)
- **Areas worked:** CRI/Sofdec cygnus band: AIX demux 0x32F988, CRI stream pool 0x336E88, MWSF handle 0x346848 / 0x347F20, SFD ring buffer 0x34F200, SFX 0x35F698, singletons 0x347908 / 0x338788 / 0x354D80 / 0x36C080 / 0x34CCB0; sn band: sequence nodes 0x37C330 / 0x37D760, file select 0x3835A0, menu list 0x385078, 0x2BA7B8; current area: remaining singletons (areas.py top)
- **Headers:** pending_headers.md moved into include/godhand/ (new: criSj.h, criAix.h, criStm.h, criFs.h, mwsfHn.h, adxmThread.h, seqNode.h, menuCtl.h, cutCmd.h; extended: sftim.h SfdFrm state word/f58, SfdWork f7C/nfrm/16-frame pool/channel ids @0x1F74/ViBuf, SJ interface moved to criSj.h; stageSet.h cBoundingBox returns BoundingBox*; sfxlib.h SfxStm/SfxInf/SfxTbl). Local duplicates removed; every affected TU re-checked (23 includers MATCH). Kept local on purpose: adxm_ResumeThread/WakeupThread int returns in sa_00324eb0.c (adxm.h callers use char/void), the unprototyped func_00323E80/func_003A6A20 in sa_003835a0.c, and the Obj35E8 setter prototypes in sa_0035f698.c (0035e8.c defines them with char* parameters). One new pending row (sa_00347908 views) for the next checkpoint.
- **Cold build:** PASSED (compile.py --cold, 253 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK
- **Blocked:** func_003BAFD0 matches as C but carving it zeroes the relocated data words at D_003BAFE4/EC; moved to build/sa/blocked_003bafd0.c and blocklisted.
- **Permuter:** func_00337240 solved (memset-like callee needed its real `void *` return); func_00347FE0 only via a `mw++; mw--;` no-op (rejected); func_0032BE10 no improvement. Stopped for the cold build; no permuter processes left in godhand-nix.

## Checkpoint (single-agent, batches 41-50) — 2026-10-17T01:02:00Z

- **% fully linked:** 47.1859% (1338372 / 2836384 code bytes); 8637 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint batches 31-40, 20:15Z):** +31648 B, +158 functions (117 own matches, 41 NM closer handoffs); 35 parked NON_MATCHING
- **Bytes per hour:** ~7280 B/h (31648 B over 4.35 h, 20:15Z to the last logged function at 00:36Z)
- **Areas worked:** enemy damage-volume family 0x1932D8 (30 units via fam_build), Poker 0x1DC798, pad input 0x161990, classFADE (-O0 units under the per-file approval), cMessage 0x2AFED0 / 0x2B0908, FP motion helpers 0x270D00 / 0x271148 / 0x2DB7E0 (NM: copy-then-abs FP register pattern), MWSF views 0x347908 / 0x356E98, small singletons by size from the decomp queue (sn band 0x31B2E0-0x37CCE0, as sn per file)
- **Headers:** pending_headers.md moved into include/godhand/ (new: emDamageVol.h, padState.h, mwsfViews.h; extended: Poker.h PokerStraightTbl10, classFADE.h full struct and prototypes). Applied with scripts/sa/header_merge.py: 39 registered units rebuilt with identical objects; 7 NM files compile-checked with unchanged results. Kept local: cEmSetParam_setEm (conflicts with cEmSetParam.c, merge rolled back) and ArenaEm (three TUs define their own).
- **Cold build:** PASSED (compile.py --cold, 295 s, includes the as=sn and -O0 units) — ELF `1742f95b…` OK · overlay `ea599323…` OK
- **Per-file settings (standing approval):** as "sn" on 8 new units, fp_hazard_rules "mtc1" on sa_002b0908.c, -O0 on classFADE.c / sa_classfade_start.c; each noted in the batch log.
- **NM closer handoffs received, registered, rejected:** 41 received, 41 registered, 0 rejected (batches 48-50; the closer started at batch 48). One handoff needed a duplicate func_003077E8 removed after reseed 48f failed to link; nm_handoff.py now rejects solved files that define other non-static functions.
- **Tools added:** scripts/sa/nm_handoff.py (verify, splice, register handoffs; meta.json per-file settings incl. c_flags_add/c_flags_drop/fp_hazard_rules; header_changes.md applied transactionally with every dependent registered unit rebuilt and compared, rolled back on any break), scripts/sa/nm_prune.py, scripts/sa/header_merge.py (checkpoint header moves with the same rebuild-and-compare transaction). Permuter stopped per instruction.

## Checkpoint (single-agent, batches 51-60) — 2026-10-17T03:15:00Z

- **% fully linked:** 47.8081% (1356020 / 2836384 code bytes); 8735 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint batches 41-50, 01:02Z):** +17648 B, +98 functions in the objdiff report (59 own matches and 25 NM closer handoffs in the batch log; the remainder are functions in multi-function handoff units); 33 parked NON_MATCHING
- **Bytes per hour:** ~8610 B/h (17648 B over 2.05 h, 01:02Z to the last logged function at 03:05Z)
- **Areas worked:** never-carved singletons by size from the decomp queue (136-152 B): Sofdec/MWSF handle helpers 0x33B5C8-0x3592xx (cygnus-2.96, mostly -freorder-blocks dropped + as sn), SFX library 0x3603xx-0x37xxxx, cDvd job allocation 0x2017A8, room item helpers 0x260650 / 0x26BAD8, memory card hook 0x2AE8A8, g++ runtime __si_type_info_dcast (ee-2.9-991111)
- **Headers:** nothing to merge; the batch 51-60 types each have a single user and stay local (listed in pending_headers.md under the batch-60 review).
- **Cold build:** PASSED (container_run.sh compile.py --cold, 273 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK. A first attempt from the host shell failed before linking (mipsel-linux-gnu-as is only inside the container) and touched no outputs.
- **Per-file settings (standing approval):** as "sn" and/or -freorder-blocks dropped on new units only, each listed in the batch log; compiler ee-2.9-991111 (already used by src/cod/00376978.c) on sa_0031ef18.c. -fno-gcse and ee-2.9-991111 were tried on func_00376370 / func_003234D0 and not kept.
- **NM closer handoffs received, registered, rejected:** 26 received, 25 registered, 1 rejected (func_002CA5D8: matches only with the wrapper arg --call-loop-pad, which is not a per-file setting). No handoff used header_changes.md or c_flags_add/c_flags_drop yet.
- **Tools:** nm_handoff.py and progress/nm_solved/README.md handle header_changes.md and meta.json c_flags_add / c_flags_drop (verified transactionally, rolled back on any break); README states that wrapper args are not accepted.

## Checkpoint (single-agent, batches 61-70) — 2026-10-17T06:04:00Z

- **% fully linked:** 48.3407% (1371128 / 2836384 code bytes); 8818 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint batches 51-60, 03:15Z):** +15108 B, +83 functions in the objdiff report (60 own matches and 23 NM closer handoffs in the batch log); 43 parked NON_MATCHING
- **Bytes per hour:** ~5770 B/h (15108 B over 2.62 h, 03:15Z to the last logged function at 05:52Z)
- **Areas worked:** never-carved singletons by size from the decomp queue (184-208 B): Sofdec/MWSF and DTX helpers 0x3307xx-0x35DBxx (cygnus-2.96, mostly -freorder-blocks dropped), SFX/sound 0x36xxxx-0x37xxxx, movie manager 0x2B4960 / 0x2D3BA8, event lookup getEventObjPtr, BGM table 0x2D0658, IOP/SIF library 0x3A92E0 / 0x3B2080 (sn and ee-2.9-991111)
- **Headers:** nothing to merge; the batch 61-70 types each have one registered user and stay local (listed in pending_headers.md under the batch-70 review).
- **Cold build:** PASSED (container_run.sh compile.py --cold, 461 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK; same as the cached build.
- **Per-file settings (standing approval):** on new units only, each listed in the batch log: -freorder-blocks dropped (cygnus), as "sn" (sa_002c7e30.c and others), -f=-fno-gcse on sa_00340130.c. Compiler choice for new files was limited to compilers already in compile_config.json (sn-2.95.3-136, cygnus-2.96, ee-2.9-991111). call_loop_pad is now accepted from handoffs as an existing per-file key.
- **NM closer handoffs received, registered, rejected:** 23 received, 23 registered, 0 rejected (batches 61-70). func_002CA5D8 was reprocessed and registered after call_loop_pad was accepted.
- **Tools:** nm_handoff.py and progress/nm_solved/README.md accept call_loop_pad in meta.json. Open tooling note: in func_002BE028 (sa_nm_002be028.c), the call-loop pad nops appear in the stage-s asm but disappear from the ee-as object when cc1 has already filled the jal delay slot inside .set noreorder.

## Checkpoint (single-agent, batches 71-80) — 2026-10-17T13:05:00Z

- **% fully linked:** 49.7040% (1409796 / 2836384 code bytes); 8995 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint batches 61-70, 06:04Z):** +38668 B, +177 functions in the objdiff report (114 own matches and 63 NM closer handoffs in the batch log); 67 parked NON_MATCHING
- **Bytes per hour:** ~5650 B/h (38668 B over 6.84 h, 06:04Z to the last logged function at 12:54Z)
- **Areas worked:** never-carved singletons from the decomp queue (212-280 B): CRI ADX/SJ/Sofdec/MPV helpers 0x32xxxx-0x36xxxx (cygnus-2.96, -freorder-blocks dropped), AC-3 header parse 0x3BA3D8, menu and option screens 0x37xxxx-0x38xxxx (menuCtl.h), game objects and the cModel constructor 0x1495A0, player hit check 0x12CAE0, cCoreSave_loadStageState, IOP/SIF retry loops 0x2C9D58, libgcc frame.c (ee-2.9-991111)
- **Headers:** merged `State76A790` (sa_00377bc8.c) and `Perf76A790` (sa_00375500.c), two views of D_0076A790, into new `include/godhand/sndSys76A790.h` with scripts/sa/header_merge.py; both units rebuilt with identical objects. The other batch 71-80 types stay local (one registered user each, or overlapping views only in NM files); the shared objects to revisit together are listed in pending_headers.md under the batch-80 review.
- **Cold build:** PASSED (container_run.sh compile.py --cold, 308 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK; same as the cached build.
- **Per-file settings (standing approval):** on new units only, each listed in the batch log: -freorder-blocks dropped (cygnus), c_flags_add -f=-fno-gcse on sa_001fdfd8.c, compiler ee-2.9-991111 (already in compile_config.json) on sa_0039eaa8.c and sa_00322030.c. No compiler was added and no existing file changed compiler.
- **NM closer handoffs received, registered, rejected:** 64 received, 63 registered, 1 rejected (batches 71-80; per batch 7/7/0, 2/2/0, 3/3/0, 0/0/0, 6/6/0, 25/24/1, 20/20/0, 1/1/0, 0/0/0, 0/0/0). The rejection was func_001ECFE8, a stale NON_MATCHING block for a function matched since batch 6.
- **Tools:** nm_handoff.py now accepts *_nm*.c files with bare INCLUDE_ASM lines and falls back to config/symbol_addrs.txt for addresses (batch 77). Order sweeps were plain loops over hand-written statement orders; no permuter. Note for reseeds: the anchor must be a matched (carved) function; a parked anchor exits rc=1 without touching the hashes.

## Halt (batches 81-84, plus one handoff) — 2026-10-17T17:46:59Z

- **% fully linked:** 50.3193% (1427248 / 2836384 code bytes); 9053 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint batches 71-80, 13:05Z):** +17452 B, +58 functions (49 own matches, 9 NM closer handoffs); 30 parked NON_MATCHING
- **Bytes per hour:** ~3730 B/h (17452 B over 4.70 h, 13:05Z to this halt)
- **Own matches:** 45 logged in batches 81-84 (39 new units, 6 NM upgrades: func_001B0838, func_00345F48, func_00352F40, func_003533A8, func_00374B70, func_00375988) plus 4 carved units that are in the verified link but have no batch-log row (func_00345090, func_00394DD8, func_001DDF08, func_0030B728)
- **Cold build:** not run. Cached reseed after the last handoff matches retail: ELF `1742f95bef65bdb2aa57b7a77df4ac7619a092e9646e1ea325bc32ec8a64f3cd`, overlay `ea59932301345e48add7a3eff029b7d0d0138fff1abc67569467880678c653c1` (build/sa/reseed85.log, anchor func_00103760)
- **Per-file settings (standing approval, new units only):** sn default; cygnus-2.96 with -freorder-blocks dropped; cygnus-2.96 default on sa_00327568.c; ee-2.9-991111 default on sa_00321e08.c and sa_00320800.c; call_loop_pad on sa_0013d400.c; -ffast-math plus fp_hazard_rules probed on func_002AC878 and func_0015AF30 and not kept. No existing file changed compiler.
- **NM closer handoffs received, registered, rejected:** 11 received, 9 registered, 2 rejected. Registered: func_002D40F8, func_0031C238, func_00379F00, func_002BB2D8, func_00335F20, func_00375380, func_002E2800, func_0032D720, func_00103760. Rejected: func_002E2800 on the first submission (a union member named `word`; resubmitted and registered in batch 84) and func_00375988 (already matched). Inbox empty.
- **Stopped:** no live compile.py, reseed, or permuter in godhand-nix. 1451 unreaped zombie python/qemu/mipsel processes remain, parented to pid 1 (`sleep infinity`), which does not reap them. Nothing is registered in compile_config.json beyond this verified link.

## Rebase onto upstream; new working folder — 2026-10-17

This tree now lives in `/Users/joncaceres/god-hand-decomp` on branch `work`. The old folder
(`god-hand-decompilation-main`) is retired. Start from the state below, not from the halt entry above.

- **% fully linked:** 50.7878% (1440536 / 2836384 code bytes); 9113 / 10573 functions (`scripts/progress.sh` with this branch's compile.py)
- **Data %:** 83.0150% (unchanged)
- **What changed:** the work was rebased onto upstream (138 upstream commits). Upstream had matched 419 of the same functions independently; its versions were kept and the duplicates here were removed. Many old names changed in upstream's rename sweep: use the names in `config/symbol_addrs.txt` and `compile_config.json`, not the old `func_` names in the log above.
- **Reverted to INCLUDE_ASM:** 14 matches that pasted retail instructions through `__asm__` (see `asm_fix_later.md`). They need real C.
- **Not on this branch:** the batch 84 NM drafts (func_00317FF0, func_00356B10, func_003B2708, func_002D8EB0, func_0030FB70, func_00376080) and the func_00103760 handoff, all made after the snapshot. Upstream matched func_00103760 as FollowObj_snapToPlayer. NM drafts whose functions are now matched were dropped (see `nm_closer_log.md`).
- **Cold build:** PASSED (container_run.sh compile.py --cold, 321 s, after a fresh split) — ELF `1742f95b…` OK · overlay `ea599323…` OK
- **session_check:** fails dual_compiler_regress and data_decls (both fail on unmodified upstream too) and section_owner (the NON_MATCHING drafts have bodies no carve owns; expected while they are drafts). Everything else passes or skips.
- **Rules:** `.cursor/rules/agent-rules.mdc` (no git, Docker, layout, registering, drafts, logs), with the maintainer's standard in `.claude/skills/pr-review/references/lucas_rulings.md` and `checklist.md`.

## Checkpoint (single-agent, batches 85-91; due at batch 90, run after batch 91) — 2026-10-18T16:08:00Z

- **% fully linked:** 50.8392% (1441996 / 2836384 code bytes); 9120 / 10573 functions
- **Data %:** 83.0150% (unchanged)
- **Since last entry (rebase onto upstream):** +1460 B, +7 functions: 6 own matches (__start_cp_handler 56, func_003448B0 68, func_0030DA08 208, func_00327418 332, func_00195D08 332, func_00348670 332 = 1328 B) and 1 NM closer handoff (func_003780F8, 132 B); 15 parked NON_MATCHING (7, 3, 1, 1, 1, 1, 1 in batches 85-91)
- **Bytes per hour:** ~1170 B/h (1460 B over 1.25 h, batch 85 start at 13:31Z to the last batch 91 row at 14:46Z). Batches 89-91 matched nothing; the user reset the zero-match streak after batch 91.
- **Areas worked:** never-carved singletons from the untried-M2C queue, 56-336 B: CRI SJ/ADX/MWSF helpers 0x3247xx-0x34Cxxx (cygnus-2.96), damage-take enemy setups 0x17AC90 / 0x195D08 (sn), enemy state 0x28A780, IOP/SIF 0x3B9F60 / 0x3BBEC0
- **Headers:** nothing merged; every batch 85-91 type has one registered user or appears only in NM files (pending_headers.md, batch 85-87 sections). include/ unchanged.
- **Cold build:** PASSED (container_run.sh compile.py --cold, ~650 s wall, compile 558 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK; same as the cached reseeds. Log: build/cold_cp90.log.
- **Per-file settings (standing approval, new units only):** sn default (sa_0030da08.c, sa_00195d08.c, sa_003780f8.c); cygnus-2.96 default (sa_00327418.c); cygnus-2.96 with -freorder-blocks dropped (sa_00348670.c); ee-2.9-991111 default on one batch 85 unit. No compiler added, no existing file changed compiler.
- **NM closer handoffs received, registered, rejected:** 1 / 1 / 0 (func_003780F8, batch 87). Inbox empty.
- **Missed timing:** this checkpoint was due after batch 90 and ran after batch 91.

## Checkpoint (single-agent, batches 92-100) — 2026-10-18T17:37:00Z

- **% fully linked:** 51.1602% (1451100 / 2836384 code bytes); 9146 / 10573 functions (objdiff report regenerated through container_run.sh scripts/progress.sh; the host has no tools/objdiff-cli)
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint 90):** +9104 B, +26 functions: 25 own matches in batches 92-100 (func_0012F600 336 from the batch 92 retry window, then 24 in the 340-372 B bands, 8420 B) and 1 NM closer handoff (func_00354650, 348 B, batch 97); 20 functions parked NON_MATCHING with complete C (sa_nm_*.c)
- **Bytes per hour:** ~6070 B/h (9104 B over 1.5 h, first batch 92 row at 15:57Z to the last batch 100 row at 17:27Z)
- **Areas worked:** untried-M2C queue, 336-372 B bands: CRI SFD/MWSF/SJ code 0x324950-0x36EE90 (cygnus-2.96, mostly -freorder-blocks dropped), sequence/voice tables 0x37C930-0x37E200 (sn), newlib _malloc_trim_r 0x3ACD20, cOmDoor_setOpen, enemy/object helpers 0x1AEF40-0x2F40C0 (sn), ADX setup 0x3B9998
- **Headers:** merged the newlib malloc chunk types and __malloc_av_ into new `include/godhand/newlibMalloc.h` (003ac090.c, 003aca28.c, sa_003acd20.c; header_merge OK, 3 units rebuilt identical). Other batch 92-100 types stay local (single registered user or NM-only); see pending_headers.md, batch 92-100 sections.
- **Cold build:** PASSED (container_run.sh .venv/bin/python compile.py --cold, compile wall 296 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK; same as the cached reseeds after every batch. Log: build/cold_cp100.log.
- **Per-file settings (standing approval, new units only):** sn-2.95.3-136 default (sa_001aef40.c, sa_001d4df0.c, sa_001dc980.c, sa_001dcad8.c, sa_00288da8.c, sa_0037c930.c, sa_0037e200.c, sa_002f40c0.c, sa_003acd20.c and the batch 93 units); sn-2.95.3-136 with "as": "sn" (sa_001bcfb0.c); cygnus-2.96 with -freorder-blocks dropped (sa_00360950.c, sa_00354478.c, sa_003b9998.c, sa_00334f90.c, sa_00332398.c, sa_0036ee90.c, sa_0034eb98.c, sa_00324950.c, sa_00348e18.c). No compiler added, no existing file changed compiler.
- **NM closer handoffs received, registered, rejected:** 1 / 1 / 0 (func_00354650). Inbox empty.
- **Stop conditions:** none hit. Every reseed elf=OK overlay=OK; nm_prune 0 stale throughout; zero-match streak 0.

## Checkpoint (single-agent, batches 101-110) — 2026-10-18T22:45:00Z

- **% fully linked:** 52.3097% (1483704 / 2836384 code bytes); 9224 / 10573 functions (objdiff report regenerated through container_run.sh scripts/progress.sh)
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint 100):** +32604 B, +78 functions. batch_log has 70 own matched rows in batches 101-110 (29452 B) plus 5 NM closer handoffs (func_0030B298, func_00325638, func_00333CE0, func_00373BA8, func_0039B960). The other 8 functions and 3152 B are the 5 handoffs plus 3 functions I did not trace (probably carved entries); I did not break the bytes down further. 24 functions parked NON_MATCHING with complete C (sa_nm_*.c, unregistered), 18 skipped (HAND VU0, HAND MMI, cvt.w.s, jump tables).
- **Bytes per hour:** ~6650 B/h (32604 B over 4.9 h, first batch 101 row at 17:39Z to the last batch 110 row at 22:33Z)
- **Areas worked:** untried-M2C queue, 372-476 B bands: CRI ADXT/SJ/SFD code 0x3298F0-0x36B888 (cygnus-2.96, -freorder-blocks dropped), libgcc __frame_state_for, SDK libdma sceDmaPutEnv and libio/newlib (ee-2.9-991111), enemy setup/update families 0x178618-0x2DB0D0 (pointer-to-member phase dispatch, damage-take boxes), menu panels, the MT19937 generator 0x30F348 (sn)
- **Headers:** merged the shared enemy phase-table entry into new `include/godhand/emPhaseTable.h` (`EmPhaseEnt` / `EmPhaseTable`; sa_00181118.c, sa_001ac980.c, sa_001af098.c, sa_00278390.c, sa_00281968.c; header_merge OK, 5 units rebuilt identical). Other batch 101-110 types stay local (single registered user or NM-only); see pending_headers.md, batch 101-110 sections.
- **Cold build:** PASSED (container_run.sh .venv/bin/python compile.py --cold, compile wall 400 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK; same as the cached reseeds. Log: build/cold_cp110.log.
- **Per-file settings (standing approval, new units only):** compiler per address band (sn-2.95.3-136 for game code, cygnus-2.96 with -freorder-blocks dropped for the CRI band, ee-2.9-991111 for libgcc/libio/newlib/SDK); "as": "sn" on sa_002db0d0.c. No compiler added, no existing file changed compiler. Not used: the per-file `extern_double` key (needed by func_003B0EF8); it is not on the standing-approval list.
- **NM closer handoffs received, registered, rejected:** 5 / 5 / 0. Inbox holds one new solution (Draw_Line_sc), to be applied with the batch 111 handoff.
- **Process slips:** batch 109 registered three NM files by mistake (removed again before a reseed passed) and left three stale asm fragment objects that broke the link until deleted; func_00192D20's elapsed time is under-logged.
- **Stop conditions:** none hit. Every reseed ended elf=OK overlay=OK; nm_prune 0 stale throughout; zero-match streak 0.

## Checkpoint (single-agent, batches 111-120) — 2026-10-19T03:40:00Z

- **% fully linked:** 53.0358% (1504300 / 2836384 code bytes); 9262 / 10573 functions (objdiff report regenerated through container_run.sh scripts/progress.sh)
- **Data %:** 83.0150% (unchanged)
- **Since last entry (checkpoint 110):** +20596 B, +38 functions. batch_log has 32 own matched rows in batches 111-120 (17448 B) plus 6 NM closer handoffs (Draw_Line_sc, func_001AD5C8, func_0027BB78, func_001A5540, func_0033D720, func_0036DFF0); 32 + 6 = 38 functions, and the handoffs account for the other 3148 B. 52 functions parked NON_MATCHING with complete C (sa_nm_*.c, unregistered), 29 skipped (jump tables, cvt.w.s, HAND VU0/MMI, splitter artifacts like the raw `lui (0x780000 >> 16)` in func_003B4628/func_003B56A0/func_003B4868).
- **Bytes per hour:** ~4500 B/h (20596 B over 4.6 h, first batch 111 row at 22:44Z to the last batch 120 row at 03:18Z). The 588-652 B band parks far more often than the earlier 372-476 B bands.
- **Areas worked:** untried-M2C queue, 476-652 B bands: enemy/gimmick update and setup families (0x17B000-0x1B9000), object node sync (0x2E6868, 0x2F48A8), GS texture setup 0x3092E0, CRI ADX/SJ/Sofdec 0x327000-0x36B000 (cygnus-2.96, -freorder-blocks dropped), menu pages 0x3808A0/0x384CA0, SDK SIF/iob (ee-2.9-991111).
- **Headers:** merged the shared vector inlines into new `include/godhand/vecInline.h` (`vec4_eq` / `vec4_ne` / `vec3_copy`; sa_001b76d8.c, sa_001c0450.c, sa_00276228.c; header_merge OK, 3 units rebuilt identical). The other batch 111-120 types stay local (single registered user or NM-only). The SJ chunk/interface tables (sa_00327048.c, sa_0032cc90.c, sa_0036a3e8.c) are the next merge candidate, but their member names differ per file and need a careful unification pass; see pending_headers.md, batch 111-120 sections.
- **Cold build:** PASSED (container_run.sh .venv/bin/python compile.py --cold, compile wall 617 s) — ELF `1742f95b…` OK · overlay `ea599323…` OK; same as the cached reseeds. Log: build/cold_cp120.log.
- **Per-file settings (standing approval, new units only):** "as": "sn" on sa_0037bf10.c and sa_002e6868.c; c_flags_add -f=-fno-gcse on sa_001b57e8.c (same flag as its clone TU 0018a680.c); compiler per address band as before. No compiler added, no existing file changed settings.
- **NM closer handoffs received, registered, rejected:** 6 / 6 / 0.
- **Recurring NM blockers (permuter/closer candidates):** short-loop nop pads retail has but ee-as/call_loop_pad don't emit (291D48, 352298); s-reg anchor rebase (30B420); unfolded `xori`/`movn` that ours folds to `sllv` (36AE70); small regalloc/scheduling gaps at 13 diffs (2F48A8, 3B21D0).
- **Stop conditions:** none hit. Every reseed ended elf=OK overlay=OK; nm_prune 0 stale throughout; zero-match streak 0.

## Stop (single-agent, batches 121-130 plus a final handoff batch; checkpoint header merge not completed) — 2026-10-21T06:30:00Z

- **% fully linked:** 53.0540% (1504816 / 2836384 code bytes); 9212 / 10573 functions matched per progress/report.json (regenerated through container_run.sh scripts/progress.sh at 06:29Z). Data 83.0150% (unchanged).
- **Numbers that don't add up, not investigated:** code bytes are only +516 B over the batch 120 entry (1504300), and matched functions read 9212 against the 9262 quoted there. That is far less than the batch log and handoff log below account for. The batch 120 function count may have come from a different measure. Treat the deltas as unexplained until the report is compared against the batch 120 one.
- **Since last entry (batch log rows 2026-10-19T04:01Z to 2026-10-21T04:28Z):** 22 own matched rows (14260 B), 51 parked NON_MATCHING (31931 B, unregistered `#ifdef NON_MATCHING` files), 31 skipped (12940 B: jump tables, cvt.w.s, HAND VU0/MMI, splitter artifacts). NM closer handoffs: 18 registered, 1 rejected (func_002B1890, later re-handed and registered).
- **Bytes per hour:** not meaningful for this span. It covers two sessions with an idle gap, and late in batch 129/130 host load stretched single compiles to about 3 minutes and a reseed to 37 minutes.
- **Areas worked:** collision 0x130700-0x137FFF, camera 0x1399A0-0x13BFFF, GS packet 0x299xxx, enemy setup/link 0x26E000-0x283FFF, object/mesh 0x192xxx/0x1B7xxx, effect node 0x2F6xxx and 0x3033A8-0x305FFF, scenario 0x1EBxxx-0x1EFxxx.
- **Final batch (stop request):** nm_handoff --apply registered func_001334A8, func_00276DC8 and func_00283AA8. The last one brought its own vu0.h change (VU0_VADD_XYZ_IP/VU0_VSUB_XYZ_IP), verified with 95 dependent units rebuilt unchanged. The reseed (anchor func_00283AA8, 13043 units) gave main ELF `1742f95b…` matching retail and r207 `ea599323…` matching retail. nm_prune found 0 stale. Every path registered in compile_config.json exists and was in that build.
- **Checkpoint header merge:** interrupted. scripts/sa/header_merge.py (build/scratch/hm_cp130.json) applied both of its edits, then stopped before its compare finished. Its orphaned rebuild loop in the container ran to completion. After that:
  - The `func_002B6350` two-argument edit to 0028b148.c was reverted by hand.
  - The new `VU0_SQC2_VF0_MEM` macro (memory output operand, no "memory" clobber) is still in include/godhand/vu0.h. No registered unit uses it, and the full reseed above was built with it in place.
- **Cold build:** not run, per the stop instruction (start nothing new). The last cold build is still the batch 120 one.
- **Per-file settings (new units only):** none this span beyond the compiler line (sn-2.95.3-136). The 00154da0.c NM draft needs `as: sn` if it is ever registered.
- **Held, ready but not registered:**
  - The effect-node TU in build/scratch/003033a8_ckpt2.c matches func_003033A8, func_003034A8, func_00304830, func_00304940 and func_00304A48. It needs VU0_SQC2_VF0_MEM (now present) and, for func_00304A48, the two-argument func_002B6350, which header_merge has to apply again.
  - func_002F6CF8 is at 9 diffs (build/scratch/002f6cf8_best.c).
  - func_0017F6C0 and func_0017F828 need memory-operand LQC2/SQC2 copy macros.
- **Recurring NM blockers:**
  - Retail rebuilds a stack address (`addiu reg, sp, N`) at each use where ours keeps it in a saved register (00276DC8, 0026EB20, 00283AA8, 001EBA20).
  - The sqrt.s template.
  - Short-loop pad nops (cOmBase_setMeshAlphaFromLayer, 1 nop).
  - If/else constants hoisted before the branch (0013B5F0).
  - Store scheduling in duplicated arms (00192588).
- **Open header conflicts (pending_headers.md, batches 127-129):**
  - D_005CAFF0: reachObj.h types it as `PlayerReach *`, but the camera code and func_002F6CF8 use it as the camera.
  - cIDBaseEnt.flags signedness.
  - cMeshNode and cModelNode describe the same mesh node.
  - cOmBase 0x100 is named posPrev, but the enemy link code reads 0x104 as the heading.
- **Processes:** godhand-nix runs only its `sleep infinity` init. No compile.py, reseed or permuter process is running on the host or in the container.

## Checkpoint (single-agent, batches 131-139; called early, header merge skipped) — 2026-10-21T20:05:00Z

- **% fully linked:** 53.6008% (1520324 / 2836384 code bytes; report regenerated through container_run.sh scripts/progress.sh at 20:01Z). Data 83.0150% (unchanged). +15508 B over the last entry (1504816).
- **Since last entry (batch log rows 14:19Z to 19:09Z):** 23 own matched rows (7412 B), 31 parked NON_MATCHING (11448 B), 40 skipped (14864 B: cvt.w.s, VU0 address-hoist wall, cOmBase_childAt at a variable index, packet builders, CRI range). Some matched rows were held, not registered (see below). The rest of the byte gain comes from NM closer handoffs.
- **Bytes per hour:** about 1500 B/h of own matches (7412 B over 4.8 h). The remaining 350-700 B functions are mostly VU0-heavy.
- **Areas worked:** object/enemy spawners 0x1A7xxx-0x1D4xxx, enemy core 0x26Bxxx-0x277xxx, custom ID panel 0x1EDxxx, effect nodes and SetEffectPos 0x2F4xxx-0x306xxx, map objects 0x17Fxxx/0x18Fxxx/0x1A6xxx, area zones 0x305C20, camera path 0x137F38, cModel part list 0x149C20.
- **Registered this span (batches 136-139):** func_0018F618 (needs the per-file setting fp_hazard_rules "fdiv"), func_00305C20, func_00277568 (declares cCollisionSolidManage_ChkHit with its real int return), SetEffectPos (src/cod/00306838.c).
- **Header merge:** skipped. Every pending item either overlaps the waiting handoffs' header requests (cVec_zero in cOmBase.h, VU0_SQC2_MEM in vu0.h, the cGameObj vel field) or edits several registered units at once. All of them stay in pending_headers.md: cEffectParam_init and cVec_zero; cAreaFx; ChkHit returning int; the cCamManager follow fields; the PathHost/PathRec fields; cOmHitVolume rec at 0x5E0; the func_00302918 and SetEffectPos prototypes; the cEm00 fall view.
- **Cold build:** PASSED (container_run.sh .venv/bin/python compile.py --cold) with ELF `1742f95b…f3cd` and overlay `ea599323…53c1`, both matching retail and the cached reseeds. Log: build/scratch/cold140.log.
- **Per-file settings (new units only):** fp_hazard_rules "fdiv" on src/cod/0018f618.c. No others beyond the compiler line.
- **NM closer handoffs:** 14 received, 11 registered, 3 rejected (func_001299F0, func_0026F328, func_00275888). Those three need header edits and are left in progress/nm_solved/ for later. An apply attempt at this checkpoint was interrupted and then stopped. It had written VU0_SQC2_MEM into vu0.h and the vel field into cGameObj.h; both edits were reverted by hand to the verified text before the cold build. Nothing was registered from it.
- **Held, ready but not registered (need the header merge):** 002f4290, 001a6310, the 003033a8 group, 001cd800, cE3_menu, 0037ca98, 00249770 (build/scratch/*_ckpt*.c).
- **New drafts:** drafts/cod/00149c20.c, 00198d40.c, 00137f38.c (2 diffs, permuter candidate), 002a87e8.c (D_00747A84 bit test with dsrl needs a long temporary, which the rules ban).
- **Recurring NM blockers:** VU0 copies through precomputed sp addresses; cOmBase_childAt at a variable index (andi 0xFF bool and the frame slot); the switch compare tree ==1 / <2 / ==2; a parameter homed to the stack (00149C20).
- **Tooling note:** scripts/gen_decomp_queue.py has no --help. Calling it with --help ran it and rewrote the untracked progress/decomp_queue.json with an empty queue, because it filters the old `asm/cod/000000.part*` unit names. permuter_daemon.sh reads the file only for optional size metadata.
- **Stop conditions:** none hit. Every reseed gave elf=OK overlay=OK; nm_prune found 0 stale; session_check gave 18 pass and the known dual_compiler_regress failure in each batch.
- **Processes:** godhand-nix runs only its `sleep infinity` init (docker top). No compile.py, reseed, handoff, session_check or permuter process is running on the host.

Stopped for upstream sync

## Checkpoint (single-agent, batches 140-149; header merge applied for the held functions) — 2026-10-22T13:45:00Z

- **% fully linked:** 54.1041% (1534600 / 2836384 code bytes; report regenerated through container_run.sh scripts/progress.sh at 13:42Z). Data 83.0150% (unchanged). +14276 B over the last entry (1520324).
- **Since last entry (batch log rows after 2026-10-21T20:05Z):** 20 matched rows (11224 B, including the four checkpoint registrations), 39 parked NON_MATCHING (24892 B), 81 skipped (57808 B: cvt.w.s on sn, jump tables, handwritten VU0, lwu bit tests, the off-limits cObjSimple child-model code). Batches 147, 148 and 149 each registered nothing; the small sn queue is exhausted.
- **Areas worked:** debug print / sound debug pages 0x381xxx, sequencer 0x372xxx-0x37Dxxx, slot machine 0x1F5xxx, TIM2 loader 0x15Exxx, CRI ADXT / MWSFD / movie player 0x329xxx-0x34Axxx, sound listener 0x2CC150, scenario jumps 0x2C45A8, enemy pose 0x2956F0, SFX ramps 0x366xxx.
- **Header merge:** applied only the items the held functions needed (seqNode.h pan and prototypes, new cGrid.h, mwPly.h span/rate and the func_00328C80 prototype, mwsfd.h func_0032B488 with its definition corrected); header_merge rebuilt 12 units with identical objects. Everything else stays in pending_headers.md.
- **Registered at the checkpoint:** func_0037D558 (fp_hazard_rules "mtc1"), func_0012F288 (fp_hazard_rules "fdiv"), func_00349C28 (c_flags_drop -freorder-blocks), func_0032DD70 (fp_hazard_rules "cmpfull"). func_0013D7B0 stays held: it needs one shared type for D_005CAC90 and several shared prototypes (pending_headers.md).
- **NM closer handoffs:** not applied. progress/nm_solved/ holds six folders (func_0032A1B0, cSnd_UpdateListener, func_00365EC0, MoveEmitter, MoveEsp, Turn_dest). The apply run took over 30 minutes and was stopped; it had written cSnd_UpdateListener's header requests (a cVecQuad typedef in the off-limits cOmBase.h, and cSnd.h listenPos) without registering anything. Those edits were reverted by hand to the prior text before the full and cold builds.
- **New drafts (batches 140-149):** among them drafts/cod/002956f0.c, 00366110.c, 00366368.c, 002c45a8.c (same length, s0/s1 swap only), 00329490.c (ADXT_Create), 0032a1b0.c (ADXT_GetTime, solved by the NM closer), 002cc150.c (cSnd_UpdateListener).
- **Builds:** full build after the revert and cold build (container_run.sh .venv/bin/python compile.py --cold) both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail; reseed func_003780F8 elf=OK overlay=OK. Logs: build/scratch/build_stop.log, build_stop_cold.log, reseed_stop.out.
- **Checks:** session_check through batch 149 gave 18 pass plus the known dual_compiler_regress rc=126 (argument list too long inside session_check). The standalone dual_compiler_regress last passed at batch 148 and was not rerun after the checkpoint registrations.
- **Tooling notes:** a killed nm_handoff --apply leaves its HeaderTxn edits in place (no undo on signal). Sn has no clean form for retail's cvt.w.s or lwu + dsra + andi bit tests.
- **Processes:** godhand-nix runs only its `sleep infinity` init (docker top). No compile.py, reseed, handoff, session_check, dual_compiler_regress or permuter process is running on the host.

Stopped for upstream sync

## Checkpoint (single-agent, batches 150-159; held functions and NM handoffs) — 2026-10-23T07:40:00Z

- **% fully linked:** 54.7192% (1552048 / 2836384 code bytes; scripts/progress.sh at 07:36Z). Data 83.0150% (unchanged). +17448 B over the last entry (1534600).
- **Registered at the checkpoint:** Set_bg_mode (spliced into src/cod/0030e0.c; gameWork.h gains padBtn 0x08, bgA 0x270, bgB 0x3E0, bgColor 0x60C, no offset changes). NM handoffs: cModel_calcParts (by hand, src/cod/00149eb8.c, as sn; nm_handoff left the INCLUDE_ASM in the multi-function src/cod/gfx/cModel.c and the link overflowed .text by 0x164), func_001A4010 (vu0.h VU0_VSCALE_XYZ_TO), func_002FBFB0 (espSys.h EspAnim; the handoff's second extern D_00747A84 was dropped for D_007474A0.flags5E4, same bytes), cSubScr_SubScrOn (gameWork.h flags5D8/flags5E0), func_001F0A28 (cEmWrap.h entryNo, ColiseumBattle_DefeatAllEnemies takes its unread self), func_00275978 (cEm00.h aimPos).
- **Held, not registered:** KeyStop (with gameWork.h fields retail addresses both words from &D_007474A0.0x5D8 as symbol+offset; the struct-field form shares the base register; 10 diffs). func_00133DA0 (array-ctor zeroing loop and an edge macro need review), func_00146A18 (needs IdPair header and the CustomIDWork/cIDBaseEnt merge), cMovie_Start (needs cMovie.h, off-limits), SetEffect (65 callers), and the rest listed in pending_headers.md.
- **Tooling notes:** a failed nm_handoff final build moves every folder to rejected/; a later run that finds the interrupted journal restores its snapshot, which can leave compile_units/carved_funcs entries for TUs that don't exist. Fixed by hand (3 phantom units removed) and the three re-applied cleanly. scripts/sa/header_merge.py fails to import HeaderTxn.
- **Builds:** reseed after Set_bg_mode and after cModel_calcParts elf=OK overlay=OK; each handoff verified by a full build; cold build (container_run.sh python3 compile.py --cold) ELF `1742f95bef65bdb2…`, overlay `ea59932301345e48…`, both retail.
- **Checks:** session_check 18 pass, 7 skip, known dual_compiler_regress rc=126.
- **Stop conditions:** none hit.

## Checkpoint (single-agent, batches 160-166; batch 166 cut short) — 2026-10-23T12:35:00Z

- **% fully linked:** 55.0394% (1561128 / 2836384 code bytes; scripts/progress.sh through container_run.sh). Data 83.0150% (unchanged). +9080 B over the last entry (1552048).
- **Batch 166:** stopped after 16 functions on request. One registered: Draw_Poly_sc (src/cod/0015f0.c now compiles with sn-2.95.3-136; new include/godhand/drawPrim.h, with a .gitignore allowlist line). New drafts: drafts/cod/002bebc8.c, 001c7138.c, 0020ef08.c. The rest are logged in batch_log.md as parked or skipped. Most of the remaining SN game code waits on the C++ VU0 vector temporaries decision in decisions_needed.md.
- **Headers:** cOmSub.h gains the eight vectors at 0x70..0xE0 (four users still match). Batch 166 notes were appended to pending_headers.md. The pending-header merge was not done: each item is a cross-file refactor, not a quick merge.
- **NM handoffs:** progress/nm_solved/ has nothing pending (only done/ and rejected/).
- **Builds:** reseed anchored on Draw_Poly_sc gave rc=0, elf=OK, overlay=OK, with no compile failures in build/sa_reseed.log. The cold build (container_run.sh python3 compile.py --cold) gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, both retail. Logs: build/scratch/reseed166.out, build_b166_cold.log.
- **Checks:** session_check through container_run.sh gave 18 pass, 7 skip and the known dual_compiler_regress rc=126. Run on the host instead, its build step fails in mipsel-as-wrap.py for every asm file, so it has to run in the container.
- **Stop conditions:** none hit.
- **Processes:** godhand-nix runs only its `sleep infinity` init (docker top). No compile.py, reseed, handoff, session_check or permuter process is running on the host.

Stopped for upstream sync

## Checkpoint (single-agent, batches 167-176; header merge and held registrations) — 2026-10-25T07:50:00Z

- **% fully linked:** 55.5297% (1575036 / 2836384 code bytes; scripts/progress.sh through container_run.sh). Data 83.0150% (unchanged). +13908 B over the last entry (1561128).
- **Headers:** the progress/held/inc overlays were 3-way merged into include/godhand (build/scratch/hmerge.py): 22 new headers with .gitignore allowlist lines (angle, cEmLinked, cObjGround, cPathMover, cShopPanel, capVu0, cloth, dbgText, drawQueue, eeKernel, fileHolder, keySlot, libm, mtx, padWork, rand, sceMpeg, sceTimer, scrollLayer, sif, texWork, tim2) and the padding splits. Where main already named a field (seqNode.h, menuCtl.h, regTbl.h, cSubScr.h, sideCounter.h) main's text was kept. 33 prototypes whose definitions disagree with main's local declarations were taken back out (they add -Wall warnings in 77 main files); they wait on a typing PR (decisions_needed.md). 23 local duplicate declarations in main were removed in favour of the headers, and the definitions of cCoreSave_ckClearStage, EmWeaponHolder_dropWeapons, func_002A9528 and func_002C53A8 now take their real types.
- **Registered:** 15 held matches (list and config reasons in batch_log.md). 25 drafts moved to drafts/cod/; 41 drafts and 29 other held files (matches and definition fixes) stay held on the header questions.
- **Builds:** full build and cold build (container_run.sh python3 compile.py --cold) both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail; reseed anchored on func_002C5548 elf=OK overlay=OK. Logs: build/scratch/ck176_b5.log, ck176_cold.log.
- **Checks:** session_check through container_run.sh: 18 pass, 7 skip, known dual_compiler_regress rc=126. cygnus-2.96 -Wall shows no new warnings in the changed and added files (build/scratch/wallcmp.py). tools/strip_data_nonmatching.py rewrote 2 asm/data files for the new header externs.
- **Stop conditions:** none hit.

## Checkpoint (single-agent, batches 177-178; held registrations) — 2026-10-25T08:39:46Z

- **% fully linked:** 55.5638% (1576004 / 2836384 code bytes; scripts/progress.sh through container_run.sh). Data 83.0150% (unchanged). +968 B over the last entry (1575036).
- **Headers:** new include/godhand/sndCmd.h (func_00387328, func_00387270) and sndRamp.h (SndRamp, SndRampOwner, func_00378070, func_00377688), with .gitignore allowlist lines; tim2.h gains TexUpBlock/TexUpFile and func_0015DDF8 takes them. Main's 0037a4c8.c, 001fcde8.c and 0037cc78.c drop their local declarations for the header ones; 00387328.c and 00376e38.c include their headers (00376e38.c called func_00377688 without a prototype).
- **Registered:** func_0015DDF8 (sn, as sn), func_00377688, func_00387270; the definition of func_00378070 now takes SndRamp *. Held: func_00165EB8 (OK-lock test decision; menuKey.h page keys overlay). Drafts added: 0015db30, 002b45f8, 00155dc8.
- **Builds:** full build and cold build both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail; reseed anchored on func_0015DDF8 elf=OK overlay=OK. Logs: build/scratch/ck178_b1.log, ck178_cold.log.
- **Checks:** session_check through container_run.sh: 18 pass, 7 skip, known dual_compiler_regress rc=126. cygnus-2.96 -Wall: no new warnings in the 9 changed and added files. strip_data_nonmatching: no changes.
- **Stop conditions:** none hit.

## Checkpoint (single-agent, batch 179; held registration) — 2026-10-25T11:40:00Z

- **% fully linked:** 55.5688% (1576144 / 2836384 code bytes; scripts/progress.sh through container_run.sh). Data 83.0150% (unchanged). +140 B over the last entry (1576004).
- **Headers:** cMessDrawFontCode.h gains the func_002AF218 and func_002B45F8 prototypes; 002afed0.c drops its duplicate func_002AF218 declaration. Four main callers still use implicit declarations (listed in pending_headers.md).
- **Registered:** func_002B45F8 (sn, default flags). Drafts added in batch 179: 001390b8 (cMotCamera_setMotion), 00270160, 0026a018, 00274d18, 002ba300 (create); held draft 00149220_nm.
- **Builds:** full build and cold build both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail; reseed anchored on func_002B45F8 elf=OK overlay=OK. Logs: build/scratch/ck179_full.log, ck179_cold.log.
- **Checks:** session_check through container_run.sh: 18 pass, 7 skip, known dual_compiler_regress rc=126. cygnus-2.96 -Wall: no warnings in the 2 changed and added files. strip_data_nonmatching: no changes.
- **Stop conditions:** none hit.

## Checkpoint (single-agent, batch 186; id-range helper matches) — 2026-10-25T16:08:40Z

- **% fully linked:** 55.6294% (1577864 / 2836384 code bytes, progress/report.json). Data 83.0150% (unchanged). +220 B over checkpoint 186.
- **Headers:** cGameObj.h gains the func_001B8030 prototype (returns cGameObj_idInRange's long flag as is) and cSnd.h the cSnd_IsEnemyAlive prototype. The other changes in the held cGameObj.h, cSnd.h and cOmDoor.h overlays stay held (pending_headers.md).
- **Registered:** func_001B8030 (src/cod/001b8030.c) and cSnd_IsEnemyAlive (src/cod/002d0c10.c), sn, default flags. 0013cf20.c (getItemNumInRoom) now uses the header prototype; 002cf310.c had called cSnd_IsEnemyAlive undeclared. Draft rewritten: drafts/cod/001bd430.c.
- **NM handoffs:** func_00276478 and func_002B45F8 are stale (already matched in src). cMessDrawFont_draw byte-matches but declares about 20 callees locally with pointer-to-int casts, so it was left for a cleanup pass.
- **Builds:** full build and cold build (container_run.sh python3 compile.py --cold) both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail; reseeds anchored on func_001B8030 and cSnd_IsEnemyAlive rc=0. Logs: build/scratch/cp187_full.log, cp187_cold.log.
- **Checks:** session_check through container_run.sh: 18 pass, 7 skip, known dual_compiler_regress rc=126. cygnus-2.96 -Wall: no new warnings in the changed and added files. strip_data_nonmatching: no changes.
- **Stop conditions:** none hit (the zero-match streak ended at 4).

Stopped for upstream sync

## Progress update (single-agent, batches 187-196; batch 196 still open) — 2026-10-26T20:20:00Z

Not a checkpoint: the header merge, the held registrations and the full and cold builds wait for checkpoint 197.

- **% matched code:** 56.3492% (1598280 / 2836384 code bytes, progress/report.json). Data 83.0150% (unchanged). +20416 B over the last entry (1577864).
- **Registered:** 1, func_0027CB58 (batch 187, src/cod/0027cb58.c, `extern_jtbl D_00448150`).
- **Held matches, to register at checkpoint 197 (14):**
  - Batch 187: func_00233DD8, func_0026B600, func_0026AB20, func_0028D138, func_001191A0.
  - Batch 191: func_00293C40, func_002937C0.
  - Batch 194: func_001BF5E0.
  - Batch 195: func_002F5588, func_002F1B60, func_00186398, func_0026BBD0.
  - Batch 196: cGameObj (the constructor) and func_00110B20 (the player takes the partner's weapon).
  - Most wait on a header question or a definition fix that must land first: the CreateObj signature, the SetEffect prototype, and the cGameObj size below.
- **Held drafts:** progress/held now holds 92 non-matching drafts across all batches since the last merge, each with a row in progress/held/README.md that says what still differs. Batch 196 so far: func_00275668, func_002DDAB0, func_003132D0, func_00137BB8, func_001EBC58.
- **Skipped:** most of the remaining candidates in this range share stack slots between C++ vector temporaries and named vectors (D-021), or need the vu0_pending.h macros. Batch 196 so far has 18 skips (including six twins of the func_003132D0 factory).
- **Decision filed (batch 196):** sizeof(cGameObj) becomes 0x5B0 once its 64-bit fields at 0x538/0x540 are typed `long`. Every derived header then pads from 0x5B0 instead of 0x5AC (decisions_needed.md lists the headers, src files and drafts to sweep). Recommendation: yes. The cGameObj constructor match depends on it.
- **Checks:** session_check through container_run.sh after each batch close: 19 pass, 6 skip, known dual_compiler_regress rc=126.
- **Next:** finish batch 196 (func_00123160, 0014BFE0, 001B4A18, 00270DB0, 00283688, 00284068, 002C02E8, 002C1D68), then checkpoint 197.

## Checkpoint 197 (single-agent, batches 187-196) — 2026-10-27T03:09:28Z

- **% matched code:** 56.5932% (1605200 / 2836384 code bytes, progress/report.json). Data 83.0150% (unchanged). +6920 B over the progress update (1598280).
- **Headers:** the held overlays are merged into include/. Main's names and types win wherever main already had one. About 50 prototypes that clash with main's local declarations stay held, waiting on the "W-set" decision row. So do cEm00 atkVol / pl00 hit[], which would make cEm00.h and pl00.h include cDamageGive.h. New: cOl40.h, the object factory prototypes in cObj.h, SetEffect in cObjBase.h, cDataManager_countReady/getReadyKind. The details are in pending_headers.md under "Checkpoint 197 merge". The cGameObj size and layout are unchanged (waiting on LucasPicoli).
- **Registered (9):** func_00165EB8, func_00186398, func_001BF5E0, func_0026BBD0, func_0028D138, func_002937C0, func_00293C40, func_002F1B60, and func_001FDEA8 by NM handoff. Config reasons are in batch_log.md.
- **Definitions corrected in place:** func_002A8578 (void return, float fifth, unsigned short sel/keep). CreateObj is now `cGameObj *CreateObj(int kind, int id)` and forwards id, as retail does. Its chain (func_0030FAC8, func_00312AB0, func_0030FB20, CreateEventObj) takes `(int id, int dataId)`. All of these still match.
- **Drafts:** 44 held drafts moved to drafts/cod. Of the 50 still held, 24 need overlay types, and the rest collide with an existing draft or lack the INCLUDE_ASM scaffolding.
- **Still held (24 matches):** 20 wait on the W-set prototypes (cObjBase_addNullSpeed_Rotation, cSnd_SeCall_2CBA48, Obj1D00_ClearState_6/7, cModel_calcParts, ...). Three wait on the new decision rows: func_00394828, the 00306a48 registry and func_002F5588. The cGameObj constructor waits on the layout question.
- **Builds:** full build and cold build both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail; reseed anchored on func_002F1B60 elf=OK overlay=OK. Logs: build/scratch/ck197/ck197_full3.log, ck197_cold.log.
- **Checks:** session_check: 19 pass, 6 skip, known dual_compiler_regress rc=126. strip_data_nonmatching applied (the handoff's node-pool externs). naming_sync is consistent (func_001FDEA8 symbol added). cygnus-2.96 -Wall shows no warnings in the added and changed files.
- **Stop conditions:** none hit.

## Checkpoint 207 (single-agent, batches 198-204) — 2026-10-28T08:40:00Z

- **% matched code:** 56.7703% (1610224 / 2836384 code bytes, progress/report.json). Data 83.0150% (unchanged).
- **Headers merged into include/ (only what the registered matches need):**
  - angle.h: `absf`, so the overlay copy of angle.h is gone.
  - cOmBase.h: `unk150`/`meshFlags` at 0x150/0x154.
  - cEm00.h: `unk16FC` at 0x16FC, the `cEm00_setState` inline (int arguments, step 0), and the `func_00268068` and `func_00271148` prototypes.
  - cGameObj.h: `func_00273C38`.
  - The duplicate `cEmManage_CreateItem` prototype is removed from the held cEmManage.h overlay.
- **Callers updated:** src/cod/00239b88.c drops its local `void *` extern for func_00271148 and uses the cEm00.h prototype. drafts/cod/0020ef08.c drops its private 5-argument `cEm00_setState` and calls the header's.
- **Registered (3):** func_00268068 (enemy reaction pick; `as: sn`, `extern_jtbl D_00444E20`), func_0026A3D8 (child tilt copy and decay; `as: sn`), func_00271148 (back attack check; no config). The symbol func_0026A3D8 was added; naming_sync is consistent.
- **Drafts:** 9 held drafts moved to drafts/cod. They compile with -DNON_MATCHING against include/ alone, and cygnus -Wall shows no warnings: func_00124540, func_0012EC58, func_00130700, moveMotion, func_0015C410, func_001C5F48, func_001C6CB8, func_002A8038, SetEffect. Five of them got the INCLUDE_ASM scaffolding. Held now: 61 drafts (they need overlay types, collide with an existing draft, or lack a prototype), plus 47 matches waiting on the W-set prototypes and the open decision rows.
- **Builds:** the full build and the cold build both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail. Logs: build/scratch/b207/cp207_full.log, cp207_cold.log.
- **Checks:** session_check: 19 pass, 6 skip, and dual_compiler_regress rc=126 in the combined run. Run alone in the container, dual_compiler_regress passed (935 s). nm_prune: 0 fully stale, 2 partially stale (NM closer's drafts 00156508, 00352790). nm_handoff: nothing solved.
- **Stop condition:** no workable functions left. Every remaining non-CRI function outside the off-limits PRs has a logged blocker (batch 204 pool survey): the W-set prototypes, D-021 shared temporaries, vu0_pending.h macros, or forbidden constructs.

## Checkpoint 212 (single-agent, batches 208-212) — 2026-11-02T02:14:35Z

- **% matched code:** 59.1827% (1678620 / 2836336 code bytes, progress/report.json); 9487 / 10573 functions.
- **Registered (9):** SdeSystemVolSet, func_001DAB00 (nm_handoff), func_002B1F80, func_00146A18, func_002F62F8, func_0012D970, func_0012D3C8, func_001191A0, func_0025B158. Config reasons are in batch_log.md.
- **Headers:** sndTiming.h, drawPrim.h, cScrSpriteDraw.h, new idPair.h, cFxTrail.h, mtx.h, cGrid.h, cVec.h (CVEC_PUT_PTR, CVEC_INIT_MUL_ST). Callers updated in place: 0037ad88.c, 002009b0.c, 002b2058.c, 002b1890.c, 002c5bd8.c, 001468b0.c, 00146878.c, 001467e8.c, 002ebf98.c, 002f6258.c, 001212d0.c, 00147c40.c, 001334a8.c; all still match. Details in pending_headers.md under "Checkpoint 212 merge".
- **Drafts:** 16 held drafts moved to drafts/cod; all compile with -DNON_MATCHING.
- **Builds:** cold build in the container and the full rebuild after strip_data_nonmatching both gave ELF `1742f95bef65bdb2…` and overlay `ea59932301345e48…`, matching retail. Logs: build/scratch/ck212/cold.log, full2.log.
- **Checks:** session_check 18 pass, 6 skip; data_decls passes after strip_data_nonmatching (3 lines); dual_compiler_regress passes alone (1337 s). naming_sync consistent. nm_prune retired 1 fully stale draft.
- **Still held:** 14 functions, listed in progress/held/README.md.

## Batch 214 (port of the 51 drafts, non-W-set part) — 2026-11-04T17:31:46Z

- **Registered (8):** SdeSystemVolSet, cGameObj, func_0026A3D8 (as: sn), func_0028D138, func_0026AB20, func_002B1F80, func_0012D3C8, func_0026BBD0. Config reasons in batch_log.md.
- **Parked (5, match only with drafts/cvec_pending.h):** func_0012D970, SphereTriangle, func_00186398, func_002937C0, func_00293C40. They wait on the operator= binding row and the CVEC_SET_ADD binding row.
- **Skipped:** func_001BF5E0, func_002F62F8, cMessDrawFont_draw (prototype passes, new row); func_00166780, func_001FDEA8 (unanswered rows); the 33 W-set drafts (prototypes not on this tree, new row).
- **Builds:** full build after the header changes and after strip_data_nonmatching: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

## Batch 215 (FPU_SQRT_S candidates, section 3 re-opens) — 2026-11-04T17:42:39Z

- Registered 4: func_002DAF68, func_00135040, func_001F8810, capVu0Acos. Each uses `FPU_SQRT_S` with `fp_hazard_rules: sqrt` (retail pads two nops before `sqrt.s`; the default rule is 2 words short per root).
- `sceVu0SubVector`, `sceVu0ScaleVector`, `sceVu0Normalize` now declared once in `sceVu0.h`; six files dropped their local copies.
- Stay drafts: MtxGetScaleVec, the five trial drafts, Motion_seq_ctr, func_002E7750 (record offsets off by 4), func_00158328 (14 register-choice instructions).
- Not started: func_0018F858 and func_001BC748 (W-set callees), func_0016C730 (earlier scratch C lost; needs a rewrite).
- Checks: both hashes match after dropping capVu0Acos's leftover monolith line and adding func_001F8810's symbol entry. `score` fails against the pre-rebase high-water report (1610004 < 1692112 bytes, from the 51 returned drafts); report.prev.json not touched.

## Batch 216 (re-sweeps, sections 4 and 5) — 2026-11-04T19:47:03Z

- Score baseline reset: progress/report.prev.json is now a copy of progress/report.json.
- The W-set decision row now lists each missing prototype, where it is defined and what is unclear.
- Registered 2: func_00269B50 (`as: sn`, the hazard nop after `mtc1`), func_002FEBE8 (split out of drafts/cod/00156508.c; prototype in espSys.h).
- Re-sweeps of the cvt.w.s, cVec, jump-table/64-bit and 401-800-byte pools: nothing else matched (closest 3-6 off, register choice or blocked on rows).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.
- Checks: session_check 19 pass in the container; dual_compiler_regress passes alone (1174 s). Stopped: no workable functions left outside the blocked rows.

## Batch 217 (W-set typing passes, one header at a time) — 2026-11-04T23:08:09Z

- Header passes, each its own batch_log entry for its own PR: cModel.h (cModel_calc*), cOmWeapon.h, cEm00.h (weapon release), cSnd.h (cSnd_SeCall_2CB8A0), cSnd.h + cBgmData.h (sound API; cSndSeEntry merged into cSeData), cSnd.h (D_005FEE00 and the cSnd methods), sceVu0.h (sceVu0CopyVector).
- Definitions corrected to retail's callers: cSndBgmNode_SetFlagsFade's argument order, cSnd_BgmNodeSet's unsigned parameter, func_002CA690's unread self, the cOmWeapon loaders' parent/weapon order, and the typed returns (cSnd_AllocBgmNode, FindBgmNode, GetBgmData).
- Every function in each touched unit still matches (match_check per unit, the rest by the full build). The sound passes remove 282 -Wall warnings and add none.
- Builds: BUILD 217a and 217b give ELF `1742f95bef65bdb2…` and r207 `ea59932301345e48…`, matching retail. session_check: 19 pass; dual_compiler_regress passes alone (962 s).
- New decision row: cSnd's trailing pools overlap D_005FEFF0/D_005FFCF0/D_005FFD80/D_00601180.
- Later passes, each with its own batch_log entry:
  - one-caller list: cEmManage.h (*Near queries), cGameObj.h, cHeatSys.h, cEma2.h, cObjBase.h, Poker.h, cIDBase.h, cEm00.h (heldWeapon), cOmWeapon.h (the Obj1D00 state family), cEm00.h (func_0026F1D8), BlackJack.h (card turn functions), pl00.h (flags15F4 queries);
  - new header PanelObj.h (the menu panel record, Poker.ui);
  - CustomIDWork.h (the 22 typed CustomIDWork_* methods).
- Header fields added on retail evidence:
  - BlackJackCardObj `cVec rot` at 0x100 (swc1 of pi);
  - BlackJackCard.flags is `int` (masks built with addiu);
  - pl00 `flags15F4`;
  - PanelObj's CustomIDWork elements from 0x60;
  - cEm00 `heldWeapon[8]`.
- More definitions corrected: func_001DEE40 and 14 CustomIDWork_SetNumber forwarders now take and pass the number their callers give; SetCustomIDNumberIndexed_1DD648 is void; func_0026F1D8 and the pl00 flag queries take their records.
- Builds: BUILD 217c and 217d match retail. CHECK 217d: session_check 19 pass; dual_compiler_regress passes alone (967 s).
- New decision row: the CustomIDWork constructor's symbol is the type's name, so 001f20.c keeps its local declarations.
- Still deferred:
  - func_001DBE18: the loop form;
  - SetField_56_1DEBE8: Poker+0x56 isn't typed;
  - the panel slide/arrow methods and func_001DF048/0F0;
  - the untyped CustomIDWork methods;
  - D_007474A0/D_00747640, the pad globals several drafts need;
  - drafts using cEm00 names that no longer exist (vital, moveFlags).
- Passes since CHECK 217d (each logged in batch_log):
  - the CustomIDWork__ctor rename (decision row answered), cEmLinked.h (the cEm12/53/57 and func_00283BE8/002844C0 setters, `cEmLinkStep`), the weapon spawn functions in cEm00.h (`CEM00_CREATE_WEAPON` in cEmWeaponSpawn.h), pl01__SetParent in cloth.h, strcmp in criStm.h;
  - SetEffect and InitRenderStruct_2A8608 (cObjBase.h, cGameObj.h); 11 local effect-parameter records became `cEffectParam`; func_00306030 and EffEventIsCutDataExist in espSys.h;
  - SetEffectPos in cObjBase.h, as `(…, float size, int handle)`: with that order every caller matches, including 00252070. Five `float[4]` placeholders became `cVec`;
  - heapArena.h: one `HeapArena` record (merged with 0017e058's `Arena`), one `HeapBlk` block header (merged with two local views), `HEAP_OWNER`, every allocator and wrapper prototyped, 62 local arena declarations removed.
- Drafts ported from the old cEm00 names: 00216078, 00245a18, 0025d0b8, 00268dc8, 00271810, 00284af8, 00253de8, 00231ac0. Drafts ported from the old allocator name: 00148420, 0014bfe0, 002f7e30, 002f5788, 002d6a60, 003132d0.
- Builds 231 to 234 (231 failed on a prototype, fixed): ELF and r207 match retail. CHECK 217g: session_check 19 pass, dual_compiler_regress passes alone (964 s).
- New decision row: cDvdJob 0x7C is named `align` but holds the arena.
- Still deferred: the 18 breakable-object copies keep their `char buf[0x70]` (typed locals cost 5 words); func_002B4FE8 has no header; cBoundingBox has two types; the cDvd_ReadAlloc declarations (next pass).
- Passes since CHECK 217g:
  - cDvd.h: the reader, check and file-table functions prototyped, PathNode/PathTable moved in, `D_00583F20` typed `cDvd` once (build 235);
  - mtx.h: MtxInitRotY and MtxInverse; VecRotY corrected to `(cVec *dst, cVec *src, float angle)` (it dropped the angle) (build 236).
- Builds 235 and 236: ELF and r207 match retail.
- Deferred from these passes: cDvd_releaseAll undeclared in 001c25f0 and cDamageManage.c; 001b5160's zero-argument matrix trampolines; VecRotVec's int parameters; drafts 002890a0/002b6a40 need `sceVu0FMATRIX` and `CVEC_APPLY`, which don't exist.
- mtx.h matrix family (build 237): every Mtx* builder, multiply wrapper and forwarder prototyped once; MtxBuildTransRotScale, func_002B6350 and the 001b5160 forwarders corrected to pass the arguments retail passes; func_001503B8 is `void`.
- Next: the 001b5160 `(void)` forwarders, one callee per pass (cOmBase_dieCommon first: 46 forwarders, and four files declare it four ways).
- cOmBase_dieCommon (cOmBase.h) and ReleaseObj (cModel.h) (build 238): the 73 die forwarders pass self; new decision row on ReleaseObj's `hi` local.
- cOmBase_tickModeTableSkip381 (build 239); cRelSys.h, the module slots, with regTbl.h's two functions (build 240): one `cRelSlot` type for three local views.
- CHECK 217h (after build 240): session_check 19 pass, 6 skip; dual_compiler_regress fails only on "Argument list too long" inside session_check and passes alone (965 s).
- cIDBase.h: cIDBase_trans and its forwarders typed `cIDBaseObj *` (build 241, 71 units OK).
- cIDBase.h: initialize, setPackedMessData, getIDWork and restartAnim prototyped from their definitions (build 242, 48 units OK); IdPair_init's store is posY, not offsAmp.
- cIDBaseEnt.seed is `int` (answered row); CustomIDObj merged into cIDBaseEnt (build 243, 126/127 units OK by unitcheck, full build matches).
- 0013bc28's IdWork merged into cIDBaseEnt (build 244); IdTblEnt's 0x24 waits on a decision row.
- cNode destructor chain typed `(cNode *self, int flags)` with 27 forwarders (build 245, 18 units OK).
- SndVoiceNode/cSndBgmNode constructor and destructor typed; cSndBgmNode.vt at 0x80 (build 246).
- cGameObj destructor chain void `(self, int flags)` from cModel_destroy up, 12 forwarders, cEm00.unk1630 (build 247).
- cCollisionSolidManage records and API in cCollisionSolid.h, D_00462FC0 typed in 155 files, owner arguments upcast (build 248, 162 units OK).
- session_check after build 248: all pass (data_decls after strip_data_nonmatching, build 249 matches; dual_compiler_regress run alone).
- cDamageManage.h: manager record, D_00574380 and API typed; five one-argument ReleaseDamageGive calls fixed (build 250).
- cDamageUnit.h: the nine unit methods and func_001FD908 typed, bodies on typed fields (build 251).
- Damage record setters and resets typed; func_001FD988 gets its arguments from SetObjTargetAndActivate (build 252).
- Argument-less forwarders to the state dispatchers, KageDraw/R0_scenario, capVu0Length and sceVu0CopyVector take and pass their callee's arguments (build 253).
- cNode tree helpers (parent, attach, detach, children) typed in cNode.h (build 254).
- cNode local setters, world getters and the world-matrix getter typed in cNode.h; StoreVecFromFieldB0_2B6160's header prototype waits on a decision row (build 256).
- Effect frame and indexed updates typed on EspAnim in espSys.h, with the 0x11C flag word and its bits named (build 257).
- session_check after build 257: all pass (dual_compiler_regress run alone).
- LinkObj view merged into EspAnim (LinkObj_callLockOn typed in espSys.h); func_00297660 typed in cEvent.h (build 258).
- Camera manager setters typed on cCamManager with its four cameras; cOm4f, Poker and BlackJack release forwarders typed (build 259).
- D_00463050 typed once as the cCamManager in cCamManager.h; users take field addresses (build 260).
- func_002FBE88 typed on EspAnim; type_info destructor and its ten forwarders typed in new typeInfo.h (build 261).
- libio.h: the libio records shared by the 40 ee-2.9 stdio C units, replacing 40 identical local copies (build 262).
- libio.h prototypes for the eleven libio functions whose definitions agree; _IO_putc and _IO_link_in typed on _IO_FILE (build 263).
- malloc/free, libio backup-area functions and the EE DMA sends typed (newlibMalloc.h, libio.h, new sceDma.h) (build 264).
- DIntr, EIntr and scePrintf declared once in eeKernel.h for the non-CRI units (build 265).
- EE pad library records and prototypes in new libpad.h; sceSifCallRpc in sif.h (build 266).
- session_check after build 266: all pass after the data_decls refresh (tools/strip_data_nonmatching.py stripped 1 nonmatching line for a newly declared data symbol; build 267 matches both hashes); dual_compiler_regress run alone (978 s).
- memcpy declared once in criStm.h for the non-CRI units (build 268, cold).
- memset declared once in criStm.h for the non-CRI units; func_002BAE40 typed as the three-argument method retail is (build 269, cold).
- Removed 365 local declarations that repeated an included header prototype (build 270, cold).
- func_00123938, func_00124540 and func_0010B2E8 declared in pl00.h for the player units (build 271, cold). Stopped here on request.

## Batch 219 (port-list re-try against today's headers) — 2026-11-16T16:19:21Z

- Registered 4: func_001C9AF0 and func_00166780 (`extern_jtbl`), func_001B0540 (`fp_hazard_rules: sqrt`, `as: sn`; plain `__builtin_sqrtf`), func_00137F38.
- Headers: cOmWeapon.h (`waterHit`, LineObj_checkWaterHit), classFADE.h (classFADE_start's colours unsigned, ten local declarations brought in line), cSubScrOption.h (D_0041FB70), cCollisionSolid.h (ChkCollScrWall, func_001329C0), pathRec.h (func_00137BB8).
- Parked: the four cvec_pending.h drafts, six drafts on unanswered rows, 001bf5e0, 003bafd0, 001101a8, 00110b20, 00115310 (reasons in batch_log.md).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

## Batch 220 (near misses, FPU_SQRT_S, NM handoffs) — 2026-11-16T17:10:00Z

- No matches. The 69 closest drafts were tried with every per-unit option; the best are 1-13 instructions off (register choice or block order). func_001C8930 stays 2 off with FPU_SQRT_S, so the macro isn't used.
- func_001C2408 (solved by the NM closer) is left unapplied: it needs the D_003BD6E8 type row answered. New decisions rows for it and for the 21 port-list drafts that need the held headers' names.
- Stopped: no workable functions left outside the open rows.

## Batch 220 (near misses, FPU_SQRT_S, NM handoffs) — 2026-11-16T17:10:00Z

- No matches. The 69 closest drafts were tried with every per-unit option; the best are 1-13 instructions off (register choice or block order). func_001C8930 stays 2 off with FPU_SQRT_S, so the macro isn't used.
- func_001C2408 (solved by the NM closer) is left unapplied: it needs the D_003BD6E8 type row answered. New decisions rows for it and for the 21 port-list drafts that need the held headers' names.
- Stopped: no workable functions left outside the open rows.

## Batch 222 (new matching from the assembly) — 2026-11-18T23:56:41Z

- Registered cObj_setId (src/cod/0014e690.c, 216 B). cObj.h gains cObj_idInRange; cGameObj_idInRange forwards to it.
- JukeBox.h names 0x0C `list` and 0x20 `cursor` (evidence: func_001F6208), and owns the BGM table externs.
- Draft: func_001F6758 (jukebox song rows, 140 of 177 instructions differ: loop invariants hoisted). Skipped: pl00_CkSubScreen, Cloth_AddWind (D-021), cEmSetParam_setEmAll (PR #58 file). func_00268068 was mis-picked (it has an old draft that needs cEm00_setState); left alone.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

## Batch 223 (effect bank, movie, sound messages) — 2026-11-19T00:17:19Z

- Registered func_00306BB0 (src/cod/00306bb0.c, 196 B) on EspDataBank.h.
- cMovie.h: shared cMovieTrack_inUse, typed prototypes for func_002B4F38/func_002B4F78 (definitions retyped to cMovie *), cMovieTrack_start, cMovieClip.name, clip tables.
- Drafts: cMovie_Start (matches only with GameWork words as aggregates under their own symbols; decision row), func_00376B80 (0x17 kept in a saved register; SndMsg.h disagrees with its definitions; decision row). Skipped func_002D4DA0 (sync/bc0f).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

## Batch 224 (script dispatcher, gimmick setup, BGM fade) — 2026-11-19T00:53:00Z

- 0 registered. Skipped func_002B34D8 (handlers typed on conflicting local records; needs a shared script command header), func_001AE928 (constants held in locals), func_002CCD80 (untyped BGM entry and sequence helper definitions; one lives in a CRI-range file).
- The never-attempted pool is exhausted: everything under 10 KB without a draft already has a logged attempt. Left: func_0030FE68 (10400 B), func_001269E0 (10832 B).
- No source changes. Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

## Batch 225 (player motion start) — 2026-11-19T02:21:00Z

- Registered func_001269E0 (src/cod/001269e0.c, 10832 B, extern_jtbl D_0041CB80): the player's motion start, a 114-entry switch whose cases set the two blend records and pick the motion's records from the pack by style (macro PL00_PICK_MOTION; the inline form is 2 insns off).
- pl00.h names 0x1660..0x1683 (moveA/moveB after ComboObj) and owns the prototypes of the two blend-record setters (definitions retyped to `pl00 *`) and func_001269E0; 22 units dropped their local setter externs.
- Decision row: ComboObj is a second type for the player record (00126918.c keeps a local extern until it is merged).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 226 (object factory)
- Registered func_0030FE68 (src/cod/0030fe68.c, 10400 B): the object factory. A switch over the actor id picks one of 179 allocators, then the factory stamps the serial and id and binds or loads the data pack.
- The allocators return `void *` (156 definitions retyped), declared in the new objFactory.h; their constructors are declared in the new objCtor.h. cDataManager's load addresses are `void *`; cObj.h names createId (0x300) and COBJ_F_PACK_LOADED.
- Decision row: object factory leftovers (InitFields_1B6E90, EnemyRec, the wrappers' callers).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 227 (CreateObj chain, one PR)
- CreateObj and CreateEventObj take `(int id, int dataId)` and call the factories through objFactory.h; func_0030FB20 is `void *(int id, cObj *obj)` and func_0030FCC0 `int (cObj *)`, with its prototype in sideCounter.h. 5 units, 1 header; all six functions still match, no config edits.
- No new matches: the three skips that named CreateObj have other blockers. func_0026DB00 and func_0027D670 give each vector operator expression its own stack temporaries. cOmSetParam_setOmData is held at 157/159 words (an fp hoist, plus D_005E8658 typed twice, one of them in a file of open PR #58).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 228 (debug text, widened pool)
- Registered func_002E0F18 (src/cod/002e0f18.c, 960 B, `as: sn` for the mtc1/cvt.s.w hazard nops): draws a debug string one font sprite per character.
- New fileBuf.h for the debug text state (D_0061B280) and its functions; seven units moved onto it. cScrSpriteDraw.h names the texture flags and the TEST word of cScrTexCfg. New cOmBaseFn.h for two cOmBase methods (used by the GetTargetNear draft).
- Draft cEmManage_GetTargetNear (383/385 words, a constant kept in a saved register). Skipped 6 (logged).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 229 (big functions, NM handoffs)
- Registered func_001DF7D0 (80 B) and func_002C9E78 (220 B, `fp_hazard_rules: mtc1`) from the NM closer's solved folders.
- sndTiming.h now holds the sound mode/reset/update prototypes; seven units include it instead of local declarations (00126918, 00137aa0, 002cbdc0 left, see the log).
- Drafts: cWorldLight_Light_curent_set (254/258), func_00196188 (282/283). Skipped 12 (logged).

### Batch 230 (path points, draft sweep)
- No registrations. Draft func_002A7CD0 (214/217, nearest path point); new cGameLoop.h for D_005CAC90's path lines, shared with the func_002A8038 draft.
- Re-ran all 558 drafts: only the two cvec_pending.h users match. Decision row: cGameObjSortEnt's id is a path point pointer.

### Checkpoint 231
- Cold build matches both hashes. data_decls: stripped 4 `nonmatching` lines for JukeBox.h, cMovie.h and objFactory.h declarations; rebuild matches. session_check 19 pass, 6 skip, 1 fail (dual_compiler_regress argument limit; passes alone).

### Batch 231 (file server receive, DogRace bet step)
- No registrations. Drafts: _sceFs_Rcv_Intr (235/237, register shift from one overlapping constant) and func_001EA1F8 (392/398, DogRace bet step: two jump-threading spots and one scheduled setup instruction).
- New cOm71.h (the racing dog object and its 0x600 flags) and libcdvd.h (sceCdDiskReady). DogRace.h types the dog slot as cOm71, names phase/sel/bet and the bet screen vectors; menuKey.h gains the UP/DOWN_ALL masks; gameWork.h gains GameSys_work.
- func_00201A50 keeps the parameter its caller passes. iSignalSema moved into eeKernel.h.
- Decision row: cOm71Slots.h and DogRace.h type the dog slots twice.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 232 (DogRace result step)
- No registrations. Draft: func_001EB030 (19 words differ: retail computes the camera call's &target before the second vector copy; the volatile copy asm keeps ours after it).
- DogRace.h names timer, payoutSteps, rank[5], payout and cam; func_001EB718 and CustomIDWork_setSlotMessAndPosY are declared there. New decCount.h replaces three local copies of DecCount.
- func_001EC540 skipped (D-021).
- Decision row: DogRaceDog.raceTime is read as the payout multiplier.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 233 (draft re-sweep, poker double-up)
- No registrations. Re-swept all 544 draft functions with their jump tables and the as sn / fdiv settings: the only matches go through drafts/cvec_pending.h (#54 is answered; they wait on PRs #56/#57).
- func_001DAB00 ported to today's headers: 1 word short; it matches with an (unsigned short) cast on Casino_randRange's result (decision row).
- func_001EB030 matches its setup with the pending CVEC_TEMP_COPY shape (11 words left); noted on the DogRace_Load row.
- Skipped: cEmSetParam_setEmAll (D_005E8658 typed as cEmSetTable and cRoomSave; decision row), func_001F8AD8 (D-021).
- No src/include changes; batch 232's build stands.

### Batch 234 (DogRace start step, cOm71 prototype)
- No registrations. func_001EBB78 redrafted on DogRace.h types: 2 words differ (argument load order for SetMotionStep; only a steering float local fixes it).
- cOm71_SetMotionRun now declared once in cOm71.h (001b1e30.c's local `int *` extern removed); com71_setmotionrun.c -Wall clean.
- Skipped: func_002FC1A0 and func_002E9D48 (their div.s padding is fdivdep, which is on main since #37 merged; not attempted yet), func_002E8EE8 (large GS packet builder).
- Fifth batch in a row with zero matches (230-234): run stopped per the stop rule. Build: both hashes match.

### Batch 235 (libgcc frame.c, sce printf, ADX stream)
- Registered: execute_cfa_insn (920 B, src/cod/00322138.c, extern_jtbl D_004512D0) and printfloat (472 B, src/cod/003b0ef8.c, extern_double for its three rodata literals).
- New sceSnprintf.h: one prototype each for the kernel printf core and its helpers; seven units use it instead of local or K&R copies. `_sceSnprintf`'s count is unsigned (callers' 0xFFFFFFFFU loads).
- newlibStdlib.h declares abort noreturn; two frame.c units use it, SlotTable_resolveValue keeps its implicit call (29 vs 34 words with the header).
- Draft: adxstmf_stat_exec (12 instructions, register choice and one compare order). ADXStm.h rewritten from retail.
- Skipped: adxt_stat_decinfo (constant held in a variable), StartThread_3B0BA8 (sq $zero).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 236 (CRI MPV/RNA/ADX, linked enemies, vblank handler)
- Registered: func_0030B148 (336 B, src/cod/0030b148.c), the vblank interrupt handler; it ends in sync + ei through sync.h.
- gameWork.h: `field` at 0x214 (GS CSR FIELD bit) and GameWork_isPal() (shared with 0031a300.c). cMovie.h: D_003C3CD4 is volatile (main thread sets it, the handler clears it). sceDma.h: sceDmaSync.
- Drafts: ps2rna_sndcbf (16 mnemonics), mpvhdec_DecGscSj (3 words, decision row on the dropped start-code read), sfmpv_PeekNextPicUd (2 words), ADX_DecodeMono4 (68), func_00283688 and func_00284068 (SN C++ units, 4 instructions each: register swap in the vector subtraction).
- Headers: MpvPicAtr.h (GOP time code fields), MpvHandle.h (0x3FC/0x400, MPV_DLM_SLICE_TOP), cEm00.h (vt method 0x58), cEmLinked.h (three prototypes).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 237 (MPV extension headers, object lists, filter/texture loaders)
- Registered: func_0030FB70 (332 B, src/cod/0030fb70.c): can an object of this actor id still be registered (room in the main list and its actor list).
- ptrVec.h: PtrVecRef_size/capacity/hasRoom, used by the four list units. cObjPtrArrayWrapper.h now uses PtrVecRef/PtrVec; the two private vector types are gone. adxPly.h: four getter prototypes.
- Drafts: parseShc (R5900 loop lengthening, 2 words), parseEsc (7 instructions, NM closer), func_0029F7D8 (FRAME constant fold, 2 words), func_00151FA0 (~33).
- Skipped: func_0031D3D0 (header work listed in the log), classFADE_start, func_00312F70 family.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 238 (ID path points, cylinder overlap)
- Registered: func_002AC6E0 (404 B) and func_002AC878 (320 B), the Catmull-Rom and straight-segment path samplers for ID entries, and func_002DB008 (188 B), the cylinder twin of func_002DAF68. All three use FPU_SQRT_S and fp_hazard_rules fdiv.
- cIDBase.h names the path fields (pathKind, recNum, pathNum, pathLen), adds cIDPathPt with cIDBaseEnt_path(), and declares the two samplers. New esLib.h declares ESLib_ESCatMullRom.
- Pre-existing -Wall warnings remain in 0013d698.c and 001a4430.c (see the log row).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 239 (scenery see-through fade, AC-3 feed)
- Registered: func_002A87E8 (544 B), which fades a scenery object see-through while it hides the player, and func_003BA5A0 (284 B), which fills the AC-3 feed's IEC block from its in joint.
- cGameObj.h: GAMEOBJ_OBJ_SEE_THROUGH (shared with 00276478.c). gameWork.h: SYSFLAG_SOFT_EVENT.
- sjFeedCtl.h is now the one type for the AC-3 feed record: SjFeed_writeAll's local view and ac3Hdr.h's unused Ac3Hdr are gone, and the header declares the feed functions.
- Draft: func_003BA3D8 (AC-3 header parse, 2 instructions, delay-slot annul choice).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 240 (collision push-out, enemy head tilts)
- Registered: func_00134E18 (552 B), sphere against box in the ground plane; FPU_SQRT_S keeps the radius load after the root.
- cCollisionSolid.h: func_00137670 prototype.
- Drafts: func_00134CB0 (2 instructions, register), func_00274D18 (matches with a `t_` binding CVEC_SUB lacks; decision row), func_0028AE18 (45, registers).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail.

### Batch 241 (enemy turns, spawns, fly pieces; checkpoint)
- No matches. Drafts: func_0027D400 (38), func_0026A018 (4), func_001C8930 (2), func_00260438 (new, 2), func_002890A0 (compiles again, 56).
- cEm00.h: `float unk1728` (func_00260438 sets it to 1800.0).
- Checkpoint: a globals.h declaration of D_00747A50 broke four units on the cold build; taken out, then cold and cached builds both match retail.

### Batch 242 (review 2026-11-26 code fixes)
- Unregistered: func_002AC6E0 and func_002AC878 read the unwritten dist[0]; the defined form is 2 instructions off each, so they are drafts again (decision row). matched_code drops 724 B.
- snprintf_char takes the callback's `void *arg`, so func_003B1EE0 passes it without a function-pointer cast.
- New vblank.h (D_00753D80 `volatile unsigned int`, D_00753D84, D_00752D80); printfloat's formats in sceSnprintf.h as `const char`.
- Types: ftoi takes `unsigned long`; decode_uleb128 takes `unsigned int *` (CieInfo.code_align unsigned, five commented `(unsigned int *)&offset` casts in execute_cfa_insn); func_00107C68 typed in cEmLinked.h (cEmLinkStep gains num/part/parts, cPtRec moved there); func_003BA4F8 takes `SjFeedCtl *` (new bsmod at 0x38) with its prototype in sjFeedCtl.h.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail. session_check passes except the local score high-water mark (the 724 B above).

### Batch 243 (retry list: SN C++ shared slots)
- Matched: Quaternion_SetCoordinateRotationZ and func_0015ABA0 in the new SN C++ unit src/cod/0015a9a0.cc (fdiv, -fno-exceptions), +1,024 B.
- Drafts: func_001501D0 (49 off), func_001361A0 (176 vs 173), func_0015EC60 (163 vs 159), func_001646C0 (same length, 23 off).
- Headers: sceVu0.h gains sceVu0UnitMatrix, sceVu0OuterProduct, sceVu0InnerProduct, katVu0ViewVolumeClip, sceVu0RotTransPers; mtx.h func_0015A190 as defined; libm.h powf (func_003A1F38); new shadowPacket.h (ShadowPacket, FloatBits, func_0015EEE0).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail. session_check passes (dual_compiler_regress run on its own).

### Batch 244 (review 2026-11-26 closeout)
- Every code finding in the review is fixed and logged: first lines (#1), address order of the units, carves and allowlist lines including 0015a9a0.cc and printfloat (#2), the cOmTwin.h rewrite (#12), `!drafts/cod/*.cc` (#13). #11, #14 and #15 are PR-description items.

### Batch 245 (retry list: cSubScrShopMain open)
- Matched: func_00168560 (1,160 B) in plain C, src/cod/00168560.c, opening the skill shop's main screen (retail 15cSubScrShopMain, "idskillshop"). It was parked for shared slots, but one block around `pos` is enough in C.
- Headers: new cSubScrShopMain.h and sysFlags.h (SysFlagWords, moved from 001496c0.c); prototypes for cIDManager_setIDData, func_002D9778 and GetJacket (now `cGameObj *`, definition in 000000.c retyped in place).
- Reverted: 001689e8.c's move to the shared record (it needed byte-pointer casts; decision row) and a C++-only cast in cIDBase.h.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail. session_check passes (dual_compiler_regress run on its own); naming_sync passes; -Wall 0 new.

### Batch 247 (retry list: Lucas VU0 form & EmClothInit)
- Matched: `func_00260438` (536 B, `src/cod/00260438.c`, plain C with Lucas's VU0 frame-record form) and `EmClothInit` (3,804 B, `src/cod/002de980.c`, plain C with `extern_jtbl D_0044DDE0`): +4,340 B (`matched_code` 1,693,600 / 2,836,320 = 59.7112%, 9,582 / 10,573 functions).
- Draft improved: `func_0026A018` (`drafts/cod/0026a018.c`, 4 -> 2 off, NM closer candidate). Skipped: `func_001038E0` (dead `childAt` return checks DCE'd).
- Headers & cleanup: added `EmCloth`/`EmClothInit`/`EmClothMove` to `cloth.h`, `func_00260438` to `cEm00.h`, `func_001038E0` to `cEmLinked.h`; dropped duplicate local externs across 9 callers; fixed stale `func_002AC6E0`/`func_002AC878` rows in `progress/retry_after_rules.md` (moved to Section 5 as 2-off NM closer candidates).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail. `session_check` passes (`dual_compiler_regress` passes run alone); `naming_sync` passes; `-Wall` 0 new warnings.

### Batch 248 (Step 1 quick checks + all 13 Step 2a port-list drafts — crossed 60%!)
- Matched (16 functions, +21,952 B; `matched_code` 1,715,912 / 2,836,320 = 60.4978%, 9,599 / 10,573 functions):
  - Step 1: `func_00326370` (20 B, `003260.c`), `func_003781F8` & `func_00378398` (416 B each, `003781f8.c`, `fp_hazard_rules: mtc1`, plain `(int)f`).
  - Step 2a (all 13 port-list drafts): `func_001101A8` (2,424 B), `func_00110B20` (888 B), `func_00115310` (968 B), `SphereTriangle` (564 B, Lucas VU0 frame-record form), `func_00165EB8` (740 B, `as: sn`), `func_001FDEA8` (220 B), `func_00231AC0` (2,620 B, `as: sn`), `func_00233DD8` (1,424 B), `func_0023F028` (1,440 B), `func_00253DE8` (1,636 B), `func_00268068` (924 B, `as: sn`), `func_002873B8` (2,708 B), `func_0028B190` (3,348 B). Deleted all 15 matched drafts.
- Headers: prototypes added to `menuKey.h`, `SndCurve.h`, `cCollisionSolid.h`, `cObjBaseFn.h`, `cEm00Fn.h`, `cGameObjFn.h`, `motion.h` (dropped 18 stale local `SetMotionStep` externs), `player.h`, `cEmManage.h`, `adxsjd.h`, `rand.h`, `cModelFn.h`; retyped `GetSeqSEBase` in `000000.c` and `Add_nullspeed` in `001ee1c0.c`.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (579 externalized tables equal retail). `session_check` passes (`c_flags_necessary` PASS; `dual_compiler_regress` PASSES standalone, 3,814 TUs); `naming_sync` passes; `-Wall` 0 warnings across all 14 new units.

### Batch 249 (Step 2b + Step 2c re-ports — crossed 63.5% & 91.1% functions!)
- Matched (27 functions, +66,820 B; `matched_code` 1,801,764 / 2,836,320 = 63.5247%, 9,636 / 10,573 functions = 91.1378%):
  - Player (`pl00`): `func_0010F720` (1,780 B), `func_00112CB8` (1,392 B).
  - Objects/weapons/Poker: `func_001B4528` (948 B, `as: sn`), `func_001BEBA0` (1,856 B, `as: sn`), `func_001CA238` (912 B, `fp_hazard_rules: sqrt`), `func_001D8480` (1,812 B, `fdiv`), `func_001D94D0` (2,000 B, `fdiv`), `func_001DAEC0` (1,408 B, `as: sn` + `fdiv`).
  - Enemies (`cEm00`, 13 retired/held matches = 46,952 B): `func_001191A0` (1,452 B), `func_0021FD50` (14,112 B!), `func_00224A28` (1,764 B, `as: sn`), `func_002269F0` (2,736 B), `func_00229D08` (1,360 B), `func_0022FAE0` (5,180 B), `func_00232500` (3,400 B, `as: sn`), `func_00243408` (1,432 B), `func_0024C3C8` (5,812 B, `as: sn`), `func_0024DA80` (5,584 B, `as: sn`), `func_0025B158` (1,100 B), `func_0025F1F0` (2,088 B), `func_0026B600` (996 B).
  - Game/font/esp/system/newlib: `func_002A67D0` (1,096 B, `call_loop_pad`), `cMessDrawFont_draw` (1,248 B), `func_002F5588` (312 B), `func_002FD078` (1,204 B, `as: sn` + `fdiv`), `func_00394828` (1,004 B), `__svfscanf` (2,832 B, verbatim newlib `vfscanf.c`). Deleted all 17 matching drafts.
- Headers: updated `cEm00.h`, `cEm00Fn.h`, `cGameObj.h`, `cGameObjFn.h`, `cOmBase.h`, `cOmWeapon.h`, `cDamageUnit.h`, `cPathMover.h`, `pl00.h`, `Poker.h`, `PokerFn.h`, `gameWork.h`, `cCoreSave.h`, `cFont.h` (+ `0013e908.c`), `cMessDrawFont.h` (+ `002b1c80.c`), `cRecordIndex.h`, `espSys.h`, `regTbl.h` (+ `00394dd8.c`), and `newlibStdlib.h` (+ `00150078.c`/`00150048.c`/`0014e598.c` true ANSI C return types).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (649 externalized tables equal retail). `session_check`: `c_flags_necessary` PASS, `units`/`score`/`diff`/`naming_sync` PASS; `dual_compiler_regress --only` PASSES 33/33; `-Wall` 0 warnings across all 27 new units.

### Batch 250 (completed Step 2b + Step 3 families F08/F05/F20 — crossed 64.3%!)
- Matched (9 functions, +10,728 B; `matched_code` 1,825,076 / 2,836,320 = 64.3466%, 9,660 / 10,573 functions = 91.3648%):
  - Step 2b completion (100% of Steps 1 & 2 done): `DogRace_Load` (1,680 B, `001e97b0.c`, `fp_hazard_rules: mtc1`, `as_flags: ["-g"]`), `cSndSeVoice_Play` (1,144 B, `002ce588.c`, `fp_hazard_rules: mtc1`).
  - F08 (1/5): `func_0028CB90` (572 B, `0028cb90.c`, Lucas VU0 `SwingFrame`, `fp_hazard_rules: fdiv`, `extern_jtbl D_00449B70`).
  - F05 (5/5 — entire family matched!): SN C++ units `func_001890B0` (1,316 B, `001890b0.cc`), `func_001902F8` (1,616 B, `001902f8.cc`), `func_00196188` (1,132 B, `00196188.cc`), `func_001977B0` (1,132 B, `001977b0.cc`), `func_001A0E98` (1,356 B, `001a0e98.cc`), all `-f=-fno-exceptions`.
  - F20 (1/2): `func_0012B618` (780 B, `0012b618.cc`, SN C++ `Vec4`, `fp_hazard_rules: fdiv`, `-f=-fno-exceptions`). Deleted superseded drafts `0012b618.c`, `00196188.c`, `0028cb90.c`.
- NM closer candidates logged: `func_0012AC98` (F20 twin, 2 off), remaining 4 F08 (5 off), 4 open F07 (4 off), F19 (2×884 B, exact frame, 2 words off), F06 (4 funcs / 5,528 B, exact 309/309 words & `-0x140` frame on `func_001712C8`, 69 diff insns).
- Headers: updated `DogRace.h`, `cSnd.h`, `cEm00Fn.h`, `pl00.h`, `cOmEffSlots.h`, `cOmBaseFn.h`.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (654 externalized tables equal retail). `session_check` (Docker): all checks PASS including `carve_allowlist`, `c_flags_necessary` (607/605 OK), and `dual_compiler_regress --only` (3/3 `.c` OK); zero warnings across all 9 new units.

### Batch 251 (Step 4 256 B – 1 KB sweep + `vu0.h` `=m` proposal — crossed 64.9% & 91.5% functions!)
- Matched (7 functions, +4,436 B; `matched_code` 1,840,960 / 2,836,320 = 64.9066%, 9,678 / 10,573 functions = 91.5350%):
  - `func_0010C5A8` (904 B, `src/cod/0010c5a8.c`, plain C `cVec.h`, `fp_hazard_rules: sqrt`),
  - `func_001BC300` (568 B, `src/cod/001bc300.cc`, SN C++ `-f=-fno-exceptions`; C baseline 147 vs 142 words, `-176` vs `-0xC0`),
  - `func_00270DB0` (916 B, `src/cod/00270db0.c`, plain C, `extern_jtbl D_00446010`),
  - `func_0028A2E8` (436 B, `src/cod/0028a2e8.c`, plain C),
  - `func_002BD828` (476 B, `src/cod/002bd828.c`, plain C),
  - `func_002DAA40` (680 B, `src/cod/002daa40.c`, plain C, `fp_hazard_rules: sqrt`),
  - `func_00304F80` (456 B, `src/cod/00304f80.c`, plain C, `fp_hazard_rules: fdiv`).
- Proposal added to `progress/decisions_needed.md`: `VU0_VADD_XYZ_IP_TO` / `VU0_VSCALE_XYZ_TO` (`=m` output constraints in `vu0.h`), unlocking 4 exact matches (+3,656 B: F18 `func_002F6740`/`func_002F7918`, F17 `func_001430E8`/`func_001661D8`) and bringing F09 (2×1,544 B) + `func_001F85D0` (572 B) within reach (+7,316 B total).
- NM closer candidates logged: F13 (`func_001C7310`/`cOmSub_setEndPos`, 2 off C), `func_001C86E8` (2 off), `func_00100530` (4 off), `func_001CFE88` (27 off), `func_002FDE60` (exact 157/157w), `func_00123160` (exact 190/190w), `func_002FCD60` (exact 138/138w), `func_001F8AD8` (exact 197/197w), plus `func_001EC540`, `func_0028AE18`, `func_002DACE8`, `func_001B5B30`, `func_002769A8`, `func_00360B18`.
- Headers: prototypes added to `pl00Fn.h`, `cOmDoor.h`, `cEm00Fn.h`, `cCollisionSolid.h`, `espSys.h`; added `func_002DAA40` to `config/symbol_addrs.txt`.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (656 externalized tables equal retail). `session_check` (Docker): all checks PASS including `c_flags_necessary`, `carve_allowlist`, `naming_sync`, and standalone `dual_compiler_regress --only` (6/6 `.c` units); zero warnings on all 7 new units.

### Batch 252 (Step 4 256 B – 1 KB sweep — crossed 65.00% code!)
- Matched (8 functions, +3,516 B; `matched_code` 1,844,476 / 2,836,320 = 65.0306%, 9,686 / 10,573 functions = 91.6107%):
  - SN `FPU_SQRT_S` (zero `-ffast-math`, `fp_hazard_rules: sqrt`): `func_001C86E8` (580 B, `src/cod/001c86e8.c`), `func_002DACE8` (636 B, `src/cod/002dace8.c`). Deleted superseded drafts `drafts/cod/001c86e8.c` and `drafts/cod/002dace8.c`.
  - CRI `cygnus-2.96` (`c_flags_drop: ["-f=-freorder-blocks"]`): `func_003315D8` (284 B, `src/cod/003315d8.c`), `func_00331718` (488 B, `src/cod/00331718.c`, `extern_jtbl D_00453F40`), `srd_exec_hst` (460 B, `src/cod/00331900.c`, `extern_jtbl D_00453F70`), `func_003452D8` (436 B, `src/cod/003452d8.c`), `func_00360950` (340 B, `src/cod/00360950.c`), `func_00360B18` (292 B, `src/cod/00360b18.c`). (6/6 on every no-draft CRI 256–560 B function in `asm/cod/000000.s`!)
- Symbols/config: added `func_00331718` and `func_00360B18` to `config/symbol_addrs.txt`, 8 `!src/cod/...` allowlist lines to `.gitignore`, and 2 jump-table entries (`D_00453F40`/`D_00453F70`) to `config/jtbl_extern_words.txt`.
- NM closer candidates logged: `func_001F00E8` (2 off), `func_002F5020` (exact 193/193w, `$s1`/`$s2` swap), `func_002ADC70` (186 vs 184w), `func_00334310` (2 off), `func_0033A730`/`func_0033A8D0`/`func_0033AA48` (1 off each), `ADXSTMF_SetupHandleMember` (3 off), `func_0033D090` (7 off). Skipped `func_00325C90` (off-limits split problem).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (658 externalized tables equal retail). `session_check` (Docker): 18 pass including `c_flags_necessary`, `carve_allowlist`, `naming_sync`, and standalone `dual_compiler_regress --only` (8/8 `.c` units); zero warnings on all 8 new units.

### Batch 253 (large 716 B – 1,128 B CRI units — crossed 65.8% code!)
- Matched (6 functions, +5,924 B; `matched_code` 1,867,136 / 2,836,320 = 65.8295%, 9,699 / 10,573 functions = 91.7337%):
  - `adxt_stat_decinfo` (1,036 B, `src/cod/0032c5f8.c`), `func_0032FC38` (1,096 B, `src/cod/0032fc38.c`), `func_00337728` (716 B, `src/cod/00337728.c`), `func_00337DE0` (976 B, `src/cod/00337de0.c`), `sfply_ResetHn` (972 B, `src/cod/00358aa8.c`), `func_003670E8` (1,128 B, `src/cod/003670e8.c`, leaf). All `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`.
- Skips & SN C++ measurements logged: `cvt.w.s` skips (`cOmSetParam_setOmData`, `func_0016DC18`, `cCoreSave_translateSaveItem`), split-problem skip (`func_00325C90`), SN C++ NM closer candidates (`func_002FCD60` 7 diff / exact 138w, `func_001EC540` 10 diff / exact 184w).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail. `session_check` (Docker): 18 pass including `c_flags_necessary` (1087s), `carve_allowlist`, `naming_sync`, and standalone `dual_compiler_regress --only` (6/6 `.c` units); zero `-Wall -Werror` warnings on all 6 new units.

### Batch 254 (5 giant 1,188 B – 3,176 B CRI MPEG units — crossed 66.15% code!)
- Matched (5 functions, +9,244 B; `matched_code` 1,876,380 / 2,836,320 = 66.1554%, 9,704 / 10,573 functions = 91.7809%):
  - `mpsdec_DecSysHd` (2,156 B, `src/cod/00367550.c`), `func_00367DC0` (3,176 B, `src/cod/00367dc0.c`, leaf), `func_00369478` (1,188 B, `src/cod/00369478.c`, leaf), `MPV_IsEmptyPpic` (1,340 B, `src/cod/00369920.c`), `func_00372028` (1,384 B, `src/cod/00372028.c`, leaf). All `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`.
- Skips logged: `mpvhdec_DecPscSj` (1,512 B) and `mpvhdec_DecShcSj` (1,728 B) — `movn` start-code skip requires dead store (same blocker as `drafts/cod/0036ae70.c`).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail. `session_check` (Docker): 18 pass including `c_flags_necessary` (723s), `carve_allowlist`, `naming_sync` (9,746 carves / 0 mismatch), and standalone `dual_compiler_regress --only` (5/5 `.c` units); zero `-Wall -Werror` warnings on all 5 new units.

### Batch 255 (5 large 948 B – 2,008 B CRI/MPEG units — crossed 66.70% code!)
- Matched (5 functions, +7,404 B; `matched_code` 1,891,904 / 2,836,320 = 66.7028%, 9,715 / 10,573 functions = 91.8850%; includes concurrent NM-closer matches):
  - `adxstmf_stat_exec` (1,060 B, `src/cod/003284b8.c`, uses `ADXStm.h`/`criAix.h`, zero `goto`s), `func_0032F580` (948 B, `src/cod/0032f580.c`, uses `criAix.h`), `func_00343340` (1,876 B, `src/cod/00343340.c`, uses `mwsfHn.h`), `mpvhdec_DecPscSj` (1,512 B, `src/cod/0036b0f0.c`, uses `MpvHandle.h`/`criAix.h` — unblocked Batch 254 skip without dead store), `parseShc` (2,008 B, `src/cod/0036e380.c`, replaced and deleted `drafts/cod/0036e380.c`). All `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`.
- Symbols/config: added `func_0032F580` to `config/symbol_addrs.txt` and 5 `!src/cod/...` lines to `.gitignore` in address order.
- Skips/waiting logged: `sfmpv_DecodeOneUnit` (waiting `-fno-strict-aliasing`), `sfmpv_DecodeFrm` (2-insn sw/lw swap), `func_00343E28` / `mpvhdec_DecShcSj` / `func_00326890` (retail multi-block R5900 short-loop pad), `func_0032D430` (43 diffs), `ADX_DecodeInfoExLoop` (35 diffs, exact 152w).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (674 externalized tables/constants equal retail). `session_check` (Docker): 18 pass including `c_flags_necessary` (993s), `carve_allowlist`, `naming_sync` (9,757 carves / 0 mismatch), and standalone `dual_compiler_regress --only` (5/5 `.c` units); zero `-Wall -Werror` warnings on all 5 new units. Stopped cleanly after Batch 255 on user request.

### Batch 256 (Step 1: 23 broken drafts fixed + Step 2: RB.1 & RB.2 recovered — 67.5518% code!)
- Fixed all 23 drafts broken by the Dec 3 rebuild on main (`.review/drafts_broke_2026-12-03.txt`) so 23/23 compile cleanly with `-DNON_MATCHING` against main's headers.
- Matched (2 functions, +1,116 B; `matched_code` 1,915,984 / 2,836,320 = 67.5518%, 9,710 / 10,573 functions = 91.8377%):
  - RB.1 `func_002A67D0` (1,096 B, `src/cod/002a67d0.c`, `sn-2.95.3-136`, `call_loop_pad: true`, `extern_jtbl: ["D_0044ADB0"]`; retyped `cCoreSaveData.unkB8C` to `int` in `include/godhand/cCoreSave.h` after verifying all 4 retail users; dropped `GAMEWORK_AT(room)` and simplified `while (--i != -1)`; deleted `drafts/cod/002a67d0.c`).
  - RB.2 `func_00326370` (20 B, `src/cod/003260.c`, `cygnus-2.96`; added `extern int func_00326370(void *rna);` in `include/godhand/adxsjd.h` and matched `PS2RNA_GetNumRoom(int *)`; deleted `drafts/cod/00326370.c`).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (687 externalized tables/constants equal retail). `session_check` (Docker): 20 pass (`c_flags_necessary`, `carve_allowlist`, `compile_units_tracked`, `naming_sync`, `text_coverage`, `tu_complete`, etc.), 0 warn, plus full standalone `dual_compiler_regress.sh` PASS across all 3,900 TUs. Zero `-Wall` warnings on new/touched functions.

### Batch 257 (Step 3: work-only PR cleanup — 67.7386% code!)
- Cleaned all non-off-limits items from `agent_work_order.md` Step 3 (`matched_code` 1,921,284 / 2,836,320 = 67.7386%, 9,717 / 10,573 functions = 91.9039%; includes concurrent NM-closer handoffs `func_0030D358` and `func_0033D090`, whose `symbol_addrs.txt` entries were added):
  - `Dest_ck`: fixed parameter order to retail's `Dest_ck__FPCffT0f` `(from, cur, to, max)` in `include/godhand/angle.h`, `src/cod/002da2d0.c`, 5 matched callers (`001842b0.c`, `001bc300.c`, `001b7ee0.c`, `001bf5e0.c`, `0028e580.c`), and `drafts/cod/001842b0.c`.
  - `Add_nullspeed` (`src/cod/001ee1c0.c`): retyped to `void Add_nullspeed(void *a0)` matching all callers; `func_002873B8` (`src/cod/002873b8.c`): replaced local `absf` with `#include "godhand/angle.h"`.
  - `espSys.h` + `src/cod/002fd078.c`: removed `union` from `espScaleNode` using `espScaleHead` + per-kind record types.
  - `cOmBase_calcParabolaVector` (`src/cod/001b7c48.c`): rewritten in Lucas's frame-record form (`ParabolaFrame`) with raw `vu0.h` macros, dropping private `CVEC_MUL_TO`/`CVEC_DIV_TO` macros and unused `cVec.h`.
  - `func_0039AB20` callers: added `MpegCbError` to `include/godhand/sceMpeg.h` and cleaned `src/cod/003a0e28.c` and `src/cod/0039c390.c`.
- Logged decision row for `func_0016DF38` (`beql` on `idx == 0` at `0x16E2C0`) in `progress/decisions_needed.md`; skipped off-limits PRs (#125–#132).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (690 externalized tables/constants equal retail). `session_check` (Docker): all checks PASS (`c_flags_necessary`, `naming_sync` 9,762 carves / 0 mismatch, `carve_allowlist`, `compile_units_tracked`, `text_coverage`, `tu_complete`, etc.) + standalone `dual_compiler_regress.sh` PASS across all 3,907 TUs.

### Batch 258 (Step 4 closed + 5 SN units — 67.9447% code, 91.9890% functions!)
- Matched (5 functions, +2,960 B; `matched_code` 1,927,128 / 2,836,320 = 67.9447%, 9,726 / 10,573 functions = 91.9890%; includes concurrent NM-closer handoffs):
  - `func_0012B618` (780 B, `src/cod/0012b618.cc`, `sn-2.95.3-136`, `c_flags_add: ["-f=-fno-exceptions"]`, `fp_hazard_rules: "fdiv"`; honest SN C++ block scoping without classes/unions; added prototype in `include/godhand/pl00.h`, updated caller `src/cod/00102a80.c`, deleted `drafts/cod/0012b618.c`).
  - `func_0013D7B0` (740 B, `src/cod/0013d7b0.c`, `sn-2.95.3-136`, `as: "sn"`; prototype in `include/godhand/IDPanelScreen.h`).
  - `func_002A4FD8` (784 B, `src/cod/002a4fd8.c`, `sn-2.95.3-136`, `as: "sn"`; updated `include/godhand/cFont.h`).
  - `func_002D8EB0` (328 B, `src/cod/002d8eb0.c`, `sn-2.95.3-136`; updated `include/godhand/cWorldLight.h`, added `func_002D8EB0` to `config/symbol_addrs.txt`).
  - `func_00317FF0` (328 B, `src/cod/00317ff0.c`, `sn-2.95.3-136`; `vector<void *>::insert_aux`, prototype in `include/godhand/cObjPtrArrayWrapper.h`).
- Step 4 closed: confirmed the 4 `=m` units (`func_002F6740`, `func_002F7918`, `func_001430E8`, `func_001661D8`) do not match with frame-record form without classes (updated `progress/decisions_needed.md`); other 4 banned-form drafts (`adxt_stat_decinfo`, `func_003315D8`, `mpvhdec_DecPscSj`, `parseShc`) have no honest match and stay as drafts. Logged `func_00154A90`/`func_00155358` in `progress/decisions_needed.md`, `func_001CFE88` as NM closer candidate (4 diffs / 130 insns), and skips (`classCFILTER_TAG_Filter_main`, `LightData_Load`, `func_002000F8`).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail via `scripts/container_run.sh` (`QEMU_CPU=pentium3`). `session_check` (Docker): 20 pass (`c_flags_necessary` 490s, `naming_sync` 9,771 carves / 0 mismatch, `carve_allowlist`, `compile_units_tracked`, `text_coverage`, `tu_complete`, etc.), 0 warn + standalone `dual_compiler_regress.sh --only` PASS on all 5 `.c` touched units. Zero `-Wall` warnings on all 6 touched files.

### Batch 259 (Step 5 256 B – 1 KB sweep — crossed 68.24% code & 92.14% functions!)
- Matched (8 functions, +4,528 B; `matched_code` 1,935,608 / 2,836,320 = 68.2436%, 9,742 / 10,573 functions = 92.1404%; includes concurrent NM-closer handoffs):
  - `func_00208858` (904 B, `src/cod/00208858.c`, `sn-2.95.3-136`; uses `player.h`).
  - `Turn_dest_Y` (832 B, `src/cod/002da468.c`, `sn-2.95.3-136`, `as: "sn"`, `fp_hazard_rules: "fdivdep,div1"`; added prototype to `include/godhand/angle.h`).
  - `func_002E9808` (740 B, `src/cod/002e9808.c`, `sn-2.95.3-136`, `as: "sn"`; uses `globals.h`, `drawQueue.h`, `gsPacket.h`).
  - `func_00306D18` (288 B, `src/cod/00306d18.c`, `sn-2.95.3-136`; uses `cVec.h`).
  - `mwsfcre_MallocTab` (356 B, `src/cod/003431d8.c`, `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`; uses `globals.h`).
  - `mwsftag_GetAinfFromSj` (332 B, `src/cod/00347498.c`, `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`; uses `criSj.h`, `criStm.h`).
  - `func_0036EB58` (288 B, `src/cod/0036eb58.c`, `cygnus-2.96`, `c_flags_drop: ["-f=-freorder-blocks"]`; added `seqEndCode`/`secCount` and prototype to `include/godhand/M2vHn.h`, updated `src/cod/0036dff0.c`, deleted `drafts/cod/0036eb58.c`).
  - `_initSeq` (788 B, `src/cod/003a0018.c`, `ee-2.9-991111`; uses `sceMpeg.h`).
- Symbols/config: added `func_0036EB58` (and NM-closer's `func_001DBFB8`) to `config/symbol_addrs.txt`, registered all 8 units in `compile_config.json` and `.gitignore`.
- Drafts/proposals: saved literal-only `drafts/cod/0017dcb8.c` (`cOl21_createShapes`, 716 B) and logged non-const float local question in `progress/decisions_needed.md`.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both match retail (692 externalized tables/constants equal retail). `session_check` (Docker): 20 pass (`c_flags_necessary` 467s, `naming_sync` 9,787 carves / 0 mismatch, `carve_allowlist`, `compile_units_tracked`, `text_coverage`, `tu_complete`, etc.), 0 warn + standalone `dual_compiler_regress.sh --only` PASS on all 9 touched `.c` units. Zero `-Wall` warnings on all 9 touched `src/cod/` units and `drafts/cod/0017dcb8.c`. Stopped cleanly after Batch 259 on user request.

### Batch 260 (work order 1: cMovie_Start's retype)
- Retyped the movie manager: `cMovie` (0x21C) with `cMovieAlloc` in `include/godhand/cMovie.h`, `D_005E79D0` as `cMovie`, `D_005E7E30` as `cMovieTrack[]`; globals.h's `char[]` declarations removed. 22 functions in 21 units retyped onto `cMovie *` / `cMovieTrack *`; every one matches retail (`python3 scripts/count_diff.py <unit> <function>`). No new functions matched; three local inline copies of `cMovieTrack_inUse` and the duplicate `MoviePool` record folded into the header.
- §5 fix: cMovie_Stop, cMovie_GetStatus and cMovie_haltActive take `(cMovie *, unsigned int handle)` and pass both on to func_002B4F98.
- drafts/cod/0030b420.c compiles under -DNON_MATCHING again.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both retail. session_check: 20 pass; dual_compiler_regress is covered by batch 261's standalone run. Decision rows: "cMovie follow-ups after batch 260".

### Batch 261 (work order 3: func_0013DB50 and retail's COL type)
- Retail's `COL` (RGBA, aligned(4), passed by value) in `include/godhand/CustomIDWork.h`, with `COL_FROM_WORD` for constant colours. CustomIDWork's colour fields and SetColorAnimNormal/Sin, func_002D69A8 and ResetColorAnim are typed on it; CustomIDPanel.h's bitfield `CustomIDColor` is gone.
- The CustomIDWork constructor (0x2D5D60) is now `CustomIDWork__ctor`, across symbol_addrs, carved_funcs, its definition and 9 callers.
- 15 units moved to SN C++ for the field-store colour form; 140 functions in 39 units, all matching retail (`python3 scripts/count_diff.py <unit> <function>`). No new functions matched.
- Builds: cold re-split, ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both retail. session_check: 20 pass; dual_compiler_regress passed alone. Decision rows: "COL follow-ups after batch 261".

### Batch 262 (work order 4: heapArena.h prototypes)
- Retail's `cHeap` and its block header `cHeapBlk` in `include/godhand/heapArena.h`, with one prototype each for `_MemoryAlloc` and `cHeap_free` (from `_MemoryAlloc__FUiUiR5cHeap` and `free__5cHeapPv`) and the rest of the heap family; `HeapArena`, `Arena`, `Heap`/`HeapBlk` and `struct node` folded into it. Every local `_MemoryAlloc`/`cHeap_free` declaration removed (70 files); the block-owner read has one form, `cHeap_ownerOf`.
- 89 changed functions in 68 units, all matching retail (`python3 scripts/count_diff.py <unit> <function>`). No new functions matched.
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both retail. session_check: 20 pass; dual_compiler_regress passed alone. Decision rows: "cHeap follow-ups after batch 262".

### Batch 263 (work order 6 and 7)
- func_002873B8: waiting on a shared cEmBase field block so cEma2 can name the base fields it reads (decisions_needed "cEmBase fields for cEma2 (batch 263)").
- drafts/cod/002ac9b8.c retyped to main's `(cIDBaseObj *, cIDBaseEnt *, unsigned short)`; still 137 for 139 instructions (count_diff --variant). No src/ change.

### Batch 264 (pr-pl-throw fix path, steps 1, 3 and 4)
- cGameObj_childAt in cGameObj.h; cOmThrow.h (record plus SetThrow/SetFall typed); pl00.sub6A0 typed `struct cOmThrow *`; func_00110E98 and func_0012B928 typed `pl00 *`. pr-pl-throw is down from six non-upcast casts to one (`(cOmWeapon *)self->sub698`, waiting on sub698's type).
- Builds: ELF `1742f95bef65bdb2…`, r207 `ea59932301345e48…`, both retail. session_check: 20 pass; dual_compiler_regress passed alone. count_diff: 8/8 changed functions match retail.

### Batch 265 (the Poker record fold)
- PokerHandView, PartHolder and SlotObj folded into Poker/BlackJackCard; 12 hand-ranking prototypes and `enum PokerHand` in Poker.h; func_001D9CA0 typed `Poker *`. 13/13 functions match retail (count_diff); both hashes retail; session_check 20 pass, dual_compiler_regress passed alone.

### Batch 267 (work order 1: cIDBase prototypes, func_00164F30's notes)
- One prototype each for cIDBase_initialize/setPackedMessData/restartAnim in cIDBase.h; 63 local declarations gone from 40 units, 4 left in raw units (batch_log). New cCockMess.h and cCockEmBar.h; IdScreen folded into cIDScreen3 (both cCockRader); cIDBaseScreen_init, func_0013ECF0, func_002C8EF8 and cCockItem_LoadTicket typed. func_00164F30: GAMEWORK_AT(flags5E0) with FLAGS5E0_ENEMY_CLIP, fdivdep and as: sn measured (424 and 422 for 425 without them).
- 11/11 body-changed functions match retail (count_diff); both hashes retail; session_check 19 pass, dual_compiler_regress and data_decls passed alone; -Wall 54 to 54, same messages.

### Batch 268 (work order 2: cOl40_stepIdle and the cOl40 merge)
- func_001842B0 renamed cOl40_stepIdle (mode 0 of D_003BDB38); its local cOl40 merged into cOl40.h (dead[7], stage[7], debris[20]); the six part updates, func_00185180 and cOl40_isDead typed on cOl40. 10/10 functions match retail (count_diff); cold build, both hashes retail; session_check 20 pass. Waiting: cGameObjVt slot names; the Mtx/Adjust_theta_vec/CopyVec3 prototype batches come next.

### Batch 269 (Adjust_theta_vec's prototype)
- `void Adjust_theta_vec(float *p)` in angle.h (retail Adjust_theta_vec__FPf); 45 local declarations gone, 13 cVec call sites pass `&v.x`. 12/12 body-changed functions match retail (count_diff); both hashes retail; session_check 20 pass; -Wall 27 to 27, same messages.

### Batch 270 (CopyVec3ToField30_147C40's prototype)
- Prototype in mtx.h; 24 units lose their local declaration. 33 stay local: 32 raw debris-loop units would gain 45 incompatible-pointer warnings, so the debris-record family batch comes first. Both hashes retail; session_check 20 pass, dual_compiler_regress passed alone; -Wall 29 to 29.

### Batch 271 (nm_handoff.py on the volume layout)
- nm_handoff.py runs inside the container through scripts/container_local.sh (refuses on the host), never calls container_run.sh, reads compile.py's flag sets with ast, and keeps its probe and journal in progress/nm_work/handoff/. func_001329C0 handed off with it: matches retail, both hashes retail inside the container, session_check 20 pass.

### Batch 272 (work-order item 3)
- ReleaseObj(cObj *) prototyped in cObj.h and cOmBase_dieCommon(cOmBase *) in cOmBase.h: 24 local declarations dropped, 73 trampolines typed, ReleaseObj's and dieCommon's definitions typed. func_001C8930, func_001C86E8 and func_001C8DD8 are on cOmThrow (retail phase table D_003BDE50 belongs to cOmThrow); FPU_SQRT_S kept (__builtin_sqrtf is 102 for 95 instructions). Both hashes retail, -Wall 59 -> 58 on the 38 files.

### Batch 273 (work-order item 4)
- func_002A67D0 is on main's cGame (step, unk002, unk003 named at 0x001..0x003); six local externs moved into cDvd.h, cSnd.h, cIDManager.h, cDataManager.h and cWorldLight.h; the two remaining casts have reasons. cCoreSave.unkB8C stays int (unsigned is 275 for 274 instructions). Both hashes retail, -Wall 8 -> 8.

### Batch 274 (work-order item 5)
- ADXSTMF_SetupHandleMember prototyped in ADXStm.h; the stream pool D_003D04D0 is `ADXStm[40]` everywhere (Obj3290Ent view dropped, four `char[]` declarations gone); the two create functions typed on ADXStm. Both hashes retail, -Wall 4 -> 3.

### Batch 275 (work-order item 6)
- mwsfcre_MallocTab, func_00344568 and func_00343340 are on mwsfd.h's MwsfdHn (creator fields named there; MwsfdHnCre and MwsfCre views dropped); MwsfdCrePrm is in mwsfd.h; tab is `void *[16]` through SFD_SetMpvParaTbl. Both hashes retail, -Wall 7 -> 7.

### Batch 276 (work-order item 7)
mwsftag_GetAinfFromSj, MWSFTAG_UpdateTagInf, MWSFTAG_SetAinfSj and MWSFTAG_ClearUsrSj typed on MwsfHn; the tag words 0x17C..0x1A0 named in mwsfHn.h (SjChunk usr, SjTagRec ainf); three prototypes in mwsfHn.h. All four match retail; both hashes retail; session_check 20 pass, 7 skip.

### Batch 277 (work-order item 11)
func_00306D18 and func_00306F88 typed on espSys.h's espMemNode (now all 0x18 bytes) and a new espMemPool (head checked against ESP_MEM_HEAD_OFS); prototypes in espSys.h; the inlined operator= commented. All match retail; both hashes retail; session_check 20 pass, 7 skip.

### Batch 278 (work-order item 12, part 1)
D_00583F20 is a cDvd in cDvd.h (38 local declarations gone); cDvd gains state/timer (00139910.c's cDvdState folded in); eight cDvd prototypes from retail's exports (ReadAlloc with void **outBuf); 57 local function declarations dropped; call sites typed or given reasoned casts. 268 functions in 56 units match retail; both hashes retail; -Wall 140 -> 137; session_check 20 pass, 7 skip.

### Batch 279 (work-order item 12, part 2)
D_00752C00 is a cTaskManager (cTaskWorkRef and cMcTaskRef folded); cTaskWork names fn/arg/kind (TaskFnWork folded); cTaskManager_execute, cTaskWork_exit, func_002D5890 and cSnd_LoadStartupBanks prototyped and typed; 24 local function declarations and 12 global declarations dropped. 302 functions in 73 units match retail; both hashes retail; -Wall 112 -> 111; session_check 20 pass, 7 skip.

### Batch 280 (work-order item 12, part 3)
D_003C3BC8 typed `char *[]` in globals.h (local declaration and two casts gone); func_0030D358's comment moved above it; the extern_jtbl reason logged. Both functions match retail; both hashes retail; session_check 20 pass, 7 skip. Item 12 done except the D_003C2380/D_003C23A4 families.

### Batch 281 (work-order item 16, part 1)
ColiseumEmDisp (the coliseum pick screen's display) gets its own header, folding three local views; SetCustomIDDispOneOrAll_1F4778, func_001F4928, CustomIDWork_placeByIndex, func_001F5650 and func_001F4CA8 typed on it, SetCustomIDDispOneOrAll_1DD258 on Poker, func_002D65F8 on CustomIDWork (CustomIDObj.uv). 77 functions in 13 units match retail; both hashes retail; -Wall 40 -> 8 (001f5650.c's 32 gone); session_check 20 pass, 7 skip.

### Batch 282 (work-order item 16, part 2)
The 15 enemy-file warnings (0x277000-0x281000): `cEm00 *` upcast to cObjBase/cModel at the calls, with reasons. 5 functions match retail; both hashes retail; -Wall 15 -> 0; session_check 20 pass, 7 skip.

### Batch 283 (work-order item 16, part 3)
00281968.c's four enemy upcasts; func_001FD9D8's box vectors as cVec in 00188b50.c and 00193550.c; cModel_getMeshPtr prototyped in cModelFn.h (definition includes it). 8 functions match retail; both hashes retail; -Wall 14 -> 0; session_check 20 pass, 7 skip. A -DNON_MATCHING sweep of all 480 drafts found 4 broken by batches 272-279 (logged for the NM closer).

### Batch 284 (work-order item 16, part 4)
cTaskWork_sleep prototyped in cTaskWork.h from retail (sleep__9cTaskWorkUs), with its definition typed and 13 local declarations gone; operator new (func_0030F550) prototyped in heapArena.h. 78 functions match retail; both hashes retail; -Wall 28 -> 24; session_check 20 pass, 7 skip, and dual_compiler_regress passed alone.

### Stopped after batch 284 (14 Dec)
Resume at item 16's remaining rows; the list is in batch_log.md under "Stopped here".

### Batch 285 (targets_2026-12-14 items 1-2)
func_0016C730 redone in the #192 form (as sn, fdivdep, two extern jump tables): draft drafts/cod/0016c730.c, 1340 for 1337 instructions (count_diff.py), marked NM closer candidate; it waits on cRecordIndex.h (#187/#192). Exact-copy pairs F5, F8 and F14 skipped with reasons. Nothing registered.

### Batch 286 (targets_2026-12-14 item 3, part 1)
Giants: func_002022D0 waits on two cEm00.h decisions (SET_EM_DATA at 0x1620, the #166 growth). func_0020A178's draft compiles again with main's names, at 2646 for 2644 instructions, and is marked NM closer candidate. func_00260B30 waits on the #166 growth. func_001C0678 has a new SN C++ draft (drafts/cod/001c0678.cc) at 1709 for 1684 instructions; its only remaining gap with `as: "sn"` is the cross-jump that shares step 5's fade with step 12's, so it's an NM closer candidate. func_002508D8 has a new SN C++ draft (drafts/cod/002508d8.cc), now 2 words differ (of 1510): the order of two argument loads for capVu0Atan2, which only a local that renames a value fixes. It's an NM closer candidate and waits on Em_endFlinchDown moving to cEm00.h. func_00218C48 has a new plain C draft (drafts/cod/00218c48.c) at 1391 for 1395 instructions; the four missing words are the sqrt/fdivdep hazard nops, which no count_diff host has. With them it's the same length and 111 words off, nearly all in how the end-of-slide arms share their tails. It's an NM closer candidate and waits on a cVec at cEm00 0x5E0. func_00208BE0 has a new SN C++ draft (drafts/cod/00208be0.cc) at 1374 for 1381 instructions. It waits on two blockers that neither language clears on today's headers: in C++ the mode's update-method entry goes to the stack (retail keeps it in a register, as C does), and in C the final block's vectors don't reuse the earlier slots as retail's do. cEm00.h gained 16 named fields from that draft, checked by offset. All figures are from count_diff.py. Nothing registered.

### Batch 287 (targets_2026-12-14 item 4, part 1)
Drafts on the "doesn't compile" list brought back to compiling under NON_MATCHING with main's names (EM_RES, seqFlags, unk56E, pl00 catch fields, the cVec macros that left main, the Fn headers): 18 of the 77 compiled at the batch's check, then 001c3778 and 001c3988. func_00245A18 matches retail but has identical if-arms (banned), so it stays a draft. Nothing registered.

### Batch 288 (targets_2026-12-14 item 4, part 2)
F18 (ObjTrans 149 for 152, func_0030F8B0 116 for 121) and F10 (Slot2_Execute 254 for 246, func_001DFDE0 276 for 268) compile; func_001E33B0 too (165 for 160). Slot1.h names its padding (endFlag, atId, markSel, seStart, ui, debugRow, debugReel); both hashes retail; session_check 20 pass, 7 skip, dual_compiler_regress alone passes. Slot1's reel retype and three prototype/type questions went to decisions_needed.md. Nothing registered.

### Batch 289 (targets_2026-12-14 item 4, part 3)
Five "conflicting types" drafts moved onto main's prototypes and compile: func_00155800 156 for 167, func_0012A3C0 100 words differ (of 109), cEmManage_GetTargetNear 383 for 385 and sfxzmv_GetZfrmInf 29 for 32 (both NM closer candidates), func_003099D8 134 for 149. func_00291010 waits on an unnamed vtable slot. Nothing registered.

### Batch 290 (targets_2026-12-14 item 4, part 4)
The parse-error drafts compile: Sftim_setTimecode 47 words differ (of 61), func_00352AA0 64 for 62, SftimHn_recordLastFrame 13 words differ (of 81), ADXB_ExecHndl 49 words differ (of 58), func_00332178 101 for 102 (NM closer candidate, now on IopXfer.h), sceFsInit 17 words differ (of 130). Nothing registered.

### Batch 291 (work order list 1, D-021 skips under 1 KB)
func_001CFE88 matched and registered as a C unit (src/cod/001cfe88.c, fp_hazard_rules fdiv; the same source as .cc gave the same figures, so no C++). Prototype in cOmWeapon.h. Both hashes retail; session_check 20 pass, 7 skip, dual_compiler_regress passes alone. NM closer candidates with count_diff figures: func_0017C028 220 for 221, func_002BC0F8 51 words differ (of 222), func_002FDE60 94 words differ (of 157). func_001A9210 waits on func_0017C028. Next: func_0015C928.

### Batch 292 (work order list 1, D-021 skips under 1 KB, continued)
func_0015C928 matched and registered as a C unit (src/cod/0015c928.c, fp_hazard_rules fdiv); prototype in drawPrim.h. MtxInitRotVec's prototype added to mtx.h and seven units' local externs dropped (two drafts fixed for it); 001169d8.c's local func_001CFE88 extern dropped for cOmWeapon.h and still matches. Both hashes retail; session_check 20 pass, 7 skip, dual_compiler_regress passes alone. NM closer candidate: func_001EC540, 10 words differ (of 184). The closer took the other under-1 KB functions; func_001F00E8 is next.

### Batch 293 (closer handoff func_001CCA08; cGameObjVt lockOn typed)
func_001CCA08 registered as an SN C++ unit (src/cod/001cca08.cc) from the closer's match, with cOmWeapon.h's speed and orbit fields; cGameObj.h's lockOn slot returns cVec *. Both hashes retail; checks on batch 294's tree, which holds every batch 293 change.

### Batch 294 (work order list b: func_0026BEF0)
NM closer candidate: func_0026BEF0 (drafts/cod/0026bef0.cc, SN C++), same size as retail with 38 instructions different; count_diff via borrowed units gives 1795 for 1796 (C++, no `as: sn`) and 1790 for 1796 as C. cEm00.h's func_0026BEF0 takes `unsigned int arg`; rand.h declares irand. Both hashes retail; session_check 20 pass, 7 skip, dual_compiler_regress passes alone. Next: func_00300EF8.


### Batch 295 (work order list b: func_00300EF8)
NM closer candidate: func_00300EF8 (drafts/cod/00300ef8.cc, SN C++), 1566 words against retail's 1574; count_diff via 001cca08.cc's settings gives 1559 for 1574. func_002E4E70 waits on the div.s pair. Both hashes retail.

### Batch 296 (work order list b: func_00234D30)
func_00234D30 matches in src/cod/00234d30.c (SN C, fdiv, three extern jump tables). Rnd, func_00274FE8, func_00129718, func_0026F1D8 and func_00271298 are prototyped in rand.h, motion.h, pl00.h and cEm00.h, with every local declaration removed; the unsigned-divide and unsigned-switch sites cast to unsigned int. Both hashes retail; session_check 20 pass, 7 skip, dual_compiler_regress passes alone. Next: func_00307B28.

### Batch 297 (work order list b: func_00307B28, func_00108AB0)
func_00307B28 (945 for 946 instructions) and func_00108AB0 (14 words differ of 925) are NON_MATCHING drafts for the NM closer. pl00.h, gameWork.h and cScenario.h name the fields func_00108AB0 reads, with offset checks; both hashes retail after the full build.

### Batch 298 (1 KB+ list: func_002F8F30)
func_002F8F30, the esp ring's draw, is an SN C++ NON_MATCHING draft (858 for 874 instructions); C can't give retail's shared slot at 0x70. Next: func_00253048.

### Batch 299 (1 KB+ list: func_00253048, func_001B27A8, func_00139FF8, func_0022CBC8, func_0026F478, func_0022E9E8)
Six NON_MATCHING drafts for the NM closer: func_00253048 6 words differ (of 872), func_001B27A8 868 for 871, func_00139FF8 863 for 867, func_0022CBC8 860 for 859, func_0026F478 817 for 825, func_0022E9E8 826 for 812 (count_diff on borrowed units). cEm00.h names unk17C2, cEmManage.h unk59C; new cOm81.h. Both hashes retail; session_check 20 pass, 7 skip, dual_compiler_regress passes alone.

### Batch 300 (1 KB+ list: func_001311A0)
func_001311A0 is an SN C++ NON_MATCHING draft (785 for 795 instructions); C's frame is 0x230 against retail's 0x180. cGrid.h names radius, unk104, bodies, and cCollisionScrollSolid's ids and idNum, with offset checks. Both hashes retail; session_check 20 pass, 7 skip; dual_compiler_regress not run alone for this batch. Stopped here; next: func_001CBA28.

### Batch 301 (func_001311A0 -Wall; 1 KB+ list: func_001CBA28)
func_001CBA28 matched as plain SN C (src/cod/001cba28.c, fp_hazard_rules fdiv, three extern_jtbl tables); count_diff: matches retail. drafts/cod/001311a0.cc compiles clean with -Wall -Werror. Both hashes retail; session_check 19 pass, 7 skip; changed_checks 1 unit, rc 0.

### Batch 302 (1 KB+ list: func_0023FA88, func_00240548; two NM closer candidates)
func_0023FA88 and func_00240548 matched as SN C++ units (src/cod/0023fa88.cc, src/cod/00240548.cc, -f=-fno-exceptions, extern_jtbl tables); count_diff: both match retail. Their self-checked copies of ret use an always-true `if (r != 0)` that cc1 removes, listed as steering with the clean forms' figures (8 of 688 and 12 of 662 words differ). Both hashes retail; session_check 19 pass, 7 skip; changed_checks 2 units, rc 0. NM closer candidates: func_002E4280 (755 for 763), func_00136A88 (759 for 761). func_0012FC20 waits on #201.

### Batch 303 (1 KB+ list: func_001CA5C8)
func_001CA5C8 (the thrown weapon's flight out and back) matched as an SN C++ unit (src/cod/001ca5c8.cc, -f=-fno-exceptions, fdiv, extern_jtbl D_0042A280 D_0042A2A0); count_diff: matches retail. cOmWeapon.h names 0x680 throwerDist, with an offset check. Steering with figures in batch_log.md: two frame-only `spare` locals (7 and 41 words), the two-arm give switches (646 for 665), a unit-local cVec_lengthSq inline (72 words). -Wall: two "unused variable" warnings, both from the spare locals. Both hashes retail; session_check 19 pass, 7 skip; changed_checks 68 units, rc 0.

### Batch 304 (1 KB+ list: func_002F8570)
func_002F8570, the esp36 update, is an SN C++ NON_MATCHING draft for the NM closer (628 for 624 instructions): four divides retail leaves bare, three compare pads across a label, and the loop's registers. New include/godhand/esp36.h for its record. cObjBase_KageDraw is a NON_MATCHING SN C++ draft, not close (596 for 606 instructions, frame as retail). Next: func_00107360.

### Batch 305 (func_0020A178's cEm00.h fields)
cEm00.h splits 0x1718, 0x17A4 (hitPowerSum), 0x17B4 (hitPower), 0x17BD, 0x1866 and 0x1940 out of padding and types 0x17CA short, each with an offset check; func_0020A178's draft reads fields instead of EM00_* offsets and loads hitFlags through a long (lwu). Draft still 2646 for 2644 instructions. Both hashes retail; changed_checks 378 units, rc 0. Next: func_00260B30.

### Batch 306 (func_00260B30)
cEm00.h names the two attack settings at 0x1870 as `cEmAtkParam atk[2]` (setup, power, kind, unk0C, unk10, from what func_00260B30 does with each), with offset checks; the three store helpers in 00138528.c use the fields and still match. func_00260B30 is a NON_MATCHING draft (1762 for 1800 instructions), blocked on tooling: mixed div.s pads and cvt.w.s. Both hashes retail; session_check 19 pass; changed_checks 378 units, rc 0. Next: func_00218C48.

### Batch 307 (cEm00 0x5E0 as a cVec)
cEm00.h's 0x5E0..0x5EF is one `cVec unk5E0` (offset checks on it and timerA); func_00114AC0 takes `pl00 *` (pl00.h gains `cVec unk1590`, checks on it and unk15B0); 00252070.c reads the field instead of a raw offset. All three still match. func_00218C48's draft uses the field: 1391 for 1395 instructions. Both hashes retail; session_check 19 pass; changed_checks 475 units, rc 0.

### Batch 308 (func_00231300)
func_00231300 matches (new unit, cmppad): sn-cc-wrap.py's cmppad now pads just before the bc1*, after any label, as retail does (tooling PR candidate, issue first). func_0026A638's draft compiles and is 123 for 127; func_0024BB68 reached its cap; func_002C5EA8 waits on cvt.w.s, func_001321D8 on #201, func_0025FE30 on the short-loop pad. Both hashes retail; session_check 19 pass; changed_checks rc 0.

### Batch 309 (cSndSeVoice_Setup, cScrSpriteDraw_drawRectLine)
cSndSeVoice_Setup and cScrSpriteDraw_drawRectLine match (new units; drawRectLine with fp_hazard_rules mtc1 and one jump table); func_002CBD10 takes `cSnd *` with its prototype in cSnd.h. espSpawn gains espNo, radius and speedScale, espEmitter.rec points to it, and func_00304F80 is typed on them; cObjGround's ground word is a word/byte union with GROUND_ON and GROUND_FADE, and 002e6868.c uses the header. All still match. Correction: the cvt.w.s "blocker" was a disassembly label; func_00260B30's conversions already match. Both hashes retail; session_check 19 pass; changed_checks 441 units, rc 0.

### Batch 310 (func_002FD078 on espSpawnNode)
func_002FD078 is typed on espSpawnNode (key, keyPrev, time and their offset checks in espSpawn.h); espSys.h drops the six espScale* types for ESP_ANIM_KEYSCALE. Still matches. Permuters for func_0026A638, func_00218C48 and func_001646C0 stopped, best outputs saved under progress/nm_work/s1221m/. Stopped here at Jon's request. Both hashes retail; session_check 19 pass; changed_checks 27 units, rc 0.
