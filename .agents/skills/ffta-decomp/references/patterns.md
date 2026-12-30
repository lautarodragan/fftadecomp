# Pattern lookup and counterexamples

These consolidate historical source-shape observations. The stated result is an
observation for that original function, not a current integration status or a
universal compiler rule. Transfer only after checking the original site's ABI,
objects and effects. Keep measured output effects distinct from pass-traced causes.

## Widths and physical layouts

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| A 70-byte record stride | Is the actual record packed? The pinned backend rounded an ordinary 70-byte struct to 72 in a synthetic probe | Do not add guessed packing to unrelated objects |
| Packed 10/10/11/11/11/11-bit fields crossing bytes; 0x12EBD0, 306-byte local exact observation | Recover bit positions, assignment order and untouched bits before representing the fields | Ordinary u16 flags needing LDRH/STRH are not logical bitfields |
| Raw bits 2..4 tested with AND 28 | Preserve a raw masked value | Extracting a shifted three-bit logical field changed the loop shape |
| Independent scalar OUT addresses | Keep independently observed stack objects distinct | A genuine pointer-indexed array must remain an array |
| Signed operands normalized before arithmetic; 222-byte value classifier | Give each real sign-extension its observed definition point, then wrap the result | Casting only the final result or adding arbitrary temporaries did not express those lifetimes |
| Word and halfword views of one slot range at word stride | Confirm an overlapping view and dynamic-reference alignment before using it | A cast is not proof of overlap, stride or extent; early base locals changed tails |
| 0x081023E8 (1,886 B): three stack points passed by address; the original stores two of them with word read-modify-writes (`str x \| (y + 56) << 16` to the first word, `ldr; ands 0xffff0000; orrs z; str` for the second) and the third with plain strh | A `struct { u16 x, y, z; }` local is 8 bytes and word aligned (agbcc's 32-bit structure size boundary), so its mode is DImode: written field by field (`first.x = ...; first.y = ...; first.z = ...;`) it lives in a register until its address is taken and the halfword stores become and/orr merges. The strh point is written through a pointer (`Point *p = &from; p->x = ...`), which keeps it in memory. A readable rewrite of the transliterated merges: 426 -> 235 | Writing the third point directly also gives merges; an ordinary 6-byte-looking struct needs no `aligned` attribute for this |

## Captures, reloads and ordinary RAM

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| Destination captured before helper; live context read afterward; 204-byte cancellation | Keep captured destination and post-call context distinct | Caching every root or globally making it volatile changes memory observations |
| Source bytes loaded after helper, before destination address; 114-byte coordinate copy | Separate the copy's actual new definitions from prior command operands | Merely moving loads while reusing an earlier carrier still failed |
| One post-helper u16 flags RMW in ordinary RAM; 0x1322B0, 138-byte local exact observation | A typed field RMW preserved the observed load/OR/store | Explicit volatile snapshots added reads; reversed OR operands were identical. Not transferable to MMIO/asynchronous state |
| Sequential threshold calculations share scratch but context survives calls; 0x1326AC, 552-byte local exact observation | Preserve each computation's lifetime and callback-visible reload sites | Declaration permutations and qualifier changes alone repeated output |
| Byte counter update after a helper; opposite category scan directions | Preserve the actual byte store, wrap direction and post-sound reload | A generic modulo helper or copied sibling bounds can change behavior |
| Two branches pass x/y to one call in the same callee-saved registers; 0x0804C044 cursor tail | Assign the coordinates to the same locals in both branches before the call | Passing the field reads directly as arguments put them in r1/r2 and shifted every later allocation (73 -> 21 differing bytes when fixed) |
| Post-call `p->f = helper(p->f)` where the original reloads the root into the register that then holds the field address (LDR r4,[r4] / ADDS r4,r4,rN); 0x0804C044 | Read the root into a block-local pointer for that one statement | Writing it through a function-scope `u8 *` or re-using the long-lived root local kept a separate temporary (7 -> 2 differing bytes) |
| Two searches share one stack slot and each result is re-read sp-relative after its call (`ldr r2,[sp,#12]`), while the candidate keeps the slot's address in a callee-saved register and reads through it; 0x08098E7C | Are the searches inline helpers with their own local search struct (as 0x08098A88's `object_at`)? An inlined local gets a temporary slot that the next expansion reuses, in expansion order after the caller's arrays, and its address pseudo dies with the helper | One function-scope `search` (or a `query` pointer to it) kept the address live across the first call; inline helpers with the caller's array still in function scope put the slot after the array (sp+56) |
| A large constant passed to two calls in a row (allocate 0x15C4 bytes, then clear 0x15C4 bytes) is loaded from the pool again for the second call, where the candidate keeps it in a callee-saved register across the first call; 0x080B3150 (540 B, previously register-pinned) | Is the second call an inline helper taking the size as a parameter (`ClearAllocation(work, sizeof(*work))`)? Then the constant reaches the call through the helper and is not CSE'd with the first argument | Writing both calls directly, a callback local, `u16`/`s32` prototypes and a literal kept it in r8; an inline that also allocated and returned the pointer fixed the constant but split the pointer into two pseudos (a spill) |
| A byte field stored and immediately re-read (`strb r1,[r0]; ldrb r1,[r0]`) with its address formed after a call; same function | Does a helper return the count that the caller stores (`work->second_count = CollectActors(...); count = work->second_count;`)? | Passing `&work->second_count` into the helper formed the address before the call and stored through it |
| A byte stored and immediately re-read (`strb r0,[r6]; ldrb r0,[r6]; lsrs r0,#6`) where the candidate tests the stored value instead (`lsls #24; lsrs #30`); 0x0806F994 | Is the re-read assigned to a u8 local before the test (`updated = cells[i]; if ((updated >> 6) == k)`)? The promoted local expands as one `zero_extend:SI (mem:QI)`, which CSE1 leaves as a load; `(cells[i] >> 6)` in the condition expands a QImode copy that CSE1 replaces with the stored register. Found by a bounded permuter run (89 iterations) | Volatile on the re-read or the cell, a packed 6/2-bit bitfield union, `do { } while (0)` around the increment and every pointer spelling of the same expression kept the forwarded value |

