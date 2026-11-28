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

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include "vt_tabs.h"

inline static bool _vt_tabs_is_tab(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t c   // The column
) {
    return t->row[c >> 3] & (1 << (c & 7));
}

inline static void _vt_tabs_set_tab(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t c   // The column
) {
    t->row[c >> 3] |= 1 << (c & 7);
}

inline static void _vt_tabs_clear_tab(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t c   // The column
) {
    t->row[c >> 3] &= ~(1 << (c & 7));
}

void vt_tabs_init(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t w,  // The width of the screen
    vt_coord_t tw  // The width of tabs (default 8)
) {
    if (w > VT_SCREEN_MAX_COLS) w = VT_SCREEN_MAX_COLS;
    for (vt_coord_t i = 0; i < w; i++) {
        if (i % tw == 0) _vt_tabs_set_tab(t, i);
        else _vt_tabs_clear_tab(t, i);
    }
    _vt_tabs_set_tab(t, w - 1);
    t->w = w;
}

void vt_tabs_resize(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t w,  // The new width of the screen
    vt_coord_t tw  // The width of tabs (default 8)
) {
    if (w > VT_SCREEN_MAX_COLS) w = VT_SCREEN_MAX_COLS;
    if (w == 0) w = 1;
    const vt_coord_t ow = t->w;
    if (w > ow) {
        // The old last column only had a stop for being the last column
        if ((ow - 1) % tw != 0) _vt_tabs_clear_tab(t, ow - 1);
        for (vt_coord_t i = ow; i < w; i++) {
            if (i % tw == 0) _vt_tabs_set_tab(t, i);
            else _vt_tabs_clear_tab(t, i);
        }
    }
    _vt_tabs_set_tab(t, w - 1);
    t->w = w;
}

void vt_tabs_clear_all(
    vt_tabs_t *t  // The tabs structure
) {
    for (vt_coord_t i = 0; i < t->w; i++) _vt_tabs_clear_tab(t, i);
}

static vt_coord_t vt_tabs_next_one(
    vt_tabs_t *t, // The tabs structure
    vt_coord_t c  // The cursor column
) {
    const vt_coord_t s = c  + 1;
    if (s >= t->w) return c;
    for(vt_coord_t i = s; i < t->w; ++i) {
        if(_vt_tabs_is_tab(t, i)) return i;
    }
    return c;
}

vt_coord_t vt_tabs_next(
    vt_tabs_t *t, // The tabs structure
    vt_coord_t c, // The cursor column
    uint32_t n     // The number of tabs to move
) {
    while(n--) {
        vt_coord_t ct = vt_tabs_next_one(t, c);
        if (c == ct) return ct;
        c = ct;
    }
    return c;
}

static vt_coord_t vt_tabs_prev_one(
    vt_tabs_t *t, // The tabs structure
    vt_coord_t c  // The cursor column
) {
    for(vt_coord_t i = c; i > 0; --i) {
        const vt_coord_t s = i - 1;
        if(_vt_tabs_is_tab(t, s)) return s;
    }
    return c;
}

vt_coord_t vt_tabs_prev(
    vt_tabs_t *t, // The tabs structure
    vt_coord_t c, // The cursor column
    uint32_t n     // The number of tabs to move
) {
    while(n--) {
        vt_coord_t ct = vt_tabs_prev_one(t, c);
        if (c == ct) return ct;
        c = ct;
    }
    return c;
}

bool vt_tabs_is_tab(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t c   // The column
) {
    return _vt_tabs_is_tab(t, c);
}

void vt_tabs_set_tab(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t c   // The column
) {
    _vt_tabs_set_tab(t, c);
}

void vt_tabs_clear_tab(
    vt_tabs_t *t,  // The tabs structure
    vt_coord_t c   // The column
) {
    _vt_tabs_clear_tab(t, c);
}

