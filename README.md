# ft_printf

My own implementation of the C `printf` function, written as part of the 42 curriculum. It writes formatted output to the standard output and returns the number of characters printed.

Everything is compiled with `-Wall -Wextra -Werror` and follows the 42 Norm.

---

## Table of contents

- [Prototype](#prototype)
- [Supported conversions](#supported-conversions)
- [Build](#build)
- [Usage](#usage)
- [How it works](#how-it-works)
- [Project structure](#project-structure)
- [Testing](#testing)

---

## Prototype

```c
int	ft_printf(const char *format, ...);
```

The function returns the number of characters written.

---

## Supported conversions

| Specifier | Type | Output |
|---|---|---|
| `%c` | `int` | A single character |
| `%s` | `char *` | A string |
| `%p` | `void *` | A pointer address in hexadecimal (`0x...`), or `(nil)` for `NULL` |
| `%d` | `int` | A signed decimal number |
| `%i` | `int` | A signed decimal number |
| `%u` | `unsigned int` | An unsigned decimal number |
| `%x` | `unsigned int` | A hexadecimal number, lowercase |
| `%X` | `unsigned int` | A hexadecimal number, uppercase |
| `%%` | none | A percent sign |

---

## Build

```bash
make          # builds libftprintf.a
make clean    # removes object files
make fclean   # removes object files and libftprintf.a
make re       # fclean + all
```

---

## Usage

Include the header and link against the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	x;

	x = 42;
	ft_printf("Char: %c\n", 'A');
	ft_printf("String: %s\n", "hello");
	ft_printf("Pointer: %p\n", &x);
	ft_printf("Number: %d and %i\n", -42, 42);
	ft_printf("Unsigned: %u\n", 4294967295u);
	ft_printf("Hex: %x and %X\n", 255, 255);
	ft_printf("Percent: 100%%\n");
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

---

## How it works

`ft_printf` reads the format string character by character:

1. A normal character is written as it is.
2. A `%` followed by a specifier calls a helper function, which reads the next argument with `va_arg` and prints it.
3. Each helper returns the number of characters it wrote, and the total is returned at the end.

The variable arguments are handled with the macros of `<stdarg.h>`:

| Macro | Role |
|---|---|
| `va_start` | Starts reading the arguments after `format` |
| `va_arg` | Gets the next argument, with its type |
| `va_end` | Ends the reading |

### Helper functions

| File | Function | Description |
|---|---|---|
| `ft_putchar.c` | `ft_putchar` | Writes a character |
| `ft_putstr.c` | `ft_putstr` | Writes a string (`(null)` for `NULL`) |
| `ft_putnbr.c` | `ft_putnbr` | Writes a signed integer |
| `ft_putunbr.c` | `ft_putunbr` | Writes an unsigned integer |
| `ft_puthexlow.c` | `ft_puthexlow` | Writes a number in lowercase hexadecimal |
| `ft_puthexupp.c` | `ft_puthexupp` | Writes a number in uppercase hexadecimal |
| `ft_putaddress.c` | `ft_putaddr` | Writes a pointer address (`0x...` or `(nil)`) |

---

## Project structure

```
.
├── Makefile
├── ft_printf.h
├── ft_printf.c
├── ft_putchar.c
├── ft_putstr.c
├── ft_putnbr.c
├── ft_putunbr.c
├── ft_puthexlow.c
├── ft_puthexupp.c
├── ft_putaddress.c
└── README.md
```

---

## Testing

The project was tested with a `ft_printf` tester. All the mandatory categories pass: `c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, `%` and mixed formats.

To compare with the real `printf`:

```c
#include <stdio.h>
#include "ft_printf.h"

int	main(void)
{
	int	a;
	int	b;

	a = ft_printf("Hello %s %d %x\n", "world", 42, 255);
	b = printf("Hello %s %d %x\n", "world", 42, 255);
	printf("ft_printf: %d | printf: %d\n", a, b);
	return (0);
}
```

Both outputs and both return values must be identical.

Check the Norm with:

```bash
norminette *.c *.h
```

---

## Notes

- The `%p` conversion prints `(nil)` for a `NULL` pointer, as the `printf` of Linux does.
- Only the mandatory part is implemented: no flags, width or precision.

---

## Author

 **hichamsohail2-ctrl** 
