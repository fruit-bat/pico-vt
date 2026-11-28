#pragma once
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
#include "vt_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct
    {
        uint8_t row[(VT_SCREEN_MAX_COLS+7)>>3];
        vt_coord_t w;
    } vt_tabs_t;

    void vt_tabs_init(
        vt_tabs_t *t,  // The tabs structure
        vt_coord_t w,  // The width of the screen
        vt_coord_t tw  // The width of tabs (default 8)
    );

    // Change the width, keeping the tab stops already set. New columns get
    // the default stops and, as vt_tabs_init, the last column has one.
    void vt_tabs_resize(
        vt_tabs_t *t,  // The tabs structure
        vt_coord_t w,  // The new width of the screen
        vt_coord_t tw  // The width of tabs (default 8)
    );

    void vt_tabs_clear_all(
        vt_tabs_t *t   // The tabs structure
    );

    vt_coord_t vt_tabs_next(
        vt_tabs_t *t,  // The tabs structure
        vt_coord_t c,  // The cursor column,
        uint32_t n     // The number of tabs to move
    );

    vt_coord_t vt_tabs_prev(
        vt_tabs_t *t,  // The tabs structure
        vt_coord_t c,  // The cursor column
        uint32_t n     // The number of tabs to move
    );

    bool vt_tabs_is_tab(
        vt_tabs_t *t,  // The tabs structure
        vt_coord_t c   // The column
    );

    void vt_tabs_set_tab(
        vt_tabs_t *t,  // The tabs structure
        vt_coord_t c   // The column
    );
    
    void vt_tabs_clear_tab(
        vt_tabs_t *t,  // The tabs structure
        vt_coord_t c   // The column
    );

#ifdef __cplusplus
}
#endif
