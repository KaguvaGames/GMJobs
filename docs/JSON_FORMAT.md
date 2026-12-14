# The block `jobs_json_parse` makes

Read it with the `jobs_json_*` functions, with `jobs_json_to_struct`, or straight from a buffer (`jobs_result_buffer`) as below. The
block can also be saved and loaded again: it holds no addresses. All numbers are little-endian.

## Header, 16 bytes

| Offset | Type | |
|---|---|---|
| 0 | 4 letters | `GMJ1` |
| 4 | u32 | number of values |
| 8 | u32 | where the strings start, from the start of the block |
| 12 | u32 | bytes of strings |

## Values, 16 bytes each, from offset 16

In the order of the text. Value 0 is the whole document; the first value inside an array or object is the next one.

| Offset | Type | |
|---|---|---|
| 0 | u32 | the low 3 bits: `JobsJson` type. The other 29 (`div 8`): where its name is among the strings, 0 = it has none |
| 4 | u32 | FNV-1a hash of the name's UTF-8 bytes (32 bits), 0 without a name |
| 8 | f64 | a number |
| 8, 12 | u32, u32 | a string: where it is among the strings, its length in bytes |
| 8, 12 | u32, u32 | an array or object: how many values it has, and the number of the value after its last one |

To go to the value after value `v`: for an array or object the number at offset 12, else `v + 1`.

## Strings

UTF-8, each with a zero at the end, so `buffer_peek(buffer, strings + at, buffer_string)` reads them. Names used more than once may be
stored once. `\u0000` becomes U+FFFD, because GML's strings end at a zero.

## What it accepts

Strict JSON (RFC 8259) in UTF-8, with or without a byte order mark. No comments and no commas after the last value. Numbers are
64-bit floating point, as in `json_parse`: whole numbers above 2^53 lose digits. If an object has a name twice, the last one counts for
`jobs_json_get` and `jobs_json_find`. The error message of a failed job says in which line and column the text is wrong.
