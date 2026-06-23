# Custom printf in C

A simple implementation of the `printf()` function using variadic arguments (`stdarg.h`).

## Features

- Prints integers using `%d`
- Prints strings using `%s`
- Prints characters using `%c`
- Handles negative integers

## How It Works

- `printff()` initializes the variadic argument list.
- `parseFormatString()` traverses the format string.
- `handleSpecifier()` processes format specifiers.
- `num2str()` converts integers to strings before printing.

## Example

```c
printff("Hello, %d %s and %c letter", -30, "APPLE", 'A');
```

Output:

```text
Hello, -30 APPLE and A letter
```

## Understanding Variadic Arguments

`printf` can take any number of arguments because of variadic functions, defined in `stdarg.h`:

- **`va_list`** -> cursor into the variable arguments.
- **`va_start(list, last_fixed_arg)`** -> initializes the cursor, starting after the last named parameter.
- **`va_arg(list, type)`** -> fetches the next argument and advances the cursor; you must specify its type.
- **`va_end(list)`** -> cleans up the `va_list` when done.


## Concepts Used

- Variadic Functions
- `va_list`, `va_start`, `va_arg`, `va_end`
- Pointers
- String Traversal
- Switch Statements
- Integer to String Conversion
