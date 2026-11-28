/* Copyright (c) 2025 fruit-bat
 * SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
/* Build instructions:
 *
 * ./vt_tabs_test.sh
 *
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "vt_pallet.h"
#include <string.h>
#include <assert.h>

typedef unsigned long lu;

void vt_pallet_make_cb(
    void *d,
    vt_cell_colour_t i,
    uint32_t r,
    uint32_t g,
    uint32_t b
) {
    printf("%lu %03lu %03lu %03lu\n", (lu)i, (lu)r, (lu)g, (lu)b);
    uint8_t (*rgb)[3] = d;
    rgb[i][0] = r;
    rgb[i][1] = g;
    rgb[i][2] = b;
}

// Exact palette colours map back to themselves
void test_rgb_to_256_exact(uint8_t rgb[256][3]) {
    for (uint32_t i = 16; i < 256; ++i) {
        assert(vt_pallet_rgb_to_256(rgb[i][0], rgb[i][1], rgb[i][2]) == i);
    }
}

void test_rgb_to_256_nearest() {
    assert(vt_pallet_rgb_to_256(0, 0, 0) == 16);
    assert(vt_pallet_rgb_to_256(255, 255, 255) == 231);
    assert(vt_pallet_rgb_to_256(255, 0, 0) == 196);
    assert(vt_pallet_rgb_to_256(250, 5, 10) == 196);         // Nearly red
    assert(vt_pallet_rgb_to_256(100, 100, 100) == 241);      // Grey 98 beats cube 95 (not grey 108)
    assert(vt_pallet_rgb_to_256(128, 128, 128) == 244);      // Grey ramp 128
    assert(vt_pallet_rgb_to_256(10, 10, 12) == 232);         // Near black is grey 8, not cube 0
    assert(vt_pallet_rgb_to_256(1000, 1000, 1000) == 231);   // Out of range values clamp
}

int main() {
    uint8_t rgb[256][3];
    vt_pallet_make_256_colours(rgb, vt_pallet_make_cb);

    // Bright cyan was previously yellow
    assert(rgb[14][0] == 85 && rgb[14][1] == 255 && rgb[14][2] == 255);

    test_rgb_to_256_exact(rgb);
    test_rgb_to_256_nearest();
    printf("all ok\n");
}
