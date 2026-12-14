// The benchmark: the same work in plain GML and as a job, from small to large.
//
// Three times for every size, each the median of several runs:
//   gml     the GML loop or built-in function; the game stands still that long
//   blocks  what the job costs the game's thread: copying the buffer in, starting, and copying the result out
//   ready   from the start until the result is copied out when the game does nothing but wait (jobs_wait)
// Two crossovers come from them: from the first size on, a job keeps the frame shorter than GML does (blocks < gml); from the
// second on, it is faster even for a game that waits for it at once (ready < gml).

function JobsBench() constructor
{
    web = os_browser != browser_not_a_browser;
    rows = [];
    lines = [];
    done = false;
    doing = "";
    task = 0;
    size = 0;
    point = undefined;
    tasks = [
        { title: "sort numbers (array_sort)", unit: "numbers", sizes: [30, 100, 300, 1000, 3000, 10000, 100000, 1000000], make: bench_make_floats, gml: bench_sort_gml, start: bench_sort_start, finish: bench_take },
        { title: "move records (a loop)", unit: "records", sizes: [10, 30, 100, 300, 1000, 10000, 100000], make: bench_make_records, gml: bench_move_gml, start: bench_move_start, finish: bench_take },
        { title: "sum, smallest, largest (a loop)", unit: "numbers", sizes: [10, 30, 100, 300, 1000, 10000, 100000, 1000000], make: bench_make_floats, gml: bench_stats_gml, start: bench_stats_start, finish: bench_value },
        { title: "keep some (a loop)", unit: "numbers", sizes: [10, 30, 100, 300, 1000, 10000, 100000, 1000000], make: bench_make_floats, gml: bench_filter_gml, start: bench_filter_start, finish: bench_take },
        { title: "distances on a grid (a loop)", unit: "cells", sizes: [100, 400, 1600, 10000, 40000, 250000], make: bench_make_grid, gml: bench_grid_gml, start: bench_grid_start, finish: bench_take },
        { title: "invert an image (a loop)", unit: "pixels", sizes: [16, 64, 256, 1024, 16384, 262144], make: bench_make_pixels, gml: bench_invert_gml, start: bench_invert_start, finish: bench_take },
        { title: "compress (buffer_compress)", unit: "bytes", sizes: [100, 1000, 10000, 100000, 1000000, 8000000], make: bench_make_bytes, gml: bench_compress_gml, start: bench_compress_start, finish: bench_take },
        { title: "SHA-1 (buffer_sha1)", unit: "bytes", sizes: [100, 1000, 10000, 100000, 1000000, 8000000], make: bench_make_bytes, gml: bench_sha_gml, start: bench_sha_start, finish: bench_text },
        { title: "JSON (json_parse)", unit: "bytes", sizes: [100, 1000, 10000, 100000, 1000000], make: bench_make_json, gml: bench_json_gml, start: bench_json_start, finish: bench_json_value },
    ];

    /// One size per frame
    static step = function()
    {
        if (done) return;
        var _t = tasks[task], _n = _t.sizes[size], _limit = web ? 300000 : 100000000;
        doing = $"{_t.title}: {_n}";
        var _before = size > 0 ? rows[array_length(rows) - 1] : undefined;
        if (_before != undefined && _before.gml > 500000) _limit = 0; // a slow machine: GML would need many seconds
        if (_n <= _limit)
        {
            var _data = _t.make(_n), _gml = [], _blocks = [], _ready = [], _until = get_timer() + 250000;
            // small work is repeated until the clock can see it
            var _probe = get_timer(), _repeat = 1;
            _t.gml(_data);
            _repeat = clamp(ceil(400 / max(1, get_timer() - _probe)), 1, 200);
            repeat (25)
            {
                var _a = get_timer();
                repeat (_repeat) _t.gml(_data);
                array_push(_gml, (get_timer() - _a) / _repeat);
                var _b = 0, _r = 0;
                repeat (_repeat)
                {
                    var _t0 = get_timer(), _job = _t.start(_data), _t1 = get_timer();
                    jobs_wait(_job, -1);
                    var _t2 = get_timer();
                    _t.finish(_job);
                    var _t3 = get_timer();
                    _b += (_t1 - _t0) + (_t3 - _t2);
                    _r += _t3 - _t0;
                    jobs_destroy(_job);
                }
                array_push(_blocks, _b / _repeat);
                array_push(_ready, _r / _repeat);
                if (get_timer() > _until && array_length(_gml) >= 3) break;
            }
            if (_data.buffer != -1) buffer_delete(_data.buffer);
            array_push(rows, { task: task, n: _n, gml: bench_median(_gml), blocks: bench_median(_blocks), ready: bench_median(_ready) });
        }
        size++;
        if (size < array_length(_t.sizes)) return;
        summary(_t);
        size = 0;
        task++;
        done = task >= array_length(tasks);
        doing = "";
    };

    static summary = function(_t)
    {
        var _mine = array_filter(rows, function(_r) { return _r.task == task; });
        var _last = _mine[array_length(_mine) - 1], _line = _t.title;
        _line += $": blocks less from {bench_cross(_mine, "blocks")} {_t.unit}, ready sooner from {bench_cross(_mine, "ready")}; {_last.n} {_t.unit}: GML {bench_ms(_last.gml)}, job blocks {bench_ms(_last.blocks)}, ready after {bench_ms(_last.ready)}";
        array_push(lines, _line);
        show_debug_message("JB: BENCH " + _line);
        for (var _i = 0; _i < array_length(_mine); _i++) show_debug_message($"JB: ROW {_t.title} | {_mine[_i].n} | {bench_ms(_mine[_i].gml)} | {bench_ms(_mine[_i].blocks)} | {bench_ms(_mine[_i].ready)}");
    };

    static draw = function()
    {
        demo_text(24, 92, "milliseconds: GML stands still for / a job stands still for / a job is ready after", #9fb3c8);
        var _y = 124;
        for (var _i = 0; _i < array_length(tasks); _i++)
        {
            demo_text(24, _y, tasks[_i].title, c_white);
            var _mine = [];
            for (var _k = 0; _k < array_length(rows); _k++) if (rows[_k].task == _i) array_push(_mine, rows[_k]);
            for (var _k = 0; _k < array_length(_mine); _k++)
            {
                var _r = _mine[_k], _x = 24 + _k * 154;
                demo_text(_x, _y + 20, bench_short(_r.n), #9fb3c8, 0.8);
                demo_text(_x, _y + 35, $"{bench_number(_r.gml)}/{bench_number(_r.blocks)}/{bench_number(_r.ready)}", _r.blocks < _r.gml ? (_r.ready < _r.gml ? #81b29a : #f2cc8f) : #e07a5f, 0.75);
            }
            _y += 58;
        }
        demo_text(24, _y + 4, "red: use GML   yellow: a job keeps the frame shorter   green: a job is faster even if you wait for it      " + doing, #9fb3c8);
    };
}

function bench_median(_a) { array_sort(_a, true); return _a[array_length(_a) div 2]; }
function bench_ms(_us) { return bench_number(_us) + " ms"; }
function bench_number(_us) { return string_replace_all(string_format(_us / 1000, 1, _us < 1000 ? 3 : (_us < 100000 ? 2 : 0)), " ", ""); }
function bench_short(_n) { return _n >= 1000000 ? $"{_n div 1000000}M" : (_n >= 1000 ? $"{_n div 1000}k" : string(_n)); }

/// The size from which the job is always less, between two measured ones (on a logarithmic scale)
function bench_cross(_rows, _field)
{
    var _from = array_length(_rows);
    while (_from > 0 && (_field == "blocks" ? _rows[_from - 1].blocks : _rows[_from - 1].ready) < _rows[_from - 1].gml) _from--;
    if (_from == 0) return $"under {_rows[0].n}";
    if (_from == array_length(_rows)) return $"over {_rows[_from - 1].n}";
    var _a = _rows[_from - 1], _b = _rows[_from];
    var _x = ln(max(0.001, _field == "blocks" ? _a.blocks : _a.ready) / max(0.001, _a.gml)), _y = ln(max(0.001, _b.gml) / max(0.001, _field == "blocks" ? _b.blocks : _b.ready));
    var _n = exp(lerp(ln(_a.n), ln(_b.n), _x / max(0.0001, _x + _y)));
    var _unit = power(10, floor(log10(_n)));
    return $"about {round(_n / _unit) * _unit}";
}

// --- data: a struct with the buffer, and what the GML side likes best --------------------------------------------------

function bench_make_floats(_n)
{
    var _d = { n: _n, buffer: buffer_create(_n * 4, buffer_fixed, 4), array: array_create(_n) };
    for (var _i = 0; _i < _n; _i++) { var _v = random_range(-1000, 1000); _d.array[_i] = _v; buffer_write(_d.buffer, buffer_f32, _v); }
    return _d;
}
function bench_make_records(_n)
{
    var _d = { n: _n, buffer: buffer_create(_n * 16, buffer_fixed, 4) };
    repeat (_n * 4) buffer_write(_d.buffer, buffer_f32, random(1000));
    return _d;
}
function bench_make_grid(_n)
{
    var _side = round(sqrt(_n)), _d = { n: _side * _side, side: _side, buffer: buffer_create(_side * _side, buffer_fixed, 1) };
    repeat (_side * _side) buffer_write(_d.buffer, buffer_u8, irandom(4) == 0 ? 0 : 1);
    buffer_poke(_d.buffer, 0, buffer_u8, 1);
    return _d;
}
function bench_make_pixels(_n)
{
    var _side = round(sqrt(_n)), _d = { n: _side * _side, side: _side, buffer: buffer_create(_side * _side * 4, buffer_fixed, 4) };
    repeat (_side * _side) buffer_write(_d.buffer, buffer_u32, irandom(2000000000));
    return _d;
}
function bench_make_bytes(_n)
{
    var _size = min(_n, 20000), _piece = buffer_create(_size, buffer_fixed, 1), _d = { n: _n, buffer: buffer_create(_n, buffer_fixed, 1) };
    repeat (_size) buffer_write(_piece, buffer_u8, 97 + irandom(5) * irandom(4));
    for (var _i = 0; _i < _n; _i += _size) buffer_copy(_piece, 0, min(_size, _n - _i), _d.buffer, _i);
    buffer_delete(_piece);
    return _d;
}
function bench_make_json(_n)
{
    var _list = [], _text = "[]";
    // about 50 letters for each
    for (var _i = 0; _i < max(1, _n div 50); _i++) array_push(_list, { id: _i, x: _i * 1.5, kind: "enemy", tags: ["a", "bc"] });
    _text = json_stringify(_list);
    var _d = { n: _n, buffer: buffer_create(string_byte_length(_text), buffer_fixed, 1), text: _text };
    buffer_write(_d.buffer, buffer_text, _text);
    return _d;
}

// --- the same work twice -------------------------------------------------------------------------------------------------

function bench_sort_gml(_d) { var _a = array_create(_d.n); array_copy(_a, 0, _d.array, 0, _d.n); array_sort(_a, true); }
function bench_sort_start(_d) { return jobs_sort(jobs_source(_d.buffer), buffer_f32, false); }

function bench_take(_job) { buffer_delete(jobs_result_buffer(_job)); }
function bench_value(_job) { return jobs_get_value(_job, 1); }
function bench_text(_job) { return jobs_get_text(_job); }
function bench_json_value(_job) { return jobs_json_real(_job, jobs_json_find(_job, 0, "[0].x")); }

function bench_move_gml(_d)
{
    var _b = _d.buffer, _o = 0;
    repeat (_d.n)
    {
        buffer_poke(_b, _o, buffer_f32, buffer_peek(_b, _o, buffer_f32) + buffer_peek(_b, _o + 8, buffer_f32) * 0.016);
        buffer_poke(_b, _o + 4, buffer_f32, buffer_peek(_b, _o + 4, buffer_f32) + buffer_peek(_b, _o + 12, buffer_f32) * 0.016);
        _o += 16;
    }
}
function bench_move_start(_d) { return jobs_math(jobs_source(_d.buffer), "x:f32 y:f32 vx:f32 vy:f32", "x += vx * p0; y += vy * p0", [0.016]); }

function bench_stats_gml(_d)
{
    var _a = _d.array, _sum = 0, _min = infinity, _max = -infinity;
    for (var _i = 0; _i < _d.n; _i++) { var _v = _a[_i]; _sum += _v; if (_v < _min) _min = _v; if (_v > _max) _max = _v; }
    return _sum + _min + _max;
}
function bench_stats_start(_d) { return jobs_stats(jobs_source(_d.buffer), buffer_f32); }

function bench_filter_gml(_d)
{
    var _a = _d.array, _r = [];
    for (var _i = 0; _i < _d.n; _i++) if (_a[_i] > 250) array_push(_r, _a[_i]);
    return _r;
}
function bench_filter_start(_d) { return jobs_filter(jobs_source(_d.buffer), buffer_f32, JobsCompare.Greater, 250, 0); }

function bench_grid_gml(_d)
{
    var _w = _d.side, _b = _d.buffer, _dist = array_create(_d.n, -1), _queue = array_create(_d.n), _head = 0, _tail = 1;
    _dist[0] = 0; _queue[0] = 0;
    while (_head < _tail)
    {
        var _c = _queue[_head++], _x = _c mod _w, _v = _dist[_c] + 1;
        if (_x > 0 && _dist[_c - 1] < 0 && buffer_peek(_b, _c - 1, buffer_u8) > 0) { _dist[_c - 1] = _v; _queue[_tail++] = _c - 1; }
        if (_x < _w - 1 && _dist[_c + 1] < 0 && buffer_peek(_b, _c + 1, buffer_u8) > 0) { _dist[_c + 1] = _v; _queue[_tail++] = _c + 1; }
        if (_c >= _w && _dist[_c - _w] < 0 && buffer_peek(_b, _c - _w, buffer_u8) > 0) { _dist[_c - _w] = _v; _queue[_tail++] = _c - _w; }
        if (_c < _d.n - _w && _dist[_c + _w] < 0 && buffer_peek(_b, _c + _w, buffer_u8) > 0) { _dist[_c + _w] = _v; _queue[_tail++] = _c + _w; }
    }
    return _dist;
}
function bench_grid_start(_d) { return jobs_grid_distance(jobs_source(_d.buffer), _d.side, _d.side, [0, 0], false, 0); }

function bench_invert_gml(_d)
{
    var _b = _d.buffer, _o = 0;
    repeat (_d.n)
    {
        buffer_poke(_b, _o, buffer_u8, 255 - buffer_peek(_b, _o, buffer_u8));
        buffer_poke(_b, _o + 1, buffer_u8, 255 - buffer_peek(_b, _o + 1, buffer_u8));
        buffer_poke(_b, _o + 2, buffer_u8, 255 - buffer_peek(_b, _o + 2, buffer_u8));
        _o += 4;
    }
}
function bench_invert_start(_d) { return jobs_image_convert(jobs_source(_d.buffer), _d.side, _d.side, JobsImageOp.Invert); }

function bench_compress_gml(_d) { buffer_delete(buffer_compress(_d.buffer, 0, _d.n)); }
function bench_compress_start(_d) { return jobs_compress(jobs_source(_d.buffer), JobsCompression.Zlib, 6); }
function bench_sha_gml(_d) { return buffer_sha1(_d.buffer, 0, _d.n); }
function bench_sha_start(_d) { return jobs_hash(jobs_source(_d.buffer), JobsHash.SHA1); }
function bench_json_gml(_d) { return json_parse(_d.text); }
function bench_json_start(_d) { return jobs_json_parse(jobs_source(_d.buffer)); }
