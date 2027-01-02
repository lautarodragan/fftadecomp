/* SlideAlongCells: [0x0801BDBC, 0x0801C918), 2,908 bytes, uncatalogued range.
 * Map collision step for a moving object: `from` is the old and `to` the new
 * position (s16 x, y, z; cells are 32 x 16 x 32 units), `size` the object's
 * square footprint and `mode` the collision flags.  Returns 1 when `to` was
 * corrected.  No direct caller was found (no BL and no literal pointer).
 *
 *  1. Fall (inline): when `to` moved down but stays above 0, scan the 3 x 3
 *     cells under the footprint (IsInsideGrid bounds, GetCellSurfaceHeight height,
 *     GetCellFlags flags, the cell-offset table at 0x0814986C) and lift
 *     `to->y` to the highest overlapping floor; with mode & 0x10 it also
 *     slides off a corner/edge step (GetCellHeight).
 *  2. Walls: the three cells ahead of the old cell in the direction of
 *     motion (diagonal: x-neighbour, z-neighbour, corner), each tested by the
 *     inline TestCell (cell record via GetMapCell, height against the
 *     context's y, then the box overlap), and the largest push per axis is
 *     added to `to`.
 *
 * Layout (frame 280, locals 0..127): every inline helper's frame is one temp
 * slot (Fall's box/cbox/conversion frame at sp+32..63, freed and merged so
 * that block 2's push[3]/hit[3] reuse it); Cell2/Cell3 are 4-byte SImode
 * structs whose address is taken, so they are put on the stack late
 * (sp+100..127).  `height` is one variable for the loop's cell height and the
 * centre cell's height after the loop (agbcc does not split live ranges).
 *
 * Allocation facts that are invisible in the source but fix the bytes
 * (lanes 10-12, docs/near-miss-triage.md):
 *  - The z overlap test sits in three nested `do { } while (0)`: flow weights
 *    each reference by its loop depth, so the two references of `n++` count
 *    at depth 6 instead of 3 and `n` (18 -> 24 weighted refs) outranks the
 *    cbox pointer for r8 (global.c priority = log2(refs) * refs / live length; `n`
 *    has its live length doubled by update_equiv_regs because its first set
 *    in insn order is the constant 0).
 *  - The spill slots sp+244..272 belong to pseudos that GCSE's PRE creates in
 *    expression hash-bucket order; the table has max_cuid / 2 | 1 buckets, so
 *    the insn count at GCSE time decides the slot order.  The s16
 *    CellToWorld parameters and the s16 flags/hit/any/mx/mz/moved locals add
 *    sign/zero extensions that combine removes later (1382 -> 1421 insns,
 *    711 buckets, the original's order); the generated code is unchanged.
 *  - The new height is computed in the open (an int temporary rather than an
 *    inline helper's parameters), so jump threading after CSE2 sees the same
 *    compare as the `best != to->y` test and threads that exit to the -1. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct { s16 x, y, z; } Vec3;
typedef struct { s16 x, z; } Vec2;
typedef struct { s8 x, y, z; } Cell3;
typedef struct { s8 x, z; } Cell2;
typedef struct { s16 x0, z0, x1, z1; u16 w, h; } Box;

typedef struct {
    Vec3 *from;
    Vec3 *to;
    Box self;
    Box cell;
    s16 y;
    s16 cell_y;
} CollisionContext;

extern const Vec2 data_0814986C[3][3];

u8 *GetMapCell(u8 column, u8 row);
u8 GetCellHeight(u8 column, u8 row);
s16 GetCellSurfaceHeight(u8 column, u8 row, u8 mode);
u8 GetCellFlags(u8 x, u8 y);
u8 IsInsideGrid(s16 x, s16 y);

static inline void WorldToCellXYZ(s16 *x, s16 *y, s16 *z, s16 px, s16 py, s16 pz)
{
    *x = px >> 5;
    *y = py >> 4;
    *z = pz >> 5;
}

static inline void WorldToCell(Cell3 *c, Vec3 *p)
{
    s16 x, y, z;

    WorldToCellXYZ(&x, &y, &z, p->x, p->y, p->z);
    c->x = x;
    c->y = y;
    c->z = z;
}

static inline void CellToWorld(s16 *x, s16 *y, s16 *z, s16 cx, s16 cy, s16 cz)
{
    *x = cx * 32 + 16;
    *y = cy * 16;
    *z = cz * 32 + 16;
}

static inline void CellCenter3(Cell3 *c, Vec3 *out)
{
    CellToWorld(&out->x, &out->y, &out->z, c->x, c->y, c->z);
}

static inline void CellCenter(Cell2 *c, Vec2 *out)
{
    s16 y;

    CellToWorld(&out->x, &y, &out->z, c->x, 0, c->z);
}

static inline void SetBox(Box *b, Vec3 *p, u16 size)
{
    b->x0 = p->x - (size >> 1);
    b->x1 = p->x + (size >> 1);
    b->z0 = p->z - (size >> 1);
    b->z1 = p->z + (size >> 1);
    b->w = size;
    b->h = size;
}

static inline void InitContext(CollisionContext *c, Vec3 *to, u16 size)
{
    c->self.x0 = to->x - (size >> 1);
    c->self.x1 = to->x + (size >> 1);
    c->self.z0 = to->z - (size >> 1);
    c->self.z1 = to->z + (size >> 1);
    c->self.w = size;
    c->self.h = size;
    c->y = to->y;
}

static inline void PushX(u16 d, s16 *out, Box *a, Box *b)
{
    s16 sd = d;

    if (sd >= 0) {
        if (sd < a->w)
            *out = d - a->w;
    } else if (sd > -b->w) {
        u16 w = b->w;

        *out = w + d;
    }
}

static inline void PushZ(u16 d, s16 *out, Box *a, Box *b)
{
    s16 sd = d;

    if (sd >= 0) {
        if (sd < a->h)
            *out = d - a->h;
    } else if (sd > -b->h) {
        u16 h = b->h;

        *out = h + d;
    }
}

static inline u8 Overlap(Vec2 *out, Box *a, Box *b)
{
    out->x = 0;
    out->z = 0;
    PushX(b->x0 - a->x0, &out->x, a, b);
    PushZ(b->z0 - a->z0, &out->z, a, b);
    return *(u32 *)out != 0;
}

static inline u8 TestCell(CollisionContext *c, Vec2 *push, s8 *x, s8 *z, u8 axis, u8 mode)
{
    s16 blocked = 0;
    u8 *rec = 0;

    if (IsInsideGrid(*x, *z))
        rec = GetMapCell(*x, *z);

    if ((rec[1] & 2) && (mode & 0x20))
        blocked = 1;
    if (rec != 0 && !blocked) {
        if (c->from->y != c->to->y) {
            if (c->cell_y <= c->y)
                return 0;
        } else {
            s16 hit = 0;

            if ((mode & 2) && c->cell_y < c->y)
                hit = 1;
            if ((mode & 4) && c->cell_y > c->y)
                hit = 1;
            if (!hit)
                return 0;
        }
    }
    if (!Overlap(push, &c->self, &c->cell))
        return 0;
    if (axis == 1) {
        if (push->z == 0)
            return 0;
        push->z = 0;
    } else if (axis == 2) {
        if (push->x == 0)
            return 0;
        push->x = 0;
    }
    return 1;
}

static inline u32 Fall(Vec3 *from, Vec3 *to, u16 size, u8 mode)
{
    u32 moved = 0;
    int limit = from->y;
    u8 count = 0;
    s16 off_x1 = 0, off_z2 = 0, off_x3 = 0, off_z3 = 0;
    Cell3 cell;
    Vec3 center;
    Box box;
    Box cbox;
    s16 xs, xe, zs, ze;
    s16 dx, dz;
    s16 best;
    s16 height;
    s16 h1, h2, h3;

    WorldToCell(&cell, to);
    CellCenter3(&cell, &center);

    SetBox(&box, to, size);

    xs = 0;
    zs = 0;
    xe = 0;
    ze = 0;
    if (to->x < center.x)
        xs = -1;
    else if (to->x > center.x)
        xe = 1;
    if (to->z < center.z)
        zs = -1;
    else if (to->z > center.z)
        ze = 1;

    best = to->y;
    h1 = 0;
    h2 = 0;
    h3 = 0;
    cbox.w = 32;
    cbox.h = 32;

    for (dz = zs; dz <= ze; dz++) {
        for (dx = xs; dx <= xe; dx++) {
            s16 ox, oz;
            u8 n = 0;
            u32 flags;

            if (!IsInsideGrid(cell.x + dx, cell.z + dz))
                continue;
            height = GetCellSurfaceHeight((u8)(cell.x + dx), (u8)(cell.z + dz), mode) << 4;
            if (height > limit)
                continue;
            cbox.x0 = center.x - 16;
            cbox.z0 = center.z - 16;
            cbox.x0 += data_0814986C[dz + 1][dx + 1].x;
            cbox.x1 = cbox.x0 + 32;
            cbox.z0 += data_0814986C[dz + 1][dx + 1].z;
            cbox.z1 = cbox.z0 + 32;

            ox = cbox.x0 - box.x0;
            if (ox >= 0) {
                if (ox < box.w) {
                    ox -= box.w;
                    n = 1;
                }
            } else if (ox > -32) {
                ox += 32;
                n = 1;
            }
            oz = cbox.z0 - box.z0;
            do {
                do {
                    do {
                        if (oz >= 0) {
                            if (oz >= box.h)
                                break;
                            oz -= box.h;
                        } else {
                            if (oz <= -32)
                                break;
                            oz += 32;
                        }
                        n++;
                    } while (0);
                } while (0);
            } while (0);
            if (n < 2)
                continue;

            flags = GetCellFlags((u8)(cell.x + dx), (u8)(cell.z + dz));
            if (flags != 0 && (flags & 2) && (mode & 0x20))
                continue;

            if (mode & 0x10) {
                count++;
                if (dx != 0) {
                    if (dz != 0) {
                        h3 = height;
                        off_x3 = ox;
                        off_z3 = oz;
                    } else {
                        h1 = height;
                        off_x1 = ox;
                    }
                } else if (dz != 0) {
                    h2 = height;
                    off_z2 = oz;
                }
            }
            if (height > best)
                best = height;
        }
    }

    if ((mode & 0x10) && count > 1 && best != to->y) {
        height = GetCellHeight(cell.x, cell.z) << 4;

        if (h3 != 0) {
            if (height != h1 && height != h2) {
                if (height < h3) {
                    to->x += off_x3;
                    to->z += off_z3;
                } else if (height > h3) {
                    to->x += off_x3;
                    to->z += off_z3;
                }
            } else if (height != h2) {
                if (height < h3)
                    to->z += off_z3;
                else if (height > h3)
                    to->z += off_z3;
            } else if (height != h1) {
                if (height < h3)
                    to->x += off_x3;
                else if (height > h3)
                    to->x += off_x3;
            }
            if (height < best) {
                if (to->y < height)
                    best = height;
                else
                    best = to->y;
            }
        } else if (h1 != 0) {
            if (height != h1) {
                to->x += off_x1;
                if (height < h1) {
                    if (to->y < height)
                        best = height;
                    else
                        best = to->y;
                }
            }
        } else if (h2 != 0) {
            if (height != h2) {
                to->z += off_z2;
                if (height < h2) {
                    if (to->y < height)
                        best = height;
                    else
                        best = to->y;
                }
            }
        }
    }

    {
        int t;
        s16 y;

        /* New height or -1 (unchanged); with the test written out here the
         * `best == to->y` exit above threads straight to the -1 arm. */
        if (best == to->y)
            t = -1;
        else
            t = best;
        y = t;
        if (y != -1) {
            to->y = y;
            return 1;
        }
    }
    return 0;
}

