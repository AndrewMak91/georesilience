# C++ pointers: reading `argv` in the debugger

**Date:** 2026-11-27
**Project step:** Week 3, Task 2 (debugger setup)
**Topic:** pointers, `argv`, and following addresses

## Summary

While stepping through `georesilience --version` in the VS Code debugger, the
Variables panel showed `argv` as a hex number like `0x7fffffffdb18`. That number
is a memory address. `argv` points to an array of pointers, and each of those
points to a piece of text (one command-line argument).

## Diagram explanation
- argv is the address of the array. *argv follows that address and gives you the first entry, argv[0], which is itself an address pointing to the first string. **argv follows that second address and gives you the first character of the text, '/'.
- argv[1] points to "--version". This is the entry your arg variable (the string_view) was created from, which is why its _M_str address matches the one in the argv[1] box.
- The last entry, argv[2], is a null pointer. By C++ convention, argv[argc] is always null, marking the end of the list. With argc = 2, the valid entries are argv[0] and argv[1].

## Diagram

```mermaid
flowchart LR
    argv["argv<br/>0x7fffffffdb18"]
    subgraph arr["Array of pointers"]
        a0["argv[0]<br/>0x7fffffffde2b"]
        a1["argv[1]<br/>0x7fffffffde58"]
        a2["argv[2]<br/>nullptr (end of list)"]
    end
    s0["'/mnt/c/ge…'<br/>first char: '/'"]
    s1["'--version'<br/>9 characters"]
    argv --> a0
    a0 --> s0
    a1 --> s1
```

Addresses are from one debugger run and change between runs. The structure
stays the same.

## How to read it

| Expression | Meaning | In this run |
|---|---|---|
| `argv` | address where the array starts | `0x7fffffffdb18` |
| `*argv` | `argv[0]`, the address of the first string | `0x7fffffffde2b` |
| `**argv` | first character of that string | `'/'` (code 47) |

## What I learned (my words)
Passing arguments to main lets users specify a set of options to guide the operation of the program. argc passes the number of strings in the parameters (2 in this case) and argv, the second parameter, is an array of pointers to C-style character strings. argv points to a char*. The element after the last pointer is always 0, NULL, to indicate the end of the list. argv[0] contains the programs name while argv[1] is where the optional argument begins.

## Open questions

-
