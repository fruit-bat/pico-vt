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
#include "vt_tabs.h"
#include <string.h>
#include <assert.h>

int main() {

    vt_tabs_t t;
    vt_tabs_init(
        &t, // Tabs structure
        16, // Width of 16
        5   // Tab stop every 5
    );
    //printf("%s\n", (char*)&t.row);
    //                      0000000000111111
    //                      0123456789012345
    const char* expected = "*    *    *    *";
    for(vt_coord_t i = 0; i < 16; ++i) {
        assert(vt_tabs_is_tab(&t, i) == (expected[i] == '*'));
    }

    assert(vt_tabs_next(&t, 12, 1) == 15);
    assert(vt_tabs_next(&t, 15, 1) == 15);
    assert(vt_tabs_next(&t, 0, 1) == 5);
    assert(vt_tabs_next(&t, 0, 2) == 10);
    assert(vt_tabs_prev(&t, 8, 1) == 5);
    assert(vt_tabs_prev(&t, 5, 1) == 0);
    assert(vt_tabs_prev(&t, 0, 1) == 0);
    assert(vt_tabs_prev(&t, 8, 5) == 0);
    assert(vt_tabs_next(&t, 8, 5) == 15);
    assert(vt_tabs_prev(&t, 15, 2) == 5);

    vt_tabs_clear_all(&t);

    for(vt_coord_t i = 0; i < 16; ++i) {
        assert(!vt_tabs_is_tab(&t, i));
    }

    assert(vt_tabs_prev(&t, 8, 1) == 8);
    assert(vt_tabs_next(&t, 8, 1) == 8);

    // Resizing keeps the stops that were set and adds the defaults beyond
    vt_tabs_init(&t, 16, 5);
    vt_tabs_clear_tab(&t, 5);
    vt_tabs_set_tab(&t, 7);
    vt_tabs_resize(&t, 23, 5);
    //                              00000000001111111111222
    //                              01234567890123456789012
    const char* expected_grow   = "*      *  *    *    * *";
    for(vt_coord_t i = 0; i < 23; ++i) {
        assert(vt_tabs_is_tab(&t, i) == (expected_grow[i] == '*'));
    }
    assert(vt_tabs_next(&t, 20, 1) == 22);

    // Shrinking gives the new last column a stop
    vt_tabs_resize(&t, 13, 5);
    const char* expected_shrink = "*      *  * *";
    for(vt_coord_t i = 0; i < 13; ++i) {
        assert(vt_tabs_is_tab(&t, i) == (expected_shrink[i] == '*'));
    }
    assert(vt_tabs_next(&t, 10, 5) == 12);

    printf("all ok\n");
    return 0;
}   


