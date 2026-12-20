# Virtual Memory Allocator (`vmalloc`)

A custom heap allocator written in C — my own `malloc`/`free` implementation
with explicit free-list management, built as PA3 for **UC San Diego CSE 29 —
Systems Programming and Software Tools** (Winter 2025).

## What it does

- **Fixed-size virtual heap** created via `mmap`; initialized with `vminit(size)`,
  torn down with `vmdestroy()`
- **8-byte block header** (`struct block_header`) stores block size and status bits:
  - LSB — this block busy / free
  - 2nd-LSB — previous block busy / free (enables O(1) coalesce left)
- **16-byte alignment** on every allocation (`BLKALIGN = 16`)
- **Two allocation strategies** implemented: `first_fit` and `best_fit`, selectable
  from the test harness
- **Coalescing on free** — merges with the previous/next physical block when
  either is free, preventing external fragmentation
- **Introspection helpers** — `vminfo()` prints the heap layout; `vmdump(file)` /
  `vmload(file)` serialize and reload the heap for debugging

### Public API (from `vmlib.h`)

```c
int   vminit(size_t sz);
void  vmdestroy(void);
void* vmalloc(size_t size);
void  vmfree(void* ptr);
void  vminfo(void);
void  vmdump(const char* filename);
int   vmload(const char* filename);
```

## Build & test

```bash
make                # builds libvm.so and the vmtest harness
./vmtest            # runs the test harness against libvm.so
cd tests && make    # builds additional tests
make clean          # removes objects and the shared library
```

Requires `gcc` on Linux (uses `mmap` with `MAP_ANONYMOUS`).

## Project structure

```
.
├── vm.h             # PRIVATE interface — header definitions, bit macros, structs
├── vmlib.h          # PUBLIC interface — vminit/vmdestroy/vmalloc/vmfree/...
├── vminit.c         # mmap setup, heap teardown, sentinel blocks
├── vmalloc.c        # first-fit / best-fit search + split logic
├── vmfree.c         # free with coalescing (prev / next / both)
├── utils.c          # heap walking + info/dump helpers
├── vmtest.c         # basic test driver (library-linked executable)
├── tests/           # extended unit tests + Makefile
└── Makefile         # Builds libvm.so + vmtest
```

## What I built vs. what was scaffolded

Course staff provided the public interface header (`vmlib.h`), the private header
with the block-header layout and bit macros (`vm.h`), the test harness `vmtest.c`,
the overall Makefile layout, and the tests/ scaffold.

My implementation is in **`vminit.c`, `vmalloc.c`, `vmfree.c`, and `utils.c`** —
the actual allocator logic: mmap bring-up, free-list search strategies, splitting
on allocate, coalescing on free, and heap introspection.

## Credits

Course: **CSE 29 — Systems Programming and Software Tools**, UC San Diego, Winter 2025.
Public and private interface headers © Jerry Yu (CSE 29 staff), used under course
authorization.

Posted as a portfolio reference after the course concluded.
