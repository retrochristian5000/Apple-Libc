# Portable source-level checks

These checks exercise selected fork sources without Apple's internal Darwin
test infrastructure. They do not build, install or replace LibSystem.

From the repository root, using a C compiler with UBSan support:

```sh
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cc -std=c11 -Wall -Wextra -Werror -Wpedantic -O2 \
    -fsanitize=undefined -fno-sanitize-recover=undefined \
    -Da64l=whp_a64l -c stdlib/a64l.c -o "$work/a64l.o"
cc -std=c11 -Wall -Wextra -Werror -Wpedantic -O2 \
    -fsanitize=undefined -fno-sanitize-recover=undefined \
    tests/portable/a64l_test.c "$work/a64l.o" -o "$work/a64l_test"
"$work/a64l_test"
```

The renamed symbol ensures that the test invokes the selected fork source,
not the installed C library's implementation. This is not a substitute for
native Darwin integration, ABI testing, or the full Libc test suite.
