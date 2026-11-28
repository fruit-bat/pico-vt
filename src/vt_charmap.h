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

// Maps a Unicode code point to the 8 bit glyph stored in a cell. Provide one
// to match the display font (e.g. CP437); vt_charmap_ascii is the default.
typedef vt_char_t (*vt_charmap_t)(
    uint32_t cp
);

// The number of cells a code point occupies: 0 (combining marks, format and
// C1 controls), 2 (East Asian wide and emoji) or 1. An approximation of wcwidth().
uint32_t vt_charmap_width(
    uint32_t cp
);

// The Unicode code point for ch in the DEC special graphics (line drawing)
// set, or ch unchanged if it is outside 0x5F-0x7E
uint32_t vt_charmap_dec_graphics(
    vt_char_t ch
);

// Map to printable ASCII (0x20-0x7E) for an ASCII only font. Line drawing and
// symbols use the ncurses ASCII fallbacks, accented Latin-1 letters lose their
// accents and anything else is '?'.
vt_char_t vt_charmap_ascii(
    uint32_t cp
);

#ifdef __cplusplus
}
#endif
