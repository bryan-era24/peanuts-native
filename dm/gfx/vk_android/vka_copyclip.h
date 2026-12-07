// PEANUTS: a texture copy's rectangle kept inside both images (vka_exec.c copy_t2t). Header-only so the host test (dm/host/tests/t_android_copyclip.c) builds it
#pragma once
#include <stdint.h>
// A same-size copy of w x h texels from (sx, sy) of a source level sw x sh to (dx, dy) of a destination level dw x h: the part inside both levels. 1 = something is
// left (*w, *h the clipped size, the offsets unchanged: the copy keeps its origin), 0 = nothing inside both (a negative offset, or one past the level's edge)
static inline int vkcc_clip(int64_t sx, int64_t sy, int64_t dx, int64_t dy, int64_t *w, int64_t *h, uint32_t sw, uint32_t sh, uint32_t dw, uint32_t dh) {
    if (sx < 0 || sy < 0 || dx < 0 || dy < 0 || *w <= 0 || *h <= 0) return 0;
    if (*w > (int64_t)sw - sx) *w = (int64_t)sw - sx;
    if (*w > (int64_t)dw - dx) *w = (int64_t)dw - dx;
    if (*h > (int64_t)sh - sy) *h = (int64_t)sh - sy;
    if (*h > (int64_t)dh - dy) *h = (int64_t)dh - dy;
    return *w > 0 && *h > 0;
}
