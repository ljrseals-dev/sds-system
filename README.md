# SDS (Simple Dynamic Strings) — C implementation

SDS 0.2 retains the sdshdr8 logical capacity limit while defining allocation and append failure behavior.

## Memory contract

- Maximum logical length and capacity: **255 bytes**. Larger requests fail; lengths are never silently truncated.
- sdsnewlen(NULL, n) creates an n-byte zero-filled string.
- sdslen(NULL) and sdsavail(NULL) return zero. Mutating NULL values fail.
- A nonzero append requires a non-NULL source.
- Self-append and interior slices overlapping the current allocation are safe.
- Allocation failure leaves the original allocation valid and unchanged. Keep the original pointer until a returned replacement pointer is confirmed.
- Each allocation stores its allocator callbacks and context. The same allocator performs growth and release; its context must outlive the SDS value.
- Header layout uses standard alignment and no compiler-specific packed attribute.

## API

sdsnew, sdsnewlen, sdsnewlen_with_allocator, sdslen, sdsavail, sdsfree, sdsMakeRoomFor, sdscat, and sdscatlen.

The custom allocator consists of malloc, realloc, and free callbacks plus an opaque context. All callbacks are required.

## Build and test

    make
    ./sds_demo
    make test
    make sanitize
    make clean

Tests cover null behavior, 0/1/254/255/256-byte boundaries, binary values, growth, self-append, overlapping slices, custom allocation, and allocation failure atomicity. Sanitizer target uses AddressSanitizer and UndefinedBehaviorSanitizer where supported.

## Scope

SDS is intended for strings, labels, diagnostics, and metadata. It is not a replacement for dedicated byte-buffer interfaces for bytecode, firmware, or model payloads. Wider header promotion and caller-owned storage are deferred.

## License

MIT.
