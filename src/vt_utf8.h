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
#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif

// Substituted for invalid UTF-8
#define VT_UTF8_REPLACEMENT 0xFFFD

// UTF-8 decoder state
typedef struct {
    uint32_t cp;  // Code point being decoded
    uint32_t min; // Smallest valid code point for the sequence (rejects overlong forms)
    uint8_t need; // Continuation bytes still needed
} vt_utf8_t;

void vt_utf8_init(
    vt_utf8_t *u
);

// True if part way through a multi-byte sequence
static inline bool vt_utf8_busy(
    const vt_utf8_t *u
) {
    return u->need != 0;
}

// Decode one byte, writing 0, 1 or 2 code points to out and returning how many.
// Invalid input gives VT_UTF8_REPLACEMENT. A byte that interrupts a sequence
// gives the replacement followed by the result of decoding that byte.
uint32_t vt_utf8_decode(
    vt_utf8_t *u,
    uint8_t b,
    uint32_t out[2]
);

#ifdef __cplusplus
}
#endif
