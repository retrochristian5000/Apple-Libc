/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 WHP contributors
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */
/* Test the fork's implementation under a private symbol, not host libc. */
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

extern long whp_a64l(const char *);

static void
check(const char *s, long expected, int expected_errno)
{
    errno = 0;
    long actual = whp_a64l(s);
    if (actual != expected || errno != expected_errno) {
        fprintf(stderr, "a64l(%s): got %ld, errno %d; expected %ld, errno %d\n",
            s ? s : "(null)", actual, errno, expected, expected_errno);
        exit(EXIT_FAILURE);
    }
}

int
main(void)
{
    static const char alphabet[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    uint32_t state = 721;
    char digits[8];

    check("", 0, 0);
    check(".....0", (-2147483647L - 1L), 0);
    check("zzzzz/", 2147483647L, 0);
    check("zzzzzz", -1, 0);
    check("zzzzzz!", -1, 0);
    check("!", -1, EINVAL);
    check(".....!", -1, EINVAL);
    check(NULL, -1, EINVAL);

    for (unsigned int i = 0; i < 100000; i++) {
        uint64_t reference = 0;
        unsigned int length = i % 7;
        for (unsigned int j = 0; j < length; j++) {
            state = state * UINT32_C(1664525) + UINT32_C(1013904223);
            unsigned int digit = state >> 26;
            digits[j] = alphabet[digit];
            reference += (uint64_t)digit << (6 * j);
        }
        digits[length] = '\0';
        reference %= UINT64_C(4294967296);
        int64_t expected = (int64_t)reference;
        if (reference >= UINT64_C(2147483648))
            expected -= INT64_C(4294967296);
        check(digits, (long)expected, 0);
    }
    puts("100008 a64l checks passed");
    return EXIT_SUCCESS;
}
