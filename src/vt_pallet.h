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
#include "vt_cell.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef void (*vt_pallet_make_cb_t)(
    void *d,
    vt_cell_colour_t i,
    uint32_t r,
    uint32_t g,
    uint32_t b
);

void vt_pallet_make_256_colours(
    void *d,
    vt_pallet_make_cb_t cb
);

// The red, green and blue (0-255) of colour i in the 256 colour palette
void vt_pallet_get_rgb(
    vt_cell_colour_t i,
    uint32_t *r,
    uint32_t *g,
    uint32_t *b
);

// The nearest colour to r, g, b (0-255 each) in the 6x6x6 cube or grey ramp
// of the 256 colour palette (16-255, as xterm). The first 16 colours are not
// used as they are often customised.
vt_cell_colour_t vt_pallet_rgb_to_256(
    uint32_t r,
    uint32_t g,
    uint32_t b
);

#ifdef __cplusplus
}
#endif 

