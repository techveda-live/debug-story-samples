# counted_by: the compiler's view of a flexible array

Companion to the TECH VEDA Debug Story
[Buffer Overflow in memcpy on a Raspberry Pi 4: Which Size Did the Kernel Check Against?](https://www.techveda.live/2026/12/15/buffer-overflow-in-memcpy-raspberry-pi-4/).

**Runs in user space. Safe on any machine.** It is an illustration of how a
compiler derives the size of an annotated flexible array. It is not a
reproduction of the kernel oops described in the article.

## What it does

`counted.c` allocates a structure with room for 32 bytes of data in a flexible
array annotated with `counted_by(datalen)`. It asks the compiler for the size
of the array, sets the counter, and asks again.

## Prerequisites

A compiler that implements the `counted_by` attribute: Clang 18 or later, or
GCC 15 or later. An older compiler builds the program but ignores the
attribute, which is itself worth seeing.

## Build and run

```
make run            # uses clang by default
make clean
make CC=gcc run
```

## Recorded output

Ubuntu clang 18.1.3:

```
before: 0
after:  32
```

Before the counter is set, the compiler reports 0 bytes for the array,
although 32 bytes are allocated for it.

GCC 13.3.0 (the attribute is not implemented):

```
counted.c: warning: 'counted_by' attribute directive ignored [-Wattributes]
before: 32
after:  32
```

This compiler ignores the attribute and reports the size it derives from the
`calloc()` call, both times.

## Things to try

1. Move the line `it->datalen = 32;` to directly after the allocation check.
   Both lines then print 32.
2. Change the second argument of `__builtin_dynamic_object_size()` from 1 to
   0. Mode 1 asks for the size of the member, mode 0 for the size of the
   enclosing object from that address. Compare what your compiler prints.
3. Change the element type of `data` to `unsigned int` and allocate
   `32 * sizeof(it->data[0])` bytes for it. With clang 18.1.3 the second line
   then prints 128: the counter holds elements, the reported bound is bytes.

## Licence

GPL-2.0-only.
