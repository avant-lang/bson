# avant-bson

Pure-[Avant](https://github.com/avant-lang/avant) **BSON 1.1** binary encoder, zero-copy decoder, streaming writer, and MongoDB Extended JSON v2 library with zero C dependencies.

Passes **100%** of the official MongoDB BSON Corpus Specifications Test Suite (**986 / 986** cases: `731` valid round-trips, `75` `decodeErrors`, `180` `parseErrors`, including all 7 IEEE 754-2008 BID `Decimal128` suites).

## Index

- [Quick Start](#quick-start)
- [Installation](#installation)
- [Types & Document API](#types--document-api)
- [Streaming `BsonWriter` & Zero-Copy `BsonIter`](#streaming-bsonwriter--zero-copy-bsoniter)
- [Extended JSON v2 (Canonical & Relaxed)](#extended-json-v2-canonical--relaxed)
- [Decimal128 (IEEE 754-2008 BID)](#decimal128-ieee-754-2008-bid)
- [Benchmarks (vs C `libbson2` & Crystal `alumna/bson.cr`)](#benchmarks-vs-c-libbson2--crystal-alumnabsoncr)
- [Testing, Coverage & Mutation](#testing-coverage--mutation)
- [License](#license)

## Quick Start

```avant
import bson { BsonValue, Document, ObjectId, decode, encode, to_extjson }

fn main {
  doc = Document.new()
    .push("_id", BsonValue.oid(ObjectId.generate()))
    .push("name", BsonValue.str("Alice"))
    .push("age", BsonValue.int32(34))

  raw = encode(doc) else e { panic(e.message()) }
  back = decode(raw) else e { panic(e.message()) }
  puts(to_extjson(back, relaxed: true))
}
```

## Installation

Add `bson` to `avant.toml`:

```toml
[dependencies]
bson = { git = "https://github.com/avant-lang/bson.git" }
```

No system C libraries are required.

## Types & Document API

`bson` supports all 21 BSON 1.1 element types via `BsonValue`: `double`, `str`, `doc`, `arr`, `bin` (`Binary` with subtypes `0x00`–`0xFF`, including legacy subtype 2 and UUID subtype 4), `undef`, `oid` (`ObjectId`), `bool_val`, `datetime` (`DateTime` with `std.time.Time` conversion), `null_val`, `regex` (`Regex`, auto-sorting options), `dbpointer`, `code`, `symbol`, `code_w_scope`, `int32`, `timestamp` (`Timestamp`), `int64`, `decimal128` (`Decimal128`), `min_key`, and `max_key`.

`Document` preserves exact field insertion order and allows duplicate keys per BSON 1.1 (`push`, `set`, `get`, `has`, `size`, `is_empty`).

## Streaming `BsonWriter` & Zero-Copy `BsonIter`

For latency-sensitive paths (such as database drivers and HTTP adapters), avoid intermediate `Document` trees completely:

- **`BsonWriter`:** Encodes directly into a single growable `Buf` with `begin_doc()` / `end_doc(start)` length back-patching (`write_oid`, `write_string`, `write_int32`, `write_int64`, `write_double`, `write_bool`, `write_null`, `write_datetime`, `write_binary`, `write_value`).
- **`BsonIter`:** Walks raw BSON `Bytes` in-place with zero `Document` or array allocations (`BsonIter.open(bs)`, `BsonIter.empty()`, `reset(bs)`, `reset_sub(dst)`, `next()`, `tag`, `key()`, `read_i32()`, `read_i64()`, `read_f64()`, `read_bool()`, `read_str()`, `read_oid()`, `sub_iter()`). Reuse a cursor across documents via `reset` / `reset_sub` for zero-allocation scanning.

## Extended JSON v2 (Canonical & Relaxed)

`to_extjson(doc, relaxed: false)` emits Canonical Extended JSON v2; `to_extjson(doc, relaxed: true)` emits Relaxed Extended JSON v2 (plain JSON numbers and ISO-8601 UTC dates for `1970..9999`). `from_extjson(raw)` parses Canonical, Relaxed, `$uuid`, and legacy Extended JSON while preserving exact key order and rejecting reserved-wrapper extra fields and embedded NUL bytes.

## Decimal128 (IEEE 754-2008 BID)

`parse_decimal128(s)` and `format_decimal128(d)` implement exact 128-bit Binary Integer Decimal (`lo: UInt64`, `hi: UInt64`) arithmetic in pure Avant, passing all 7 official MongoDB `decimal128-1.json`–`decimal128-7.json` specification suites (34-digit precision, exponent range `-6176..6111`, subnormal clamping, signed zero, `Infinity`, `-Infinity`, and `NaN`).

## Benchmarks (vs C `libbson2` & Crystal `alumna/bson.cr`)

3-round median on Linux x86-64 (`avant compile --release --cpu=native`, `gcc -O3 -march=native` against `libbson2 2.2.2`, `crystal build --release --mcpu=native` against [`alumna/bson.cr`](https://github.com/alumna/bson.cr)):

| Workload | C `libbson2` | Crystal `alumna/bson.cr` | Pure Avant `avant-bson` | Avant vs C | Avant vs Crystal |
| --- | ---: | ---: | ---: | ---: | ---: |
| `enc_small` (500,000 flat docs) | 238 ms | 415 ms | **202 ms** | **1.18× faster** | **2.05× faster** |
| `dec_small` (500,000 flat docs) | 83 ms | 312 ms | **81 ms** | **1.02× faster** | **3.85× faster** |
| `enc_nested` (100,000 nested + array + 256B bin) | 138 ms | 235 ms | **95 ms** | **1.45× faster** | **2.47× faster** |
| `dec_nested` (100,000 nested + array + 256B bin) | 36 ms | 179 ms | **34 ms** | **1.06× faster** | **5.26× faster** |
| **Total wall time** | 495 ms | 1,141 ms | **412 ms** | **1.20× faster** | **2.77× faster** |
| **Peak RSS** | 1.91 MiB | 4.06 MiB | **2.93 MiB** | 1.53× | **28% less RSS** |

## Testing, Coverage & Mutation

- **Official BSON Corpus Specification Suite (31 JSON files, 986 cases):** `avant test tests/spec/`
- **Bottom-up unit tests + combined coverage:** `avant test --coverage tests/`
- **Package-scoped mutation testing:** `avant test --mutate --jobs 8 --mutate-filter bson/ tests/`

## License

MIT
