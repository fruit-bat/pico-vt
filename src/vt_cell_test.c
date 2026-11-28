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
 * cc -Wall vt_cell.c vt_cell_test.c 
 * 
 * ./a.out
 *
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "vt_cell.h"
#include <string.h>
#include <assert.h>

int main() {

    assert(sizeof(vt_cell_t) == 4);

    {
        vt_cell_attr_t c1 = vt_cell_enc_attr(1,2,0);
        vt_cell_t c3 = vt_cell_combine(c1, 42);
        assert(vt_cell_get_attr(c3) == c1);
    }
    {
        vt_cell_attr_t c1 = vt_cell_enc_attr(1,2,0);
        vt_cell_attr_t c2 = vt_cell_bg_set(c1, 5);
        vt_cell_attr_t c3 = vt_cell_fg_set(c2, 7);
        assert(vt_cell_bg_get(c3) == 5);
        assert(vt_cell_fg_get(c3) == 7);
    }

    printf("all ok\n");
    return 0;
}   


