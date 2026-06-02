# Official Monox Language Documentation

> For a detailed explanation of the compiler internals, see [EXPLANATION.md](EXPLANATION.md).

## Introduction

Monox is a compiled, statically-typed programming language with a simple and clean syntax.
Source files use the `.mx` extension.

---

## Building the Compiler

```
gcc -o main *.c
```

### Flags

| Flag            | Effect                          |
|-----------------|---------------------------------|
| `--debug`       | Enables lexer and parser output |
| `--lexdebug`    | Enables lexer debug output only |
| `--parsedebug`  | Enables parser debug output only |

```
./main script.mx --lexdebug
```

---

## Syntax

### Comments

```mx
// This is a single-line comment
```

### Functions

Functions are declared with the `fn` keyword.

```mx
fn main() {
    // body
}
```

### Statements

Every statement ends with a semicolon `;`.

### Return

```mx
return 0;
```

Returning from `main` is optional — the default return value is `0`.

### Printing

```mx
print("Hello");       // print without newline
println("Hello");     // print with newline
```

### Types

| Type       | Example        |
|------------|----------------|
| Integer    | `42`           |
| String     | `"Hello"`      |

---

## Hello World

```mx
fn main() {
    println("Hello World!");
    return 0;
}
```
