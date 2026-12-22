# avant-bson Changelog

## 0.1.0 - 2026-12-22

### Added

* **Pure-Avant BSON 1.1 codec (`bson/types.av`, `bson/codec.av`):** full BSON 1.1 encoder/decoder, insertion-order-preserving `Document`, `ObjectId`, `DateTime`, `Timestamp`, `Binary` (all subtypes), `Regex`, `BsonWriter` streaming builder, and zero-copy `BsonIter` cursor (`open`, `empty`, `reset`, `reset_sub`, `sub_iter`).
* **IEEE 754-2008 BID `Decimal128` (`bson/decimal128.av`):** exact 128-bit Binary Integer Decimal parsing and formatting passing all 7 official MongoDB `decimal128` specification suites.
* **Extended JSON v2 (`bson/extjson.av`):** Canonical and Relaxed Extended JSON v2 encoder/decoder with `$uuid` and legacy support.
* **Official specification suite & CI (`tests/spec/test_bson_corpus.av`, `.github/workflows/ci.yml`):** 986/986 official MongoDB BSON Corpus tests, 72/72 unit tests, coverage, and mutation gate.

### Performance

* **Release benchmark vs C `libbson2 2.2.2` and Crystal `alumna/bson.cr` (`--release --cpu=native`, 3-round median):** faster than C on all 4 workloads — `enc_small` `202 ms` (`1.18×` faster than C), `dec_small` `81 ms` (`1.02×` faster than C, `3.85×` faster than Crystal), `enc_nested` `95 ms` (`1.45×` faster than C), and `dec_nested` `34 ms` (`1.06×` faster than C, `5.26×` faster than Crystal), at `2.93 MiB` peak RSS.