u32 SlideAlongCells(Vec3 *from, Vec3 *to, u16 size, u8 mode)
{
    Cell2 cells[3];
    Vec2 pos[3];
    Vec2 delta;
    s16 moved;
    s16 i;
    Cell3 c3;
    Cell2 ca;
    Cell2 cb;

    moved = 0;
    if (*(u32 *)from == *(u32 *)to && from->z == to->z)
        return 0;

    delta.x = to->x - from->x;
    delta.z = to->z - from->z;

    WorldToCell(&c3, from);
    ca.x = c3.x;
    ca.z = c3.z;

    WorldToCell(&c3, to);
    cb.x = c3.x;
    cb.z = c3.z;
    GetCellSurfaceHeight(cb.x, cb.z, mode);

    if (to->y < from->y && to->y > 0)
        if (Fall(from, to, size, mode))
            moved = 1;

    {
        Cell2 dir;
        u8 num = 1;
        u8 axis = 0;
        u8 quad = 0;
        Vec2 push[3];
        u8 hit[3];
        CollisionContext ctx;
        Vec2 total;
        s16 any;
        s16 mx, mz;

        ctx.from = from;
        ctx.to = to;
        InitContext(&ctx, to, size);

        mx = from->x != to->x;
        mz = from->z != to->z;
        if (mx) {
            if (mz) {
                dir.x = 1;
                if (delta.x < 0)
                    dir.x = -1;
                dir.z = 1;
                if (delta.z < 0)
                    dir.z = -1;
                cells[0].x = ca.x + dir.x;
                cells[0].z = ca.z;
                cells[1].x = ca.x;
                cells[1].z = ca.z + dir.z;
                cells[2].x = ca.x + dir.x;
                cells[2].z = ca.z + dir.z;
                num = 2;
                quad = (dir.x >= 0) ? 1 : 0;
                quad |= (dir.z >= 0) ? 2 : 0;
            } else {
                dir.x = 1;
                if (delta.x < 0)
                    dir.x = -1;
                cells[0].x = ca.x + dir.x;
                cells[0].z = ca.z - 1;
                cells[1].x = ca.x + dir.x;
                cells[1].z = ca.z;
                cells[2].x = ca.x + dir.x;
                cells[2].z = ca.z + 1;
                axis = 1;
            }
        } else if (mz) {
            dir.z = 1;
            if (delta.z < 0)
                dir.z = -1;
            cells[0].x = ca.x - 1;
            cells[0].z = ca.z + dir.z;
            cells[1].x = ca.x;
            cells[1].z = ca.z + dir.z;
            cells[2].x = ca.x + 1;
            cells[2].z = ca.z + dir.z;
            axis = 2;
        } else {
            num = 0;
        }

        if (num == 0)
            return moved;

        any = 0;
        total.x = 0;
        total.z = 0;
        ctx.cell.w = 32;
        ctx.cell.h = 32;

        i = 2;
        do {
            s8 px, pz;
            s16 h;
            u8 result;

            CellCenter(&cells[i], &pos[i]);
            h = GetCellSurfaceHeight(cells[i].x, cells[i].z, mode);
            ctx.cell.x0 = pos[i].x - 16;
            ctx.cell.x1 = pos[i].x + 16;
            ctx.cell.z0 = pos[i].z - 16;
            ctx.cell.z1 = pos[i].z + 16;
            ctx.cell_y = h << 4;
            px = cells[i].x;
            pz = cells[i].z;
            hit[i] = 0;

            result = TestCell(&ctx, &push[i], &px, &pz, axis, mode);
            if (result) {
                hit[i] = 1;
                any = 1;
            }
        } while (i-- > 0);

        if (!any)
            return moved;

        if (num == 2) {
            if (hit[0] || hit[1]) {
                hit[2] = 0;
                if (hit[0]) {
                    if (hit[1]) {
                        push[0].z = 0;
                        push[1].x = 0;
                    } else {
                        push[0].z = 0;
                    }
                } else {
                    push[1].x = 0;
                }
            } else if (push[2].x == 0 || push[2].z == 0) {
                hit[2] = 0;
            } else {
                Vec2 cc;
                s16 ex, ez;

                CellCenter(&ca, &cc);
                ex = from->x - cc.x;
                ez = from->z - cc.z;
                if (ex < 0)
                    ex = -ex;
                if (ez < 0)
                    ez = -ez;
                if (ex < ez)
                    push[2].z = 0;
                else if (ex > ez)
                    push[2].x = 0;
                else if (quad == 0)
                    push[2].z = 0;
                else if (quad == 1)
                    push[2].x = 0;
                else if (quad == 2)
                    push[2].x = 0;
                else
                    push[2].z = 0;
            }
        }

        i = 2;
        do {
            if (hit[i]) {
                if (push[i].x != 0) {
                    if (push[i].x < 0) {
                        if (push[i].x < total.x)
                            total.x = push[i].x;
                    } else if (push[i].x > total.x) {
                        total.x = push[i].x;
                    }
                }
                if (push[i].z != 0) {
                    if (push[i].z < 0) {
                        if (push[i].z < total.z)
                            total.z = push[i].z;
                    } else if (push[i].z > total.z) {
                        total.z = push[i].z;
                    }
                }
            }
        } while (i-- > 0);
        if (total.x != 0) {
            to->x += total.x;
            moved = 1;
        }
        if (total.z != 0) {
            to->z += total.z;
            moved = 1;
        }
    }
    return moved;
}
