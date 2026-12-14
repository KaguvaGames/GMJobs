# The language of `jobs_math`

A program runs once for every record of the data, on as many threads as are free.

```gml
// 10,000 bullets: 16 bytes each
job = jobs_math(jobs_source(bullets), "x:f32 y:f32 vx:f32 vy:f32",
    "vy += p0 * p1; x += vx * p0; y += vy * p0",
    [delta_time / 1000000, gravity_force], on_moved);
```

## Layouts

`name:type`, separated by spaces or commas, in the order of the bytes, without gaps. Types: `u8 s8 u16 s16 u32 s32 f32 f64`.
A field called `_` is skipped by the program and copied as it is: `"x:f32 y:f32 _:u32 hp:u8"`. A record has at most 4096 bytes.
Bytes after the last whole record are left out.

`jobs_math` writes the same layout it reads. `jobs_math_multi` reads several sources side by side and writes another one:

```gml
jobs_math_multi([positions, speeds], "x:f32 y:f32 | vx:f32 vy:f32",
    "x += vx; y += vy; far = point_distance(0, 0, x, y) > 1000", "x:f32 y:f32 far:u8");
```

Record 0 of each source, then record 1 of each, and so on, as far as the shortest source goes.

## Programs

Statements separated by `;`. Each is `name = expression`, also with `+=  -=  *=  /=`. A name that is not in a layout is a variable
of this record. Each field of the result needs a value: from the source's field of the same name, or from the program. An
expression alone is the value of the first field: `jobs_math(source, "v:f32", "v * 2 + 1")`. `//` starts a comment.

| | |
|---|---|
| `i`, `n` | index of the record, number of records |
| `p0`, `p1`, ... | the parameters |
| `pi`, `true`, `false`, `$FF`, `0xFF`, `1.5e-3` | constants |
| `+ - * /`, `%` or `mod`, `div` | |
| `== != < <= > >=`, `&&` or `and`, `\|\|` or `or`, `!` or `not` | 1 or 0; a value counts as true when it isn't 0 |
| `condition ? a : b` | both sides are worked out |
| `min(a, b)  max(a, b)  clamp(v, low, high)  lerp(a, b, t)` | two values each, not any number |
| `abs floor ceil round frac sign sqrt sqr exp ln log2 log10` | one value; `round` goes to the even number at halves, like GML |
| `power(a, b)` | there is no `^` |
| `sin cos tan arcsin arccos arctan arctan2(y, x)` | radians |
| `dsin dcos` | degrees |
| `point_distance(x1, y1, x2, y2)  point_direction(x1, y1, x2, y2)` | as in GML |
| `random(x, seed)` | 0 up to x, from the record's index and a whole number: the same on every run and platform. Another seed gives other numbers |

There are no loops, no strings and no access to other records.

## Differences from GML

- Comparisons are exact. GML treats numbers closer than 0.00001 as equal (`math_set_epsilon`).
- `a div b` cuts off `a / b`, also when `b` is a fraction. GML turns `b` into a whole number first, so `x div 0.75` is an error there.
- Dividing by zero gives infinity or NaN with `/`, and 0 with `mod` and `div`. Nothing stops the game.
- Everything is worked out in 64-bit floating point. When a whole-number field is written, the value is rounded (halves away from zero) and values that
  don't fit stop at the type's smallest or largest. NaN becomes 0.
- The last digits of `sin`, `exp`, `power` and the like may differ between platforms. `+ - * /`, `sqrt` and `random` don't.

## Errors

A wrong program starts no job: the function returns `JobsError.InvalidArgument` and `jobs_last_error()` says what is wrong and where.
`jobs_math_check(layouts, program, result_layout)` gives the same text without running anything.