## Address definitions and linkage

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| Table base and field offset retained as separate definitions; 228-byte descriptor | Bind the verified object symbol and use its actual typed field | Numeric macros and inline accessors can still fold base+offset |
| Narrowed ID scaled before record base is loaded | Keep scaled offset, record pointer and field access at their own definitions | Correct symbol linkage alone can fix the literal but leave wrong lifetimes |
| Post-selection definition record feeds a second table | Materialize the actual record at its observed point | Two names for an identical expression do not create a phase boundary |
| Two verified helper aliases fixed a 584-byte derived-flags candidate to 572-byte exact | Check target, mode, prototype and direct/indirect call form before tuning syntax | Declaration-only bindings are not helper implementations or instruction ASM |
| Function with the same opcode skeleton as an accepted module (opcode-byte SequenceMatcher over modules of similar size; `tools/find_opcode_siblings.py`) | Start from the sibling source and change only the observed differences; 0x08040B70 (460 B) matched first try from 0x0803FF9C; 0x080154D8 (720 B, no prior candidate) from 0x08015110 (77%) in two edits; 0x0801F2EC (332 B) by copying 0x0801F1A8's (80%) statement-per-partial byte assembly | A 52% sibling (0x0813B6A4 for 0x0804C044) still needed its forced registers re-chosen |
| 0x08A39458 (672 B, IWRAM OAM writer): a long register-allocation tail (wrong frame size, stream/entry/x-byte registers) after the control flow already matched | Is there a matched *upstream* sibling that reads the same data? shubshub's 0x08A3915C (`append_pieces`) gave the types: a packed piece union read through bitfields, a packed u16 header, a `volatile` OAM union with u32 bitfields (dead `ldrb`/`ldrh` before each whole-unit store), `s16` coordinates with `px |= 0xFF00`. Written that way it was exact on the first compile, and the same types turned the register-pinned 0x08A38FC8 into plain C (its header pointer `volatile`: read three times) | Local shape fixes (`goto` loop, `(s16)px \| -256`, `entry = stream` copies) each fixed one symptom and moved another; source-level priority games for the global allocator converged slowly |
| 0x08FE1EC8 (60 B): two words of one register block read through one pool word (`ldr r0,=0x09FE213C; ldr r2,[r0]; adds r0,#4; ldr r0,[r0]`) where the candidate loads the block's base and uses `[r0,#60]`/`[r0,#64]` | Is the block read through its integer address (`((u32 *)0x09FE2100)[15]`)? CSE then derives the second constant address from the first; an `extern` array symbol is loaded as its base and indexed | Exact on 0x08FE1EC8 only; the matched siblings of the same program read the block through the array symbol with variable indices |
| 0x08FE176C (164 B): `x \|= 1` on a halfword global comes out `ldrh r1; movs r0,#1; orrs r0,r1` (the result in the constant's register) where the candidate has `ldrh r0; movs r1,#1; orrs r0,r1` | Is the global struct-typed (`extern struct { u16 bits; } g; g.bits \|= 1`)? A field of a struct-typed global ties the OR's destination to the constant; a scalar `u16` global ties it to the loaded value | Observed in a probe and in this function (now exact, src/engine/08fe176c.c) |

## CFG, returns and loops

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| Discrete statuses 1/2 and 3/4 with distinct effects; 592-byte mission operation | Preserve grouped switch cases and nested dispatch | Equivalent range predicates changed CMP/branch shape |
| Branches enter MOV-result before a common store; 688-byte continuation | Map exact incoming instruction and definition | Treating the target as the following store omitted a state assignment |
| Predicate has full-word 100/0 return joining in r0; 22-byte callbacks | Reconstruct helper-result test and shared physical return carrier | Early returns also match some siblings; one spelling is not universal |
| Scan cursor dies on success but found record survives unlink/calls | Separate real cursor, found snapshot and subsequent ordinal | Renaming pointers with identical definitions coalesced to the same output |
| Scaled ordinal became a second pointer in loop optimization | Inspect induction rewriting and later uses | One 154-byte effect grew to 160 when a continuation moved; this is unresolved evidence, not a fix |
| Several distinct stat blocks have no original backward edge | Retain per-stat fields, widths and narrowing sites | A generic loop merges site differences and can change signed clamp behavior |
| 0x0804DF08 (254 B): in a loop, one pointer is recomputed each pass (`lsls; adds`) while a neighbouring offset is strength-reduced | Is the pointer assigned twice in the loop body (`p = base; p += i;`)? A register set twice is not a giv, so loop.c leaves it alone; the `.loop` dump lists each giv and whether it was reduced | `&base[i]`, pointer casts, `int`/`u32`/`u8` indices and while/for spellings all reduced it (or nothing); not yet whole exact |
| A loop's exit test sits at the top in the original (entry falls into it, the back edge jumps to it), but the candidate moves it to the bottom | `expand_end_loop` (stmt.c) rotates a loop whose first insns end in a jump to the loop's own end label (`break`, a `while` condition); a `return` jumps to the function's return label and is not rotated. 0x08A39458's capacity test is `if (count >= capacity) return count;` at the top of the `for` body | `break` at the top of a `do`/`for` body was rotated, and jump threading then skipped the copied test on entry |
| A loop-invariant bitfield insert value (`(mosaic & 1) << 4`) hoisted to a stack slot in the original but recomputed in the loop by the candidate (frame 8 bytes short); 0x080018A0 | Does an earlier byte AND in the loop body use the same constant in QImode (`(record[3] & 1) << 8` with a u8 operand)? CSE gives the later AND that QImode constant register, which loop.c sees as set inside the loop, so the AND is not invariant (the `.loop` dump lists it as a biv). Reading the byte into a `u32` local first made the frame and size match | Not yet whole exact (106 instructions, register choice); the permuter's equivalent hint was `new_var = 1; ... & new_var` |
| 0x08FE176C (164 B): a retry loop whose address arithmetic (`mov r0, ip; adds r0, #202`) and compare constant (`ldr r0, =0xEFFF0000`) are recomputed on every pass, where the candidate's loop has them hoisted | Is the loop a `goto` loop? loop.c only optimizes loops that the front end marked (while/for/do); a label-and-goto loop keeps its invariants inside. A halfword compared after it is stored (`g = *(vu16 *)p; if (g != K)`) gives the original's `lsls #16; lsrs #16` (CSE forwards the stored HImode value) | With the goto loop the candidate came to 9 differences; wrapping the function body in `do { } while (0)` (a no-op, found by the permuter; possibly a statement macro) brought it to 2 |
| 0x08FE24B4 (352 B) and 0x08FE176C (164 B): a work-area base and a neighbouring value come out in each other's high registers (r8/ip), or a field's address folds to a pool word in one block and stays base + offset in another | Is the area addressed through an integer pointer (`(Work *)0x09FE2000`) rather than an `extern` struct symbol? CSE folds integer bases differently from symbols, which also changes the allocation priorities. Both functions went exact this way (0x08FE176C also needs its body in a `do { } while (0)` statement) | 0x08FE1B04's PC/instruction swap did not change with integer addresses for its register block |
| 0x08FE211C (308 B): a counter kept in a stack word that is stored and reloaded on every pass through a pointer in a register (`mov r6, sp; ldr r0,[r6]; ... str r0,[r6]`) | Does an inline helper update the caller's local through a pointer parameter (`count_banks(&size, ...)` with `*size += step`)? | Exact on the flash probe; a plain local stays in a register |
| 0x08FE211C: a found flag tested twice, the second time as a constant (`ldr r0,[r6]; cmp r0,#0; beq; movs r0,#1; cmp r0,#0; beq`) | Does an inline helper return `x ? 1 : 0` to an `if`? `if (x) return 1; return 0;` and `x != 0` give the neg/orr form or a single test | Exact on the flash probe |
| 0x08FE2250 / 0x08FE2380 (302/308 B): a status halfword cleared and then written and read back at `[sp]` on every poll | Is the status a `volatile u16` local? | Exact on both flash erases |
| 0x08FE1FCC (44 B): a leaf with a conditional branch that returns with `bx lr` and saves nothing | Nothing in agbcc -O2: every pinned-agbcc module with a branch in a leaf pushes lr (thumb_far_jump_used_p's false positive). The function needs another compiler; it is left for a profile decision | Do not search compilers for it |
| Code that runs after a search loop (the dispatch and `return 1`) sits *before* the loop in the ROM: entry `b.n` forward to the loop at the bottom, the loop's increment falls into its body, and a hit jumps back up (0x080D241C) | Is the found code inside a `for (;; i++)` whose body starts with the search and its exits? `for (;; row++) { draw; if (miss) continue; if (row->kind == 0) break; <found code>; return 1; } return 0;`: expand_end_loop moves the leading insns up to the last `break` (a jump to the loop's end label, within 30 insns of the first) to the bottom, so the found code comes first. Replaced a goto layout and was 9 instructions better | A `return` at the top is not an exit to the loop's end label: `if (kind == 0) return 0;` inside the loop stops the rotation (269) |
| Every `return 0` jumps to the last copy before the epilogue where the original's mid-function copies share an early one (0x080D241C) | jump2 cross-jumps an unconditional jump to the return label against the code that falls into the label first (one equal insn is enough), and only then against other jumps to the label (two insns, or one if a label precedes it). A final `return 0` that falls into the epilogue therefore absorbs every copy; in the original that test must have failed for the early copy (the code before the return label was not `r0 = 0` when jump2 ran). Read the order in the `.greg` dump (the RTL jump2 starts from) | No source shape found yet; `goto fail` into the early copy is undone by jump optimization |
| A register is free for a short-lived index in the candidate where the original's index sits one register higher, and the extra occupant is a low copy of a high-register base (`mov r1, r9`) reused after a branch (0x0804DF08) | GR_WATCH on the index pseudo lists every hard-register conflict it gets: if the only one is the local quantity of its own `i << 2`, the original's copy of the base was a pseudo (it would take r1 and push the index to r2), not a reload. A source copy of the base declared in the loop is merged back by CSE; one declared before the loop lives across the whole loop | Not yet exact |

| 0x0801BDBC: a `best == to->y` exit branches to the start of a later inline helper's identical compare (`if (a == b) return -1; return a;`) where the original jumps straight to its `-1` arm | thread_jumps (jump.c, after CSE2) redirects a conditional jump only if the target block up to the next compare matches the tail of the first block insn by insn, with no user-variable sets in it (inline parameter copies are `reg/v`, and a temporary compared there must have its last use in the compare). Compute the value in the open with an int temporary: `int t; if (best == to->y) t = -1; else t = best; y = t;` gives the original's `movs #1; negs` / `adds r0, r1, #0` arms and the threaded exit | The ternary `y = c ? -1 : best` and `(s16)(c ? -1 : best)` fold into stores of 0xFFFF; a helper with `u16`/pointer parameters still leaves a parameter copy in the block |

## Expression shape

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| `1 & ~(f >> 3)` vs `!(f & 8)`; 0x0804C044 | The original BICS came from `!(f & 8)`; `~(f >> 3) & 1` gave MVNS+ANDS | Only observed on a byte flag passed as a stack argument |
| `a - (b - 8)` emitted as SUB #8 then SUB; 0x0804C044 | Put `b - 8` in its own statement/variable: fold rewrites the single expression to `(a + 8) - b` | A separate `x = a; x -= ...` also kept the order but changed allocation |
| Original keeps a second copy of a loaded pointer and reads `copy[1]` while advancing the cursor; 0x080223B4 | An inline helper whose parameter receives the loaded value produced the copy | It produced the copy in the opposite direction (4 bytes still differ); plain locals were coalesced |
| A mask constant loaded into one register and copied before the AND (`movs r2,#0x82; lsls r2,#4; adds r1,r2,#0; ands r0,r1`, or `ldr r2,=0x7FFF; adds r0,r2,#0; ands r1,r0`) where the candidate loads it straight into the AND operand; 0x080154D8 | Is the AND done on a 16-bit value? `(u16)((c << 8) \| p[1]) & 0x7FFF` and `(s16)flags & 0x820` (flags a u16 parameter) gave the copy: the narrowed AND is expanded through a HImode constant that is then widened. Plain `flags & 0x820`, `(u16)flags & 0x820`, `(u16)(flags & 0x820)`, `!= 0`, a u32 parameter and an `s16` local all loaded the mask directly | 0x080198D4's glyph mask also matches this way (`(s16)glyph & 0x7FFF`), but its OR destination still differs (5 instructions) |
| A repeated block (here a record lookup feeding a recursive call) whose ORRS destinations come out with r0/r1 swapped only when the block is a helper; 0x0801F2EC | Is the block a macro rather than a `static inline` function? Inlining copies the argument into a fresh parameter pseudo, which changes the operand order the combiner and allocator see; the macro (as in the sibling 0x0801F1A8) was exact | The same block as an inline helper differed in 41 instructions; a small inline that only reads bytes (`ReadBaseBlockIndex`) was neutral |
| 0x08FE176C: the value of an assignment whose source is a volatile read is read again (`ldrh r0,[r4]; strh r0,[r5]; ldrh r0,[r4]; cmp`) where the original compares the stored register | Assign through a local (`g = (v = *(vu16 *)p)`): agbcc 2.95 re-evaluates a volatile right-hand side for the value of `(g = *(vu16 *)p) != K` | A `short` local also gave the original's `lsls #16; lsrs #16` before the compare |
| 0x080EBB58 (2,944 B): a halfword field read with `ldrh` and then sign-extended with `lsls #16; asrs #16` (the address `add r0, sp, #28` is formed in each arm of an if/else and the load sits in the join), where the candidate's `(s16)ramp->value` gives `movs r1,#0; ldrsh r0,[r0,r1]` | Is the field `volatile`? combine merges a zero-extending load and the two shifts into `ldrsh` (a u16 local in between does not stop it: it dies in the shift); it never combines a volatile memory reference, so `u16 value = ramp->value; accumulated += (s16)value;` with `volatile u16 value` in the struct keeps the three instructions. The same change also removed a copy of the loop's exit test at the loop entry | A u16/u32/s16 temporary, an inline `s16 RampValue(ramp)` (the return value is promoted, still `ldrsh`), reading the field in each arm (with pointer parameters that then live in spill slots) |
| 0x080EBB58: two ORs (or ANDs) with separate constants on one halfword, one load and one store (`ldrh r1; movs r4,#128; lsls #6; adds r0,r4,#0; orrs r0,r1; movs r2,#128; lsls #8; adds r1,r2,#0; orrs r0,r1; strh`), where `x \|= 0x2000 \| 0x8000` folds to one 0xA000 | Is the first result stored in a u16 local (`u16 control = DISPLAY->display \| 0x2000; DISPLAY->display = control \| 0x8000;`, likewise `& 0xDFFF` then `& 0x7FFF`)? combine cannot merge two constants that are each loaded into a register | `(u16)(x \| 0x2000) \| 0x8000` and `(s16)` casts still fold; a u32 local or `d \|= ...` statements put the load in the wrong register |
| 0x080198D4 (280 B): the shared-tail `orrs` writes the high byte's register (r1) where the original writes the low byte's (r0) | Is the tail written in each arm and cross-jumped by jump2, rather than shared after the `if`? A `glyph` variable set in both arms is one global pseudo, and the block-local byte loads that local-alloc places in r0 first push it to r1. With the measurement and `return` in each arm (`u16 glyph = (p[0] << 8) \| p[1]; WriteNumericPrefix(dst, 16 - Advance((s16)glyph & 0x7FFF)); return 0;`) the OR result is block-local, ties to the low byte that dies in it (r0), and jump2 merges the two copies from the ORRS on. Exact | A shared `glyph` (u16/u32/int, any operand order or statement split), a separate high-byte variable, an inline or macro reader and a 6,000-iteration permuter run: 4 to 43 off. The per-arm copy with a u32 `glyph` or without the `(s16)` cast is 3 to 10 off |
| 0x08FE1B04 (964 B): PC and instruction swapped (r5/r6) | tools/regalloc_explain.py: both global, crossing calls; the instruction (42 refs, length 308, priority 6818) is allocated before the PC (30 refs, length 270, priority 4444) and takes r5. The original allocates the PC first: it needs priority above 6818 (37 refs at that length, or a live length below 176) | A separate `next` result variable (229-245 off), a local offset in the B/BL arm, a later instruction load: 76-79 off |
| 0x0800C9E4 / 0x0800CAF0 / 0x0800CBFC (268/268/144 B): `if (empty) *scale = 256; else *scale = Div(n, r - l) >> 8;` where the original stores in each arm (the division result in r1: `subs r1,r0,r1; ...; asrs r1,r0,#8; strh r1`) and the candidate's arms share one store (`subs r1,r1,r0`; result in r0, cross-jumped) | Is one local reused for the divisor and the quotient? `s32 w = r - l; w = Div(n, w) >> 8; *scale = w;` made 0x0800CBFC exact (2026-12-30): the twice-set local is tied neither to `r` nor to the call result (observed), so `r` keeps r0, the subtraction writes the argument register and the shift result takes r1; the arms then store from different registers and jump2 no longer cross-jumps them | Operand order, casts, `/`, temporaries (`q = Div(...)`, `width = r - l` alone), a ternary and inline helpers all give the merged store; `w = Div(n, w); w >>= 8;` keeps a copy (`adds r1,r0,#0`). 0x0800CAF0 is exact too (call through an inline helper and `offsets[top]` row cursor, rows above); 0x0800C9E4 is 10 off (a GCSE copy placement in the scale setup) |
| 0x080799C0 (1,748 B): after a call, `movs r1,#1; ands r1,r0` (the constant loaded into the result's register, the return value left in r0) where the candidate copies the return value first (`adds r1,r0,#0; movs r0,#1; ands r1,r0`); the result is a multi-set local (`unavailable = 1` on the other arm) | Is the AND written with the constant assigned first (`u32 r = f(); unavailable = 1; unavailable &= r;`)? regmove ties a two-address AND's output to the first operand that dies; `unavailable = f() & 1` makes that the call value. When the result is a fresh temporary (`if (f() & 1)`) the constant is tied naturally | `1 & f()`, `f() & 1` through u8/u16/u32 temporaries, `!= 0`, `!!`, ternaries, an inline helper and u8/u16 prototypes all kept the copy; `unavailable = 1; unavailable &= f();` without the temporary changed the whole function (CSE). Exact on 0x080799C0, now pure C ("Global allocation priority" and "Alias bases" below) |
| 0x0800CAF0 (268 B): a row pointer initialised as `lsls r0,r7,#1; mov r1,r9; adds r4,r0,r1` (shifted index first) where `offset = &offsets[top]` gives `adds r4,r1,r0` | Is the row index the loop variable itself (`do { offsets[top] = ...; top++; n--; } while (n != 0);`)? Loop strength reduction builds the pointer as `(top << 1) + offsets`, operands in that order. Exact (src/unknown/0800caf0.c) | `offsets + top`, `&top[offsets]`, `offset = offsets; offset += top` (18 off); `(s16 *)(top * 2 + (s32)offsets)` and `offsets - -top` are also exact but are not readable source |
| 0x0801BDBC: `*out = b->w + d` (u16 d, u16 field) is emitted as `adds r0, r6, r1` (d first) where the original has `adds r0, r1, r6` | Write the field into a local first: `u16 w = b->w; *out = w + d;` keeps the field as the first operand; `d + b->w`, casts and `(int)` conversions all give d first | |
| 0x0801BDBC: an inline `CellToWorld(s16 *x, s16 *y, s16 *z, s8 cx, s8 cy, s8 cz)` computes `&center` (`add r5, sp, #112`) after loading cell.y/cell.z, where the original computes it first | expand_inline_function loads promoted scalar arguments in its first loop but copies read-only pointer arguments into registers only in process_reg_param afterwards. A wrapper inline taking the structs (`CellCenter3(Cell3 *c, Vec3 *out) { CellToWorld(&out->x, &out->y, &out->z, c->x, c->y, c->z); }`) copies its own pointer parameters first and gives the original order; so would a pointer parameter assigned in the body | Reordering the helper's parameters does not change it |
| 0x0800C9E4 (268 B): a long-lived copy of a subexpression (`mov sl, r1` of `radius * 2`) placed right after the expression that computes it, where the candidate's PRE inserts the copy at the end of the block (or makes the variable the computation's destination) | Is the variable assigned the same expression *after* the use (`numerator = (radius * 2 + 1) << 16; double_radius = radius * 2;`)? CSE replaces the second `radius * 2` with the register of the first and leaves a plain copy in place | `double_radius = radius * 2; numerator = (double_radius + 1) << 16;` makes the pseudo the destination (4 off); no variable lets GCSE's PRE place the copy (10 off); a u16 variable adds extensions (28) |
| 0x081023E8 (1,886 B), phases 261/262: `x = tween + source` with both operands halfword field loads; the original loads the tween value first, into r0 (`adds r1, r7, #0x20c; ldrh r0, [r8]; ldrh r1, [r1]; adds r0, r0, r1`) where `work->a.value + work->source.x` loads the source first | Write the *other* operand first: `work->source.x + work->a.value` gives the original's load order without the asm version's register pins and barriers (144 -> 113 with both phases) | Only these commutative halfword sums; in the same function `from.x = offsets[o].x + source->x` must keep the offset first (the swap is +91) |
| 0x081023E8: a 16-byte local table copied as ldmia/stmia of 12 bytes and then `ldr r0, [r0]; str r0, [sp, #36]` (the tail word read through the advanced source pointer) | Copy through a walking pointer: `const Prefix12 *t = &Table.prefix; local.prefix = *t++; local.tail = *(const u32 *)t;`. Copying `Table.prefix` and `Table.tail` by name reloads the table address (`ldr r1, =Table; ldr r0, [r1, #12]`); a whole-struct copy stores the tail with `str [r1]` | |
| 0x081023E8: before each `Root((a*a + b*b) << 8)` call the original sums into r1 and copies to r0 (`adds r1, r1, r0; lsls r1, #8; adds r0, r1, #0`) where the candidate sums straight into r0 | One variable for both radicands, with the shift as its own statement: `sum = dx*dx + dz*dz; sum <<= 8; flat = Root(sum) >> 4; sum = flat*flat; sum += dy*dy; sum <<= 8;` (114 -> 91) | Separate variables per radicand or the shift inside the argument: 114-164 |

## Register residuals and syntax

A 44-byte slot lookup closed a previously isolated register-role inversion by
binding its initialized slot-base pointer to r2 and consuming it with a truthful
empty read/write constraint. The lookup, calls and narrowing remained in readable
C; the constraint emitted no instruction. A fixed declaration alone was not the
measured formulation. The initial declaration-after-ASM error was a C89 syntax
failure, not evidence against the lifetime hypothesis.

Transfer this only when operations, ABI, CFG and placement already agree and the
specific allocation inversion is supported. A changed frame, extra load/move or
remaining mismatch falsifies closure. Do not pin an entire function by analogy.

A separate stack-argument experiment restored high-register saves but overwrote
a fifth argument through fixed r7. Ordinary prebinding copies still coalesced.
Six read/write operands also exceeded the compiler's ten-operand expansion limit;
two groups of three repaired syntax but did not repair the ABI. The checker
reports these risks; it never certifies their absence or auto-rewrites source.

## Section alignment and false progress

A 306-byte body inside a 308-byte ELF section may have a two-byte C046 suffix
outside all FUNC ranges. That requires explicit section/function/pool evidence;
it is not a general permission to remove the last two bytes. Original owned
alignment and literals remain part of whole matching. Scattered equal bytes,
a fitting shorter prefix, semantic fixture success and imported verification
claims cannot replace complete original-range byte equality and input pins.

## Local frame layout (stack variables)

Measured on 0x0801BDBC (2,908 B, 128 bytes of locals; src/unknown/0801bdbc.c
reproduces all of them). Frame offsets grow upward from sp. BLKmode locals
(arrays, structs over 4 bytes) are temp slots allocated when their block is
expanded, in declaration order, and a block's slots are *not* freed for later
sibling blocks. An inline function's whole frame is one temp slot, freed after
the call statement and merged with adjacent free slots, so later blocks reuse
it best-fit. Register-mode locals whose address is taken (structs of up to 4
bytes are SImode: STRUCTURE_SIZE_BOUNDARY is 32, so `struct { s8 x, z; }` has
size 4) get their slots last, when purge_addressof puts them on the stack, in
the order their ADDRESSOF is first used outside a MEM; their earlier field
inserts then become word read-modify-writes on the slot.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| Two conversions at the top share sp+24..29 (three halfword temps stored, reloaded and narrowed into a byte struct), a later block's copy uses sp+56, and a third block reuses sp+24..39 for two arrays | Is each conversion an inline helper with its own locals (`WorldToCell(Cell3 *c, Vec3 *p) { s16 x, y, z; Split(&x, &y, &z, p->x, p->y, p->z); c->x = x; ... }`)? Is the middle block itself an inline function (its locals are then one slot, freed after it, so the third block can reuse the merged hole)? | The same code as a plain `if` block keeps its arrays allocated: the third block's arrays went to fresh offsets (frame 304) |
| A 2-byte slot written with 0 between two halfword stores of an array element (`strh x,[r5,#12]; strh 0,[sp+40]; strh z,[r5,#14]`), the same slot reused at a second site | An inline helper with a local whose address goes to a callee that writes it (`CellCenter(Cell2 *c, Vec2 *out) { s16 y; CellToWorld(&out->x, &y, &out->z, c->x, 0, c->z); }`) | An extra caller variable for `&y` is allocated elsewhere |
| Two late 4-byte struct slots in the wrong order (ca/cc swapped at sp+120/124) | Swap the inline helper's parameter order: inline arguments are expanded left to right, so the ADDRESSOF passed first gets the lower slot (`CellCenter(&cell, &out)`) | Moving the declarations (top level, block level) did not change the order |
| A struct built field by field with `ldr; and; orr; str` on a fixed frame slot instead of byte stores | Is its address taken later (passed to an inline helper that reads `c->z`)? purge_addressof cannot keep it in a register and rewrites the earlier inserts | Reading the fields through a pointer everywhere gives `ldrb` instead of the original's `ldrh; lsls; asrs` field extraction |
| 0x080EBB58 (2,944 B): one block of code repeated four times (a scanline update in four switch cases) passes two function-scope stack structs to calls, and every use is a fresh `add r0, sp, #28` / `add r0, sp, #40` (four copies share the two slots) | Is the block an inline function taking the two addresses as pointer parameters (`update_scanlines(w, &upper, &lower)`), used only as call arguments and in copies (`ramp = upper`)? Each parameter pseudo is set once to a frame address; CSE substitutes the address into the moves and the pseudo dies, so the address is rematerialized at each use. As a macro (direct `&upper` in the block), GCSE's PRE hoists both addresses into callee-saved registers; locals declared inside the inline helper get fresh slots per expansion | Reading `upper->value` through a parameter keeps the parameter alive (a spill slot, `ldr r1,[sp,#100]`); load through the copied `ramp` instead |

## Spill slots

Spilled pseudos get frame slots in pseudo-number order (reload's `alter_reg`
loop), so the slot order is evidence about the source. Pseudos created by loop
invariant motion are numbered after every source variable; a source variable
whose only set the loop pass moves out of the loop keeps its own number.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x0801BDBC (2,908 B): spill slots of an inlined function's locals (sp+156..212) follow the order in which the variables first appear in its insns (inline expansion copies pseudos on first use), not the declaration order; `h3 = 0; h2 = 0; h1 = 0;` put h3 at the slot the original gives h1 | Order the initialisations like the original's slot order; top-level variables of the outer function come first (here `Vec2 delta; u32 moved; s16 i;` gave 144/148/152, the loop index of a later block being a top-level variable) | |
| 0x0806F994 (296 B): a pointer spilled to the last slot, after three hoisted loop invariants | Are the "invariants" source variables assigned in the loop body, declared before the late variable? Doing so reproduced the whole slot order | Declaring the late variable last alone only moved it after the earlier source variables; the hoisted temporaries stayed after it |
| Same function: a pointer set on both arms of a test reached by a shared tail call | Is the variable assigned in each arm (also on the arm that skips the loop)? That gave the original duplicated `add r2,#52; str` on the early arm | Folding the test into `count = 0` or relying on GCSE/loop hoisting of `&menu->list` did not thread the early arm |
| 0x0808C630 (916 B): callee-saved r6/r7 swapped for one record pointer live across calls | Check the widths of values computed next to it: a u16 cost instead of u32 fixed the pointer's register | Moving the declarations into inner scopes or reordering them did not change the choice |
| 0x080A12FC (770 B): five spilled values formed just before a loop (shifted s8/s16 argument values and two addresses) take the original's slots in a different order; nothing else differs | Were they inserted by GCSE's PRE (insn numbers above the function's own, `PRE/HOIST ... copying expression N to reg R` in the `-dG` dump)? PRE numbers its new pseudos in hash-bucket order, and the bucket is the raw `hash_expr_1` value modulo the table size `n_insns / 2 \| 1` (the dump prints it: `Expression hash table (167 buckets ...)`). Compute the raw hashes by hand (ashift/plus of a reg and a constant: code + mode + (CONST_INT << 7) + c + (REG << 7) + regno; enum values from rtl.def/machmode.def), find the table sizes that give the original order (here only 173), then look for a readable spelling with that many insns at GCSE: an inline helper taking the target coordinates as `s16` (conversions that fold away later) gave 173 buckets and the exact module (src/unknown/080a12fc.c) | Declaration order, loop spellings, inline helpers without narrowed parameters and operand-order changes kept 167 buckets or changed the code; other parameter types gave 163-183 buckets with real code changes |
| 0x0801BDBC (2,908 B): the eight last spill slots (sp+244..272: half the size, &ctx, four `add rX, sp, #c` hoists, two shifted loop bounds) come out rotated (the candidate's last three first) | Same PRE bucket order as 0x080A12FC. `(plus r7 c)` hashes to 13779 + c, `(ashift (reg R) 16)` to 13800 + R, so the frame-address group cannot wrap: no multiple of the table size may fall inside the group's raw range (here 13791..13880 rules out 691/693), and the two loop bounds fix which multiple must fall between them. A diagnostic agbcc with an env-forced table size (one line in `alloc_expr_hash_table`) checks the theory in seconds: 677/711/747/749/789/791 give the original slots (33 -> 10), i.e. about 1352-1355 or 1420-1423 insns at GCSE where the candidate has 1385 | Closed by lane 12 (exact): the count is moved by type choices that combine erases later, sign/zero extensions of narrow locals and parameters. Measure each with an HLOG compile (cuid only, 0.2 s) and keep only those whose forced-size score is unchanged; on this function `s16` instead of `u8` for flags-like locals (`blocked`, `hit`, `any`, `mx/mz`) adds +2..+6 each, a `s16` return accumulator `moved` +6, `s16` CellToWorld coordinates +21; a 9-lever cuid product (0.2 s each) gave 60 exact combinations at 1420-1423 insns (711 buckets). Pseudo numbers move the window too: extra pseudos created before the inlined loop (even unused top-level locals of the outer function, one pseudo each) shift the shifted-bound hashes and with them the usable table sizes (e.g. 679 with 50-100 more pseudos) |
| 0x081023E8 (lane 17): two values evicted from their registers by reload (a u8 index temporary and a buffer pointer variable) take each other's stack slots (sp+104/108 swapped) | Slots of pseudos spilled during reload are assigned in pseudo-number order, and a block's variables are numbered at their declarations (an initialized declaration expands its initializer first). Declare the later-slot variable after the other value is read: `{ u8 orientation = work->orientation; void *buffer_c, *buffer_d; ... }` | Declaring orientation earlier changes nothing (the spilled pseudo is the zero-extended index temporary, not the u8 variable); a u32 orientation changes the code (+76-108) |
| 0x081023E8 (lane 17): after the allocation is right, the reload registers of a block of halfword sums and stores differ throughout (r3/r6/r2 in the original) | Check the operand order of each sum first: `source->x + offset` loads the offset first (same rule as Expression shape, halfword sums); here fixing both sums took 145 -> 5 | |
| 0x080AD66C (lane 19): every spill slot from sp+96 up is 4 bytes off; the original's slot for a loop's base pointer comes after the GCSE and loop pseudos (sp+128) | Is the base a source variable (`struct Trail *trails = motion->trails;`)? A user variable is numbered at its declaration, before everything GCSE and loop.c create. Without the variable (`for (i = 0, trail = motion->trails; i < 2; i++, trail++)` with the descriptor read as `motion->trails[i].descriptor`) the base is a loop-created register, biv elimination turns `i` into pointer compares against it, and it comes out as `flags + 4` (no fold to motion + 68) in the original slot: 114 -> 60 | With `trail = &motion->trails[i]` in the body the walking pointer is a giv combined with the descriptor read (312, 16 bytes long) |

## Global allocation priority (which value spills)

global.c allocates pseudos in order of `floor_log2(refs) * refs / live_length`
(refs weighted by loop depth), so when the original spills a long-lived value
that the candidate keeps in a callee-saved register, look for a source shape
that changes *refs* or *live length* of the two rivals without changing code.
`tools/regalloc_explain.py` prints both priorities; the greg dump's
"Registers to be allocated in sorted order" lists the order. Statements that
cross-jumping later merges still count: refs are measured before jump2.
The greg dump's `;; N conflicts:` lines are printed *after* allocation:
find_reg ORs every register it hands out into the hard-register conflicts
of that allocno's rivals, so a hard register listed there may only mean a
conflicting pseudo was given it, not that a local pseudo or hard register
occupies it (0x081023E8: r4-r6 listed for every case-256 PRE copy, with no
local pseudo in r6 in the range). Read the sorted order and the
dispositions instead.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x080799C0 (1,748 B): five mode arms (two inlined scans each) cross-jumped into one tail `lsls/lsrs; mov sl,r0; add r7,sl`; the original keeps the second scan count in sl and spills the output `count`, the candidate did the opposite (the count's priority 1919 against the extra count's 645) and needed a pin plus two `total` barriers | Is the tail statement written in every arm? `extra_count = collect(...); total += extra_count;` in each arm (s32 `extra_count`) gives the extra count 14 refs instead of 6 (priority 2121 > 1919); the five copies are cross-jumped into the original single tail | One shared `extra = extra_count; total += extra;` after the chain, `total = inventory + extra` per arm (469 off) and barriers on `total` in two arms (exact only with the pin) |
| 0x080018A0 (796 B): a value loaded once and used in two separate regions (the sprite piece height, the clip extent of both axes) is kept by the original in one register (`ldrh r5; adds r1,r5,#0` ... `adds r2,r5,#0`), where the candidate loads it into the variable itself and keeps a copy in ip, which pushes a stack argument (double_size) out of sl (frame 64 instead of 60) | Is one local reassigned for two unrelated regions (`extent = size->height; ...; extent = size->height;`)? agbcc has no live-range splitting: a user variable is one pseudo across both regions, and CSE saves the first load in a fresh copy for the second. A `height` local read once plus one extent variable per axis (`extent = height; ... extent_y = height;`) gives the original's long-lived load and short copies. Exact | `height` plus one reused `extent` (95, unchanged), `extent = size->height * 2` in the double-size arms (96-170), an s32 extent (49) |
| 0x0801BDBC (2,908 B): the original keeps a loop value (a cell height, 2 uses) and a later value (the centre cell height after the loop) in sl and spills a long-lived pointer parameter and the loop's sign-extended counter; the candidate put the pointer or the counter in sl (priorities 1992 and 1979, swapping with one-instruction changes anywhere) | Is it one variable reused for both values (`height = ... << 4` in the loop and again after it)? agbcc does not split live ranges: the merged pseudo gets both regions' refs, outranks both rivals for sl and blocks them (481 -> 288; the frame and the whole size then match) | Separate `height` and `cur` locals: whichever of the pointer/counter ranks first takes sl; declaration order, u8/u32 temporaries and loop spellings only flip that boundary |
| 0x0801BDBC (2,908 B): two loop pseudos four priority points apart (the loop index dx: refs 25, live length 167, 5988; its sign-extended copy: 6000) swapped r5/r6/r7 and pushed dx << 16 into r3 with caller-save stores (frame 284) | Live length counts RTL insns from flow, before combine and before jump2 cross-jumps identical tails, so an arm-local `n++` on a u8 counter (add plus zero-extension, written in both arms of the z overlap test) costs four insns in dx's range even though the final code has one shared tail. One `n++` reached by both arms (`if (oz >= box.h) goto counted; oz -= box.h; ... n++; counted:`) shortened dx to 163 and gave the original's registers (272 -> 219). A u32 counter has the same effect but drops the original's `lsls #24; lsrs #24` | The same single-tail form for the x test (two separate `n = 1` stores in the original) made it worse (235) |
| 0x0813B2A8 (470 B): a loop index kept in a call-clobbered low register with caller-save stores around every call (`str r3,[sp,#48]; bl; ldr r3,[sp,#48]`), where the candidate gives it a high register (r8) and the value the original keeps there (the header pointer in sl) goes to the stack | Caller-saves: `find_reg` first tries the preferred class (LO_REGS) without call-clobbered registers, then, only if `4 * calls_crossed < refs` (CALLER_SAVE_PROFITABLE, regs.h), the same class *with* r0-r3, and only after that the alternate class (r8-r10). So a low-priority pseudo that finds r4-r7 taken lands in r3 when it has more than four loop-weighted refs per call it crosses, else in a high register. Count both: the `.lreg` header line gives "used N times ... crosses K calls". Here `i` had 20 refs over 5 calls (20 > 20 false); one more weighted ref (its reset for the second loop inside `do { } while (0)`, which counts the set at loop depth 2) gave r3 and moved the header into sl | Separate variables for the two loops (the second loop's index then finds a free callee-saved register: the original's r3 in both loops shows one variable), u32 index, goto loops (they halve every loop ref, not only the index's), `||` to share the two erase calls (changes the CFG) |
| 0x0813B2A8: a call through a function-pointer variable (`(*ProgramFlashSector)(sector, chunk)`) where the original loads the pointer cell's address (`ldr r1,=cell`) before computing an argument and the candidate after | Is the argument computed inside the call (`f(sector, chunk = image + (block << 12))`)? expand_call takes the function address first, then evaluates the arguments; a separate `chunk = ...;` statement before the call puts the argument first. The later reload registers shift with it (round-robin) | |
| 0x08FE1B04 (964 B, debug monitor ARM single step): two long-lived values swapped, the original keeping the parameter `pc` in r5 and the instruction word in r6; with every "not a PC write" exit as `goto next_insn` to one `pc += 4; return pc;` tail, pc has 30 refs over 270 insns (priority 4444) and the instruction 42 over 306 (6862) | Do several exits return on their own? Writing `pc += 4; return pc;` in three or more of the seven exits (one still falling into the shared tail) adds pc refs and gives the original's order; jump2 cross-jumps the copies back into the single tail, so the layout does not change (exact, 2026-12-30) | `return pc + 4;` instead of `pc += 4; return pc;` changes the code (104 off); inlining all seven exits removes the shared tail (39 off); which exits are inline is not visible in the bytes (98 of 128 combinations are exact) |
| 0x0801BDBC: a u8 counter (`n = 0` at the loop top, `n = 1` in two arms, `n++`) ranks below a hoisted pointer (3272 vs 4210) because its live length is doubled: `update_equiv_regs` (local-alloc.c) walks the insns in order, takes the first set `n = 0` with its CSE-added `REG_EQUAL 0` as an equivalence, doubles REG_LIVE_LENGTH, and the later sets only cancel the equivalence, not the doubling | When a multiply-set variable's first set (in insn order) is a constant, its global priority is halved; compare `.flow` ("across 110 insns") with `.lreg` (220). A variable whose only set is a constant (or `(plus fp c)`) is doubled too | Closed (lane 12): flow weights each reference by its loop depth, so `do { } while (0)` around the counter's increment raises its weighted refs without changing the code: three nested levels around the z test (n++ counted at depth 6) gave 24 refs and the original's r8/r9. A first set that CSE cannot see as constant (`n = zero_var`, propagated later by GCSE without a note) removes the doubling but overshoots (n then takes a low register) |
| 0x081023E8 (1,886 B, lane 14): the original spills the `event` parameter (22 refs over 773 insns) and keeps the `target` point pointer in r9; the candidate did the opposite. diag_scan prio named event (refs 22 -> 36 needed, LA_REFS sweep) | Raise the rival instead: one `do { } while (0)` around the three `last.* = target->*` stores gave the original's choice (235 -> 142) | Two or more levels there, or levels around the dx/dy/dz reads, change the code (288-556); levels around `++event->phase` add too few refs |
| 0x081023E8 (lane 17): a long-lived global pseudo (&first, a GCSE copy) gets r8 although r6 is free for it in the original, and a constant pseudo (the 0xFFFF merge mask) is spilled to an early stack slot in the original but late (evicted by reload) in the candidate | Is a call-crossing *local* quantity of the same block holding r6? Local-alloc runs first and gives call-saved registers to block-local pseudos in its own priority order; a global pseudo live across that block then conflicts with them. The `.greg` conflicts lines are post-allocation; ask agbcc_diag `GR_WATCH=<regno>` for the insn that adds each hard-register conflict, and `AGBCC_QTY_DUMP` for the quantity's `phys`. Here the do-while lever around all three `last` stores also counted the mask's use at depth 2, so it outranked the others and took r6; the do-while around the `last.z` store only (the mask's use outside) left it in r9, global-alloc evicted it for bufferA and &first got r6 (91 -> 36; exact after the two rows in Spill slots) | A do-while placed before a call stops PRE from replacing that call's argument expressions with the hoisted copies (they are recomputed after the loop); `LA_GLOBAL=<regno>` (forces a pseudo global) is the probe for "would this be right if it were not local" |
| 0x080AD66C (4,460 B, lane 14): the probe's "pseudo 2091" was a user variable (`.lreg`: "user var"), draw_x of the second inline expansion of a particle-walk macro | Find a probe pseudo's source with `agbcc_diag -dl` and `grep -n "set (reg/v:SI N)" t.i.lreg`; for a macro expanded twice, pass the wrapper as a macro argument (`#define W2(s) do{do{s}while(0);}while(0);`) and sweep each expansion separately. Two levels around `draw_x = particle->x >> 8;` in the case-6 copy reproduced the probe (403 -> 282, full size) | The same in the case-4 copy: 294 alone, 384-400 combined |

## Alias bases and PRE of loads

alias.c gives each pseudo a base (`find_base_value`): an argument, a symbol,
the frame. Two memory references with different known bases never conflict,
so stores through a list pointer derived from an argument do not kill loads
from a stack array, and GCSE's PRE reuses an earlier load instead of
re-reading. A pointer *set twice with unrelated values* has no base
(`record_set`: the second set clears it; `p = p + k` keeps it), so stores
through it may alias anything. A loaded or asm-produced pointer has no base
either; that is what a pin plus `asm("" : "+r"(p))` silently changed.

```c
EquipmentRow *row;                  /* one cursor, set in both branches */
if (!(flags & 2)) { row = rows; do { ... row->equipped = item->equipped; ... } while (...); }
else              { row = rows; do { ... row->equipped = item->equipped; ... } while (...); }
```

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x080799C0: the original re-reads `item->equipped`/`quantity` (`ldrb r0,[r5,#3]` again) for the row stores after comparing them; the pin-free candidate's PRE reused the compare's load (`PRE: redundant insn ... reaching reg` in the `-dG` dump), and the extra spilled pseudo moved the next spill slot by 4 (only difference) | Is the row cursor one function-scope variable assigned in both loops' setup? Then its base is unknown, the row stores kill the item loads and the reloads come back. Exact, with `initial_rows = list->entries; list->rows = initial_rows;` replacing the pinned r4 root | Block-local cursors (each set once) kept the PRE; also making the index and item cursors function-scope changed the loops (581 off). The GCSE hash-table size was the same both ways (329 buckets): check the PRE lines before counting insns |
| 0x0807A094: the original loads two item bytes once (`ldrb r1,[r5,#3]; ldrb r2,[r5,#2]`), spills one with `strb` (a QImode copy) and stores both into the row after other row stores; the candidate re-reads them or spills a word | Is the row cursor local to the loop (`EquipmentRow *row = rows;` in the block)? Then the cursor has a known base, the row stores do not kill the item loads, and direct `row->quantity = item->quantity` copies reuse the compare's loads (the QImode move temporary is what reload spills). A cursor shared by two loops (set in two places, no base) forces the re-reads; with that cursor, u8 locals for the two bytes give word spills (`str`) | The sibling 0x080799C0 needs the opposite (one function-scope cursor; its original re-reads) |

## Narrowing at call sites and counters

Where a value is narrowed (prototype parameter type, explicit cast, or a
full-width temporary compared through a cast) changes more than the narrowing
instructions: an extra LSL/ASR pair or AND-255 creates pseudos that shift the
register allocation of the whole function. Read every call's argument setup
for which arguments are actually re-narrowed before deciding the prototype.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x080A84E8 (466 B): a call where only two of ten arguments are sign-narrowed (LSL/ASR #16) and the others are passed as computed | Is the callee declared with full-width parameters and the caller casting only those two (`(s16)(x * 32 + 16)`)? That matched pure C; the earlier candidate needed five inline-asm statements | Declaring the same callee with `s16` parameters narrowed every argument and moved x/abs/step values between r1/r3/r6 and stack slots across the whole loop above the call |
| 0x080BEAC8 (1,120 B): a byte cursor incremented, stored, and compared as LSL/LSR #24 then `CMP #15; BLS` | Does the source keep `cursor + 1` in a full-width temporary, store it, and compare `(u8)next > 15`? | `if (++cursor > 15)` on a u8 field produced `MOVS r1,#255; ANDS` instead and moved the following stores |
| Same function: `MOVS r4,#0` scheduled between the two LDRH of a halfword-pair compare | Is the first halfword read into a local before the Boolean is cleared (`u16 p = *(u16 *)&unit->x; allow = 0; if (p == pair) allow = 1;`)? | Reading both halfwords inside the `if` placed `MOVS r4,#0` before the first load; `allow = (a == b)` changed the branch shape |
| Same function: a grid-end path that returns straight to the shared `return 1` from inside a `do { } while (flag)` | Does the source `return 1` there rather than `break` out of the loop and the switch? `break` made agbcc rotate the loop test to the top | Writing the loop as `for (;;) { ... if (!flag) break; }` made no difference |
| 0x0800CAF0 (268 B): a call's pointer argument (`&line`, a stack local) formed straight into r0 *after* the stack argument's store (`str r0,[sp]; add r0,sp,#648`), where the candidate forms it first (`add r0,sp,#648` or a copy from a long-lived pseudo, then `str`) | Does the call go through an inline helper taking the pointer as a parameter (`static inline void StartLine(LineState *l, s32 last) { func_080075CC(l, 0, 0, 128, last); }`)? With SMALL_REGISTER_CLASSES, calls.c (precompute_register_parameters) copies a register argument into a pseudo before the stack arguments are stored unless it is already a REG or has rtx_cost <= 2 (a `plus` costs 4); the inlined parameter is a REG at expand time, so the load into r0 is emitted after the store and CSE then substitutes the frame address there. Exact, with a fresh `state = &line` at the start of the following loop block (src/unknown/0800caf0.c) | `&line` written directly, a `LineState *state = &line` local before the call (CSE keeps one pseudo across the call, 13 off; at function scope it is spilled), `line.x` read directly in the loop, a block-local pointer alone: 9-47 off |
| 0x0800E268 (492 B): a u16 row counter incremented through a sign extension (`lsls/asrs #16`, then add, then `lsls/lsrs`) where the candidate increments without it | Is the increment written through an int temporary (`y = (s16)row, row = y + 1`)? Tree folding shortens `row = (u16)((s16)row + 1)` to `row + 1` (the sign extension cannot change the low 16 bits), so the expression form loses the extension; an int `y` keeps it. Reached the full 492 bytes (lane 8, 154 -> 119; still not exact) | `row = (s16)row + 1` in one expression, an s16 row |

## Library objects and their original toolchain

The SDK and runtime libraries linked into FFTA were prebuilt by their vendors,
not with the game's `agbcc -O2`. pret/pokeemerald documents the same recipes:
`agb_flash*.c` at `-O1`, `m4a.c` and libgcc's `fp-bit.c`/`dp-bit.c` with
`old_agbcc` (the pinned agbcc tree built with `make old`). A library profile is
established once per object, from a whole public source file, and recorded on
the module (`compiler: old_agbcc`, or `-O1`); it is never a per-function
matching knob for game code. Two game objects were themselves built at `-O0`
(frame-pointer prologue throughout; table below): the same per-object rule
applies, and the evidence is the prologue shape, never output similarity.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| `0x0814189C`-`0x0814220C`, the four `agb_flash` objects ("FLASH512_V130"): all 24 functions match SA2's source at `-O1`, none at `-O2` | Does the whole public object match at one library profile, in source order? Then select the whole object as one module | `-O1` leaves dead `.LCn` pointer words in `.rodata`; they need the reviewed `agbcc-unreferenced-pointer-objects-v1` policy, not a source change |
| `0x08142BE8` dp-bit.o (3,552 B) and `0x081439C8` fp-bit.o (2,452 B): `old_agbcc -O2 -mthumb-interwork` of pret's `fp-bit-base.c`, one unit each | Is the library unit compiled whole, as pret/agbcc's libgcc Makefile does (not `L_*` per function)? | Without `-mthumb-interwork` every function is 4 bytes short; the function-local `thenan` must stay external (IWRAM) or the module emits `.bss` |
| `[0x08000254, 0x080007C8)` main object and `[0x08003A08, 0x08003A6C)` (game code, 13 functions): `push {r7, lr}; mov r7, sp` (or `sub sp, #n; mov r7, sp`) in every function, every global reloaded per statement | Does the whole object show the frame-pointer prologue? Then it was built at `-O0` with normal agbcc: declare `["-O0", "-mthumb-interwork"]` on its modules and the pointer-objects `.rodata` policy | Frame shape alone, not output similarity, decides; `0x08FE1FCC` does not match at `-O0` (64 vs 44 B); it is the debug monitor's `-fprologue-bugfix` profile (row above). Main at `0x08000254` needed an explicit `return;` after its `while (1)` (the `b` to the epilogue at `0x08000430`); `for (;;)` drops the loop-exit branch at `0x080003A0` |
| `0x08FE1FCC` (44 B, debug monitor): a leaf with a branch returning with a bare `bx lr`; the pinned agbcc pushes lr in every such leaf (820 in the game, no exception) because `far_jump_used_p` caches the pessimistic answer reload gets before branch lengths are known | Is it a separately built library or program? The debug monitor (its own link addresses) matches as a whole with `agbcc -O2 -mthumb-interwork -fprologue-bugfix`: neutral on its eleven exact modules, exact on 0x08FE1FCC (docs/debug-monitor-toolchain.md) | `old_agbcc` also drops the lr save but breaks three exact monitor modules; game code never takes `-fprologue-bugfix` |
| `0x08145098` m4a.o (5,454 B): SA2's m4a.c matches with `old_agbcc -O2`; FFTA's version is mono (DMA1/FIFO A only), 0x380-byte SoundMainRAM copy, sound mode `0x0095F800` | Do table-base register choices (`ldr r2` vs `r3`) differ only by allocation? Try the library's original compiler before register-pinning asm | Normal agbcc needed `register asm` pins for the same m4aSongNum* bodies; the hand-written m4a_1.s routines (`SoundMain`, `MPlayMain`, `ply_note`, `TrackStop`) stay assembly |

Array initializers in game code (`u16 a[4] = {...}`) compile to a `.rodata`
constant plus a copy (`ldmia/stmia` for word-sized aggregates, a `memcpy`
call otherwise). The module may not emit `.rodata`: declare the constant at its
ROM address (read it from the literal pool) and copy it explicitly
(`memcpy(a, data_XXXXXXXX, sizeof(a))` at the original position, or a struct
assignment for aggregates the compiler moves with `ldmia/stmia`). Matched:
0x080F7720, 0x081086D0, 0x08109B64, 0x08114438, 0x080DF31C, 0x080EC7DC,
0x0810BEA0. Counterexample: in 0x081086D0 a struct-typed copy of the 5-byte
table moved the `memcpy` call and changed the block layout; the explicit
`memcpy` on the array kept it.

When a function has several such arrays in sibling `case` blocks, an
explicit `memcpy` statement gives the array a different stack slot than the
original initializer did (0x081037B0: frame 160 instead of 140). Initializing
a packed struct from the external constant keeps both the slot and the copy:
`typedef struct { s16 v[4]; } __attribute__((packed)) Halfwords4;
Halfwords4 x = data_08149DFC;` and `x.v[i]`. Without `packed` agbcc assumes
4-byte struct alignment and copies inline with `ldmia/stmia` (or a word
load/store for a 3-byte struct) instead of calling `memcpy`.

A plain RAM table whose every byte store is preceded by a load of the same
byte (0x080FD6E8: 12 bytes missing, six `ldrb` before `strb` in pair-writing
loops) is the volatile-bitfield shape of `control_flags.h`: declaring the
pair bytes `volatile u8 x : 8` in the packed pair struct reproduced all six
loads. Plain, packed or wider bitfields without `volatile` omit them.
| 0x0807A094 (1,592 B): 36 bytes short with the save base (`inventory - 0x1940`, CSE-derived, one use: the flags test) rematerialized as `&g_state + 0x2FC1` while sl holds GCSE's hoisted copy of a table address (`g_table_0851D180`, a compiler pseudo set once per mode arm) | Which pseudo should own the register? A per-pseudo probe with the diagnostic agbcc (`LA_REFS=<regno>:<n>` / `LA_DBL=<regno>` for every pseudo in `.lreg`, scratch L13/prio.py) found it: halving the table pseudo's refs or doubling the save base's gave 19 off at full size. Compiler pseudos cannot be retyped, so raise the rival: the flags read inside five nested `do { } while (0)` (`flags = g_state.flags & 2;` with a u8 `flags`, tested `if (!flags)`) counts the base's use at depth 5 | Fewer than five levels changes nothing (the threshold is `floor_log2(n)*n/len` passing the table's 33/12288); `if (!(g_state.flags & 2))` inside the nest, a pointer to the flags, or an int `flags` give 2-7 off: the AND must keep the original operand registers |

## Two-address destinations (regmove)

Thumb ALU patterns are two-address (`=l` tied to `%0`). Before register
allocation, regmove rewrites `t = a OP b` into `a = a OP b` when the first
source operand is an SImode pseudo that dies in the insn, so the output lands
in that operand's hard register; otherwise the destination stays tied to the
other operand (often the register that holds a just-loaded constant). Read the
`.regmove` dump (`-da`) to see which operand a mismatching ANDS/ORRS/ADDS was
tied to.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x0804C044 (1,168 B): four tests of one flags byte all as `MOVS r0,#k / ANDS r0,r1`, including the last one, after which the flags register is dead | Are the tests reading the field directly (`root->flags & k`) rather than a `u8` local? The QImode load reaches each AND as `(subreg:SI (reg:QI))`, which regmove skips (it needs a REG), so the destination stays on the constant | A `u8 flags = root->flags;` local is an SImode zero-extended pseudo: at its last use regmove retargeted the AND onto it (`ANDS r1,r0`); casts, operand order, `!= 0`, ternaries and wider locals all kept that |
| 0x0807A094: a filtered loop's skip test `bl f; movs r1,#1; ands r1,r0; ...; cmp r1,#0` (the AND lands in the constant's register) where `if (f(...) & 1) goto next;` gives `ands r0, r1` | The same `u32 skip = 1; skip &= r;` shape as the availability test (`r` the call result): the constant's pseudo is the AND's first operand and dies in it | Measured with the block-local row cursor of the next row; with a cursor shared by both loops and u8 locals the skip shape came out 4 bytes long (107 off) |

## Local allocation (scratch registers)

A pseudo whose life is one basic block is placed by local-alloc
(`block_alloc` in vendor/agbcc/gcc/local-alloc.c), before global allocation.
Most r0-r3 pins in the selection stood in for one of its decisions. How it
works, as read from the source and checked against the `.lreg` dumps of
`tools/regalloc_explain.py`:

1. **Quantities.** Scanning the block, every local pseudo gets a quantity
   when it is first set; quantity numbers follow birth order. Birth and death
   are counted in half-insns: a value set by insn *n* is born at 2n, an input
   that dies in insn *n* dies at 2n, an output that is never used dies at
   2n+1. A value set in one insn and used in the next lives 2.
2. **Ties.** An insn whose output may share a register with an input that
   dies in it (a move, a two-address ALU op, a load whose address register
   dies there) puts both pseudos in one quantity (`combine_regs`). The tied
   quantity has the union of the lives and the sum of the refs. A copy from or
   to a hard register (an argument, a call result, the return value) is not a
   tie but a *suggestion* for that register.
3. **First pass.** Quantities with suggestions are placed first, in their
   suggested register if it is free over their whole life: copy suggestions
   before plain ones, fewer suggestions first, then by priority.
4. **Final pass.** The rest are placed in decreasing
   `floor_log2(refs) * refs / (death - birth)`, ties to the lower quantity
   number (born first); refs are weighted by loop depth (1 at top level, 2
   in a loop). Each takes the *lowest-numbered* register free over its life:
   r0 first, skipping hard registers live there (arguments not yet copied,
   call results, call-clobbered registers if it crosses a call).

So among the block's temporaries, the shortest-lived (relative to its refs)
takes the lowest free register; a long-lived one gets what is left; a load
through a pointer that dies there reuses the pointer's register. A scratch
register that differs from the original means the original's quantities
were different: other lives, another tie, another suggestion. The shapes
below produced the original's registers in the selection (2026-12-30,
`tools/rewrite_pins.py`, which tries them mechanically and keeps a rewrite
only if the module stays exact; 73 pin replacements in 66 modules, 88
pins and 103 sites fewer in all):

| Pinned shape | Readable shape that matched | Why (local-alloc / regmove) |
| --- | --- | --- |
| A local read once from a field and used twice: `u16 h = *p; a = h & 1; b = (h & 2) >> 1;` with `h` pinned (0x08013E9C, 0x080269D8, 0x08118D20, 0x080F0EF4, 0x08068548, 0x080120F0, 0x08132268) | Read the field at each use: `a = *p & 1; b = (*p & 2) >> 1;` (CSE keeps one load) | The local is one SImode pseudo, so regmove ties the last two-address op to it; the field read reaches the ops as a fresh (or `subreg`) value and the output stays on the other operand (see "Two-address destinations") |
| A large constant OR/AND split into statements, the constant and the result pinned: `r = 512; r \|= flags;` (0x08013434, 0x08028BDC, 0x08028C34, 0x08029544, 0x0804DD54, 0x0804EBD0, 0x080C738C, 0x080E4CF4, 0x08122D74) | One expression, usually with the field read in it: `u32 r = 512 \| context->flags;`, `*shadow = 16384 \| control;` | The constant gets its own quantity and is copied into the result (`adds r0,r3,#0; orrs r0,r1`), which is the original's code; the split form ties the result to the constant and loses the copy |
| `v = field; v OP= k;` with `v` pinned (0x08097F04, 0x0802995C, 0x0808F638, 0x0813B6A4, 0x080EB740) | `v = field OP k;` | One pseudo fewer: the loaded value dies in the OP and shares the result's quantity |
| A pinned u32 scratch that only holds a 16-bit (or 8-bit) value (0x080A8194 `pointer_step = 708`, 0x08007AD0, 0x08023DBC, 0x0802F4F4, 0x0809CAF4, 0x080E13A8, 0x080EEB50, 0x08066AD0, 0x081242A0, 0x080261D8, 0x08030200; 16 of the 73 replacements) | Declare it with its real width: `u16 pointer_step = 708;`, `s16 component;` | Assigning a narrow local inserts the zero/sign extension at the definition instead of at the uses, which changes the insns and so the quantities; the declared width is visible this way |
| A pointer copied into a pinned local just to be dereferenced (0x080BB5C4 `count_address`, 0x080363C0 `flag_base`, 0x08021E3C `base`, 0x080273DC) | Use the expression: `count = list->count; ... list->count = old + 1;` | The extra pseudo lived across the block and pushed the temporaries up one register |
| A pin that is needed only while its neighbours are pinned (23 of the 73: 0x080B264C, 0x080535E8, 0x08057388, 0x0807C7E8, 0x08087FB8, 0x080C1EB4 ...) | Remove it together with the barriers on its variable and the pins of the variables in its definition | Pins and barriers on related values hold each other in place; tools/minimize_pins.py removes sites one at a time or in halves and keeps them |

Use `tools/regalloc_explain.py` on the unpinned candidate first: its
"local-alloc model" section replays `block_alloc` from the dump (registers
held by hard registers are inferred from the gaps), tries every single
reordering of the block's quantities, and reports which one gives the
original's register and what priority (refs or life) that needs, or that
none does (then the original has different ties: look at the table above).

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| A minimal pair, `f1(u8 *p, u8 *q) { u32 a = p[0], b = p[1]; q[0] = b; q[1] = a; }` | Which load's address dies in it? `b`'s load is the last use of `p`, so `b` takes p's r0 and `a` gets r2 (r1 holds `q`), whatever the store order | Storing `a` first does not move it: the tie, not the order, decides |
| Three loads stored in reverse order | The shortest life wins the lowest free register: the last load ties to the pointer (r0), the middle one gets r2, the first (longest) r3 | |
| `u32 r = *p \| 512; *p = r; return r;` against `u32 f = *p; u32 r = 512; r \|= f;` | The first keeps 512 in its own register and copies it (`adds r1,r3,#0`); the second ORs into the constant's register | Which of the two the original used is visible in the copy |
| A value computed into a call argument and the call result shifted into another register (`subs r1,r0,r1; ...; bl; asrs r1,r0,#8`), 0x0800CBFC | Is one local assigned twice, once as the argument and once from the result (`w = r - l; w = f(n, w) >> 8;`)? Observed (not traced in local-alloc.c): the twice-set local was tied neither to the subtraction's first operand nor to the call result | With one set each (`width = r - l; q = f(n, width) >> 8;`) both are tied (`subs r1,r1,r0`, `asrs r0,r0,#8`); a third set (`w >>= 8` as its own statement) adds a copy |

## Reload registers (round-robin)

Constants too large for an ADD immediate (struct offsets past 255, e.g.
`adds r3,r5,rX` after `ldr rX,=0x20E`) are reloads, not pseudos: combine folds
the constant into the PLUS and reload picks the register. `allocate_reload_reg`
walks the spill registers round-robin from the last one it handed out,
*across the whole function in insn order*, skipping registers live across the
insn. So a reload's register depends on the reloads of every earlier insn,
including insns that jump2 later deletes by cross-jumping. The greg dump's
"Spilling for insn N" lines list the per-insn needs; the final registers are
in the insn bodies. Post-reload `reload_cse_move2add` then rewrites a later
constant load into the same register as `subs rX,#d` when it knows rX's value.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x080BF7C4 (1,516 B): `ldr r0,=0x20E` then a fresh `movs r4,#129; lsls r4,#2` (0x204), where the candidate had `ldr r4,=0x20E` and `subs r4,#10` | Does an earlier arm that the original cross-jumps into a shared tail contain the tail's code itself? Writing the phase restore inline in that arm (with its own block-local pointer) instead of `goto` to the shared restore added the deleted copy's reloads (r3, r4), so the next reload wrapped to r0 | Reusing the function-scope `phase` pointer in the inline copy gave the copy different registers, so cross-jumping merged only part of it (28 bytes longer). Statement order, local index/position pointers and local types in the affected block did not change the reload register |
| 0x0801BDBC: two constant-zero stores into high registers (`movs r0,#0; mov r9,r0; mov r8,r0` in the original, a second `movs r6,#0` in the candidate) | Do other constant stores sit between them? `xs = 0; xe = 0; zs = 0; ze = 0;` interleaves a stack store and gives a fresh reload; the order `xs; zs; xe; ze` (the two register variables last) lets the second store reuse r0 (168 -> 48 with the other fixes) | |

## CSE equivalence paths (diagnostic)

CSE1 carries register/memory equivalences along a path: it follows a taken
conditional jump into a label that has one use and is preceded by a barrier
(`-fcse-follow-jumps`, on at -O2), and continues past a skipped `if` block
(`-fcse-skip-blocks`, invalidating what the block sets). So an else-if chain
and the code after an `if` without `else` usually share one equivalence
table with the code before them. Recompiling the candidate's `.i` with
`-fno-cse-follow-jumps` or `-fno-cse-skip-blocks` is a quick *diagnostic*
(never a build flag) for whether a substituted register or a forwarded store
comes from such a path.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x080223B4 (308 B): the original's last token test reads a copy of the cursor and increments the cursor itself; the candidate computes `cursor = input + 2` | With `-fno-cse-follow-jumps` the candidate gave the original `adds r3,#2`. Closed by shubshub `ee15e505` src/080223B4.c: the token reader is an inline taking the cursor *by value* plus `&decoder->input` as an out pointer, and the 0x01 token is written `*++cursor + 3; cursor++;` | Extra taken branches before the chain, a switch for the last three tokens, `input[1]` and a decoder-only signature all kept the substitution |
| 0x080224E8 (608 B): a stack decoder that inlines 0x08022298's init and 0x080223B4's step in a loop | Reuse the matched siblings' inline helpers verbatim, with the init as its own `static inline` taking the decoder pointer | The same init written directly on the local struct (`decoder.input = input; ...`) differed by 3 instructions |
| 0x0806F994 (296 B): the original rereads a byte right after storing its increment | The store and reread share the loop top's path (the frame-0 block is skipped), so CSE1 forwards the stored value | `do { } while (0)` / `for (;;) { break; }` around the increment or the test did not break the path |
| 0x0801BDBC: an inline helper `Push(s16 *out, u16 d, ...)` called with `&out->z` keeps the original's `adds r6, r2, #0` (a copy of the u16 argument used by the else arm) for x but not for z | cse_insn turns `(set A expr) (set B A)` into `(set B expr) (set A B)` only when the copy's *previous insn* sets A. For z the pointer parameter's setup `(set P (plus out 2))` lands between the argument and the copy of d, so no swap. Put the value parameter first (`Push(u16 d, s16 *out, ...)`), or pass a pointer that needs no insn | |
| 0x080AD66C (4,460 B, lane 19): halfword stores after a statement macro keep a zero-mask register born at the first store (`movs r1,#0; mov r8,r1` before `strh`, later reused for `subphase = 0`), and stored effect bytes are reused as arguments; the candidate rematerializes them after each macro | Is a statement macro written `do { ... } while (0)`? CSE1 ends its block at every NOTE_INSN_LOOP_END before loop.c (cse.c, cse_end_of_basic_block: "Cse'ing out the end of the loop is dangerous"), and a `do { } while (0)` leaves one, so equivalences (constant registers of the halfword RMW expansion, forwarded stores) die at each macro. Writing the macros as plain `{ ... }` blocks: 258 -> 130 on the plain-C rewrite, case 0 exact | A do-while(0) around one read also forces a fresh load, but in this function the original's fresh loads came from reusing one variable (next row) |
| 0x080AD66C (lane 19): a particle loop reads `particle->x >> 8` twice (bounds test, then Draw); the original reloads it into the *same* register (r6) and the candidate either reuses the first value (8 bytes short) or, with a second `draw_x` variable, gets other registers | Is the second read assigned to the same variable (`x = particle->x >> 8;` again before the call)? One pseudo spans both uses, so its live range and priority match the original's and the reload is kept: 56 -> 29, and lane 14's two-level do-while lever around draw_x was no longer needed | A fresh `int draw_x` with the do-while lever gave the fresh load but r2 instead of r6 |

## Constant-pool label numbering (translation unit)

agbcc numbers every constant-pool entry it forces to memory (`*.LCn`, one
counter for the whole translation unit, a fresh label per function). GCSE
hashes a `SYMBOL_REF` by its name string, so the `.LCn` spelling decides the
hash-bucket order of the hoisted constant loads, hence their pseudo numbers,
hence which pseudo wins a global-allocation priority tie (equal refs and live
length: the lower allocno is allocated first). The same function compiled
alone or after other functions can therefore swap two callee-saved registers.
To test it, prefix the candidate with a dummy function in a separate section
that forces N labels (N distinct `extern` symbols stored once) and sweep N;
only the label count before the function matters. This is a diagnostic: the
selected source must reproduce the label count with the original object's
real preceding functions, not with a dummy.

| Original operation / observed case | Useful source question | Counterexample / limit |
| --- | --- | --- |
| 0x08001244 (120 B): two hoisted address constants (`data_03002F58`, `data_03003168`) tie at 3 refs over 58 insns and come out r5/r6 swapped (6 instructions) | Which functions precede it in the original object? Count what each one consumes by compiling it with a probe function appended and reading the probe's first `*.LCn` in the `-dr` dump (functions use more labels than their RTL shows, e.g. 0x0800105C: 21 for 17 constants). A dummy-label sweep was exact at 9-12, 16-19, 26-29, 38, 67, 71 and 76 preceding labels; 0x08000EC8..0x08001194 consume exactly 38, and that range plus 0x08001244 compiled as one translation unit reproduces all of [0x08000EC8, 0x080012BC) (1,012 bytes, six functions) | Temporaries, statement order, chained-store order and declarations do not move the tie; a permuter run reached 5 of 6. Starting the unit at 0x08000FC8 (32 labels) or 0x080007C8 (81) is not exact; 0x08000A48, 0x080009AC and 0x080008E0 (67, 71, 76) would be. Selected as the object module `Object_08000EC8` (src/graphics/objects/08000ec8.c) |
