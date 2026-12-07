// A texture copy kept inside both images (dm/gfx/vk_android/vka_copyclip.h, vka_exec.c copy_t2t): Cult of the Lamb (issue #1499) copies its 1920x1080 frame into
// smaller dynamic-resolution targets, and the unclipped copy wrote past the destination's memory
#include <stdio.h>
#include "../../gfx/vk_android/vka_copyclip.h"
static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
int main(void) {
    int64_t w, h;
    w = 1920; h = 1080;   // the frame into a 1709x961 target: the target's size
    CHECK(vkcc_clip(0, 0, 0, 0, &w, &h, 1920, 1080, 1709, 961) && w == 1709 && h == 961, "into a smaller target: %lldx%lld", (long long)w, (long long)h);
    w = 1530; h = 861;    // a copy that fits is left as it is
    CHECK(vkcc_clip(0, 0, 0, 0, &w, &h, 1920, 1080, 1920, 1080) && w == 1530 && h == 861, "fits: %lldx%lld", (long long)w, (long long)h);
    w = 1920; h = 1080;   // a smaller source clips too
    CHECK(vkcc_clip(0, 0, 0, 0, &w, &h, 1361, 766, 1920, 1080) && w == 1361 && h == 766, "from a smaller source: %lldx%lld", (long long)w, (long long)h);
    w = 100; h = 100;     // offsets count: 50 left on the destination's right, 30 at the source's bottom
    CHECK(vkcc_clip(10, 970, 1659, 0, &w, &h, 1920, 1000, 1709, 961) && w == 50 && h == 30, "with offsets: %lldx%lld", (long long)w, (long long)h);
    w = 16; h = 16;       // nothing inside: past the edge, or a negative offset
    CHECK(!vkcc_clip(0, 0, 1709, 0, &w, &h, 1920, 1080, 1709, 961), "past the destination's edge");
    w = 16; h = 16;
    CHECK(!vkcc_clip(-1, 0, 0, 0, &w, &h, 1920, 1080, 1709, 961), "negative source offset");
    w = 0; h = 16;
    CHECK(!vkcc_clip(0, 0, 0, 0, &w, &h, 1920, 1080, 1709, 961), "empty copy");
    printf("%s\n", fails ? "FAILED" : "ok"); return fails != 0;
}
