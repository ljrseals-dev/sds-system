# SDS (Simple Dynamic Strings) – C Implementation

A lightweight, binary-safe, O(1)-length string library inspired by Redis SDS, implemented in pure C using the `sdshdr8` header layout.

## Features

- **O(1) length lookup** – length lives in a header immediately before the string pointer
- **Binary safe** – can contain embedded `\0` bytes
- **C compatible** – still works with `printf`, `strlen`, etc.
- **Dynamic growth** – reallocates and pre-allocates free space for appends

## Memory Layout

```text
[ len | alloc | flags | 'r' 'e' 'd' 'i' 's' '\0' ]
                      ^-- sds pointer starts here
```

The macro `SDS_HDR(s)` subtracts `sizeof(struct sdshdr8)` from the returned pointer to recover the header in constant time.

## Build & Run

```bash
make          # builds the demo binary (sds_demo)
./sds_demo

make test     # builds and runs the unit tests
make clean    # removes binaries
```

## Project Layout

```text
sds-c/
├── include/sds.h      # public header
├── src/sds.c          # core implementation
├── src/main.c         # interactive demo
├── tests/test_sds.c   # unit tests
├── Makefile
├── LICENSE            # MIT
└── README.md
```

## API (minimal)

| Function              | Description                                      |
|-----------------------|--------------------------------------------------|
| `sdsnew(const char*)` | Create from a C string                           |
| `sdsnewlen(void*, size_t)` | Create from buffer of given length          |
| `sdslen(sds)`         | O(1) length                                      |
| `sdsavail(sds)`       | Free space remaining                             |
| `sdscat(sds, const char*)` | Append a C string                           |
| `sdscatlen(sds, void*, size_t)` | Append raw bytes                        |
| `sdsfree(sds)`        | Free the whole allocation                        |

## Notes / Limitations

This is a simplified educational version that only implements the `sdshdr8` header (max length 255). A production Redis SDS also has 16/32/64-bit headers and more growth strategies.

## License

MIT
