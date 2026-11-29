/*
 * Written by J.T. Conklin <jtc@netbsd.org>.
 * Public domain.
 * Modified 2026-11-29: define 32-bit radix-64 arithmetic and sign extension.
 */

#if defined(LIBC_SCCS) && !defined(lint)
static char *rcsid = "$OpenBSD: a64l.c,v 1.3 1997/08/17 22:58:34 millert Exp $";
#endif /* LIBC_SCCS and not lint */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

long
a64l(const char *s)
{
	uint32_t value;
	int digit, shift;
	int i;

	if (s == NULL) {
		errno = EINVAL;
		return(-1L);
	}

	value = 0;
	shift = 0;
	for (i = 0; i < 6 && *s; i++, s++) {
		if (*s >= '.' && *s <= '/')
			digit = *s - '.';
		else if (*s >= '0' && *s <= '9')
			digit = *s - '0' + 2;
		else if (*s >= 'A' && *s <= 'Z')
			digit = *s - 'A' + 12;
		else if (*s >= 'a' && *s <= 'z')
			digit = *s - 'a' + 38;
		else {
			errno = EINVAL;
			return(-1L);
		}

		value |= (uint32_t)digit << shift;
		shift += 6;
	}

	/* Preserve the documented signed 32-bit result on both ILP32 and LP64. */
	if (value > INT32_MAX)
		return (-1L - (long)(UINT32_MAX - value));
	return ((long)value);
}

