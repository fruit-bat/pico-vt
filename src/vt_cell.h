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

// Set      Reset   Action
// ESC[0m		    reset all modes (styles and colors)
// ESC[1m	ESC[22m	set bold mode.
// ESC[2m	ESC[22m	set dim/faint mode.
// ESC[3m	ESC[23m	set italic mode.
// ESC[4m	ESC[24m	set underline mode.
// ESC[5m	ESC[25m	set blinking mode
// ESC[7m	ESC[27m	set inverse/reverse mode
// ESC[8m	ESC[28m	set hidden/invisible mode
// ESC[9m	ESC[29m	set strikethrough mode.
#define VT_CELL_FLAGS_NORMAL        (0)
#define VT_CELL_FLAGS_BOLD          (1<<0)
#define VT_CELL_FLAGS_DIM           (1<<1)
#define VT_CELL_FLAGS_ITALIC        (1<<2)
#define VT_CELL_FLAGS_UNDERLINE     (1<<3)
#define VT_CELL_FLAGS_BLINK         (1<<4)
#define VT_CELL_FLAGS_REVERSE       (1<<5)
#define VT_CELL_FLAGS_INVISIBLE     (1<<6)
#define VT_CELL_FLAGS_STRIKETHROUGH (1<<7)

typedef uint32_t vt_cell_t;
typedef uint32_t vt_cell_attr_t;
typedef uint8_t  vt_cell_flags_t;
typedef uint8_t  vt_cell_colour_t;

static inline vt_cell_t vt_cell_combine(vt_cell_attr_t cell, vt_char_t ch) {
    return cell | ch;
}

static inline vt_cell_attr_t vt_cell_get_attr(vt_cell_t cell) {
    return cell & ~0xff;
}

static inline vt_cell_attr_t vt_cell_flags_add(vt_cell_attr_t cell, vt_cell_flags_t flags)
{
    return cell | (((uint32_t)flags) << 24);
}

static inline vt_cell_attr_t vt_cell_fg_set(vt_cell_attr_t cell, vt_cell_colour_t fgci)
{
    return (cell & ~(0xff << 8)) | (((uint32_t)fgci) << 8);
}

static inline vt_cell_attr_t vt_cell_bg_set(vt_cell_attr_t cell, vt_cell_colour_t bgci)
{
    return (cell & ~(0xff << 16)) | (((uint32_t)bgci) << 16);
}

static inline vt_cell_colour_t vt_cell_fg_get(vt_cell_attr_t cell)
{
    return (cell >> 8) & 0xff;
}

static inline vt_cell_colour_t vt_cell_bg_get(vt_cell_attr_t cell)
{
    return (cell >> 16) & 0xff;
}

static inline vt_cell_attr_t vt_cell_flags_clear(vt_cell_attr_t cell, vt_cell_flags_t flags)
{
    return cell & ~(((uint32_t)flags) << 24);
}

static inline vt_cell_attr_t vt_cell_flags_get(vt_cell_attr_t cell)
{
    return cell >> 24;
}

static inline vt_char_t vt_cell_get_char(vt_cell_t cell) {
    return cell & 0xff;
} 

static inline vt_cell_attr_t vt_cell_enc_attr(
    const vt_cell_colour_t fgci,
    const vt_cell_colour_t bgci,
    const vt_cell_flags_t flags
){
    return (((uint32_t)fgci) << 8) | (((uint32_t)bgci) << 16) | (((uint32_t)flags) << 24);
}

#ifdef __cplusplus
}
#endif
