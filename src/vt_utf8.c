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

#include "vt_utf8.h"

void vt_utf8_init(
    vt_utf8_t *u
) {
    u->cp = 0;
    u->min = 0;
    u->need = 0;
}

// Start a sequence, or decode a single byte character
static uint32_t vt_utf8_start(
    vt_utf8_t *u,
    uint8_t b,
    uint32_t *out
) {
    if (b < 0x80) {
        *out = b;
        return 1;
    }
    if (b >= 0xC2 && b <= 0xDF) {
        u->cp = b & 0x1F; u->need = 1; u->min = 0x80;
        return 0;
    }
    if (b >= 0xE0 && b <= 0xEF) {
        u->cp = b & 0x0F; u->need = 2; u->min = 0x800;
        return 0;
    }
    if (b >= 0xF0 && b <= 0xF4) {
        u->cp = b & 0x07; u->need = 3; u->min = 0x10000;
        return 0;
    }
    // A stray continuation byte, an overlong lead (C0, C1) or out of range lead (F5-FF)
    *out = VT_UTF8_REPLACEMENT;
    return 1;
}

uint32_t vt_utf8_decode(
    vt_utf8_t *u,
    uint8_t b,
    uint32_t out[2]
) {
    if (u->need == 0) return vt_utf8_start(u, b, out);

    if ((b & 0xC0) != 0x80) {
        // Interrupted: replace the incomplete sequence and start again with this byte
        u->need = 0;
        out[0] = VT_UTF8_REPLACEMENT;
        return 1 + vt_utf8_start(u, b, out + 1);
    }

    u->cp = (u->cp << 6) | (b & 0x3F);
    if (--u->need) return 0;

    // Reject overlong forms, surrogates and values beyond Unicode
    const uint32_t cp = u->cp;
    const bool ok = cp >= u->min && cp <= 0x10FFFF && (cp < 0xD800 || cp > 0xDFFF);
    out[0] = ok ? cp : VT_UTF8_REPLACEMENT;
    return 1;
}
