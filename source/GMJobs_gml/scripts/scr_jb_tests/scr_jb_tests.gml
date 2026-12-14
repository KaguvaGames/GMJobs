// The autotest: calls every function of GMJobs and checks what it did against GameMaker's own functions or known values.
// Jobs end in later frames, so a part starts its jobs, and the next part begins when all of them have answered.

function jt_start()
{
    global.jt = { passed: 0, failed: 0, lines: [], part: "", pending: 0, index: -1, frames: 0, done: false, before: 0, bad: 0, time: 0, names: {}, parts: [] };
    var _p = global.jt.parts;
    array_push(_p, ["general", jt_general], ["buffer lifetime", jt_lifetime], ["data", jt_data], ["sort", jt_sort], ["filter", jt_filter], ["stats", jt_stats], ["math", jt_math]);
    array_push(_p, ["hash", jt_hash], ["compression", jt_compression], ["files", jt_files], ["files 2", jt_files2], ["json", jt_json], ["images", jt_images], ["grids", jt_grids], ["chains", jt_chains]);
    array_push(_p, ["cancel", jt_cancel], ["callbacks", jt_callbacks], ["waiting", jt_waiting], ["many jobs", jt_many], ["no threads", jt_slices], ["threads again", jt_slices_end], ["shutdown", jt_shutdown]);
}

/// Call every frame until global.jt.done
function jt_step()
{
    var _t = global.jt;
    if (_t.done) return;
    _t.frames++;
    if (_t.pending > 0 && _t.frames < 1800) return;
    if (_t.index >= 0 && _t.frames < 8) return; // late or repeated callbacks would come now
    if (_t.pending > 0) jt_ok(false, $"{_t.pending} jobs never answered: {struct_get_names(_t.names)}");
    if (_t.index >= 0) jt_log($"{_t.part}: {_t.passed + _t.failed - _t.before} checks, {_t.failed - _t.bad} failed, {(get_timer() - _t.time) div 1000} ms");
    _t.index++;
    _t.frames = 0;
    _t.pending = 0;
    _t.names = {};
    if (_t.index >= array_length(_t.parts))
    {
        _t.part = "memory";
        var _i = jobs_get_info();
        jt_ok(_i.data_blocks == 0 && _i.data_bytes == 0, $"every block was freed: {_i.data_blocks} left, {_i.data_bytes} bytes");
        jt_ok(_i.jobs == 0 && _i.waiting == 0 && _i.queued == 0 && _i.running == 0, $"every job was forgotten: {_i.jobs} left");
        jt_log($"{_i.finished} jobs in all, {_i.workers} threads, {_i.web_workers} web workers, {_i.cores} cores");
        _t.done = true;
        return;
    }
    _t.part = _t.parts[_t.index][0];
    _t.before = _t.passed + _t.failed;
    _t.bad = _t.failed;
    _t.time = get_timer();
    var _f = _t.parts[_t.index][1];
    _f();
}

function jt_log(_line) { array_push(global.jt.lines, _line); show_debug_message("JB: " + _line); }

function jt_ok(_good, _what)
{
    if (_good) { global.jt.passed++; return true; }
    global.jt.failed++;
    jt_log($"  FAILED {global.jt.part}: {_what}   [{jobs_last_error()}]");
    return false;
}
function jt_near(_value, _expected, _error, _what) { return jt_ok(is_numeric(_value) && abs(_value - _expected) <= _error, $"{_what}: {_value}, expected {_expected}"); }
/// Expects a JobsError as the return value, and the same from jobs_last_error_code
function jt_code(_code, _expected, _what) { return jt_ok(_code == _expected && jobs_last_error_code() == _expected, $"{_what}: code {_code}, expected {_expected}"); }

/// The job must end like this; then the check runs inside its callback, where its result is still there
function jt_job(_job, _name, _check = undefined, _status = JobsStatus.Done)
{
    if (!jt_ok(_job > 0, $"{_name} starts ({_job})")) return _job;
    global.jt.pending++;
    global.jt.names[$ _name] = true;
    var _c = { title: _name, check: _check, status: _status, job: _job, calls: 0, part: global.jt.index };
    jobs_on_finish(_job, method(_c, function(_j, _s, _message)
    {
        calls++;
        if (part != global.jt.index) { jt_ok(false, $"{title} answered after its part"); return; }
        if (calls > 1) { jt_ok(false, $"{title} answered {calls} times"); return; }
        global.jt.pending--;
        global.jt.frames = 0;
        variable_struct_remove(global.jt.names, title);
        var _good = jt_ok(_j == job && _s == status, $"{title}: status {_s}, expected {status} {_message}");
        if (_good && check != undefined) check(_j, _message);
    }));
    return _job;
}

/// true if two buffers have the same bytes
function jt_same(_a, _b, _size) { return buffer_get_size(_a) >= _size && buffer_get_size(_b) >= _size && buffer_md5(_a, 0, _size) == buffer_md5(_b, 0, _size); }

/// The job's result has this MD5
function jt_result_md5(_job, _md5, _what)
{
    var _b = jobs_result_buffer(_job);
    jt_ok(_b != -1 && buffer_md5(_b, 0, jobs_data_size(_job)) == _md5, _what);
    if (_b != -1) buffer_delete(_b);
}

/// A buffer of random bytes; text = true: letters that compress well
function jt_random(_size, _text = false)
{
    var _b = buffer_create(_size, buffer_fixed, 1);
    if (_text) for (var _i = 0; _i < _size; _i++) buffer_write(_b, buffer_u8, 97 + irandom(5) * irandom(4));
    else for (var _i = 0; _i < _size; _i++) buffer_write(_b, buffer_u8, irandom(255));
    return _b;
}

// ---------------------------------------------------------------------------------------------------------------------

function jt_general()
{
    jt_ok(jobs_is_ready(), "ready");
    jt_ok(jobs_get_version() == "GMJobs 1.0.0", "version " + jobs_get_version());
    var _i = jobs_get_info();
    jt_ok(_i.cores >= 1 && _i.jobs == 0 && _i.data_blocks == 0, "info at the start");
    if (os_browser == browser_not_a_browser) jt_ok(_i.workers >= 1 && _i.web_workers == 0, $"{_i.workers} threads");
    else jt_ok(_i.workers == 0, "no threads in a browser");
    jt_code(jobs_set_frame_budget(0), JobsError.InvalidArgument, "a budget of 0");
    jt_code(jobs_set_frame_budget(4), JobsError.Ok, "budget");
    jt_ok(jobs_last_error() == "", "no error text after a good call");
    // numbers that are no jobs
    var _none = [0, -1, 999999, 1.5, infinity, NaN];
    for (var _k = 0; _k < array_length(_none); _k++)
    {
        var _n = _none[_k];
        jt_ok(jobs_get_status(_n) == JobsStatus.None && jobs_is_finished(_n), $"status of {_n}");
        jt_code(jobs_get_error_code(_n), JobsError.InvalidHandle, $"error code of {_n}");
        jt_ok(jobs_last_error() != "", "says why");
        jt_code(jobs_destroy(_n), JobsError.InvalidHandle, $"destroy {_n}");
        jt_code(jobs_data_destroy(_n), JobsError.InvalidHandle, $"data destroy {_n}");
        jt_code(jobs_data_size(_n), JobsError.InvalidHandle, $"data size {_n}");
        jt_code(jobs_sort(_n, buffer_f32, false), JobsError.InvalidHandle, $"sort {_n}");
    }
    jt_code(jobs_keep(999999), JobsError.InvalidHandle, "keep");
    jt_code(jobs_set_priority(999999, 1), JobsError.InvalidHandle, "set_priority");
    jt_code(jobs_add_dependency(999999, 999998), JobsError.InvalidHandle, "add_dependency");
    jt_code(jobs_data_take(999999), JobsError.InvalidHandle, "data_take");
    jt_code(jobs_group([999999]), JobsError.InvalidHandle, "group");
    jt_code(jobs_set_default_priority(7), JobsError.InvalidArgument, "default priority 7");
    jt_code(jobs_set_default_priority(JobsPriority.Normal), JobsError.Ok, "default priority");
    jt_ok(!jobs_cancel(999999) && jobs_last_error_code() == JobsError.InvalidHandle, "cancel");
    jt_ok(jobs_wait(999999, 10) == JobsStatus.None, "wait for nothing");
    jt_ok(jobs_get_progress(999999) == 0 && jobs_get_time(999999) == 0 && jobs_get_work_time(999999) == 0 && jobs_get_value(999999, 0) == 0 && jobs_get_text(999999) == "", "reading nothing");
    jt_ok(jobs_get_error(999999) != "", "get_error of nothing");
    jt_ok(jobs_on_finish(999999, function() {}) == JobsError.InvalidHandle, "on_finish");
}

/// What happens when the game changes, resizes or deletes a buffer that a job uses: nothing
function jt_lifetime()
{
    var _size = 300000, _b = jt_random(_size), _md5 = buffer_md5(_b, 0, _size);
    var _check = method({ want: _md5 }, function(_j) { jt_ok(jobs_get_text(_j) == want, "the bytes of the moment when jobs_source was called"); });
    // deleted at once
    var _c = buffer_create(_size, buffer_fixed, 1);
    buffer_copy(_b, 0, _size, _c, 0);
    var _job = jobs_hash(jobs_source(_c), JobsHash.MD5);
    buffer_delete(_c);
    jt_job(_job, "deleted buffer", _check);
    // changed at once
    _c = buffer_create(_size, buffer_fixed, 1);
    buffer_copy(_b, 0, _size, _c, 0);
    _job = jobs_hash(jobs_source(_c, 0, _size), JobsHash.MD5);
    buffer_fill(_c, 0, buffer_u8, 0, _size);
    jt_job(_job, "changed buffer", _check);
    // resized and deleted while the job is certainly still waiting
    buffer_copy(_b, 0, _size, _c, 0);
    jobs_hold(true);
    _job = jobs_hash(jobs_source(_c, 0, _size), JobsHash.MD5);
    buffer_resize(_c, 16);
    buffer_delete(_c);
    jt_ok(jobs_get_status(_job) == JobsStatus.Waiting, "held");
    jobs_hold(false);
    jt_job(_job, "resized buffer", _check);
    // a block freed while jobs use it
    var _d = jobs_data_from_buffer(_b);
    buffer_delete(_b);
    _job = jobs_hash(_d, JobsHash.MD5);
    var _two = jobs_hash(_d, JobsHash.MD5);
    jt_code(jobs_data_destroy(_d), JobsError.Ok, "block destroyed while two jobs need it");
    jt_code(jobs_data_size(_d), JobsError.InvalidHandle, "its number is gone");
    jt_job(_job, "destroyed block", _check);
    jt_job(_two, "destroyed block, second job", _check);
}

function jt_data()
{
    var _b = buffer_create(64, buffer_fixed, 1);
    for (var _i = 0; _i < 16; _i++) buffer_write(_b, buffer_f32, _i * 1.5);
    var _d = jobs_data_from_buffer(_b);
    jt_ok(_d > 0 && jobs_data_size(_d) == 64 && jobs_data_width(_d) == 0 && jobs_data_height(_d) == 0, "block");
    jt_ok(jobs_data_read(_d, 12, buffer_f32) == 4.5, "read f32");
    jt_ok(jobs_data_read(_d, 62, buffer_f32) == 0 && jobs_last_error_code() == JobsError.BufferTooSmall, "read past the end");
    jt_ok(jobs_data_read(_d, 0, buffer_string) == 0 && jobs_last_error_code() == JobsError.InvalidArgument, "a type that is no number");
    var _a = jobs_result_array(_d, buffer_f32);
    jt_ok(array_length(_a) == 16 && _a[15] == 22.5, "result_array of a block");
    _a = jobs_result_array(_d, buffer_f32, 2, 3);
    jt_ok(array_length(_a) == 3 && _a[0] == 3 && _a[2] == 6, "part of it");
    jt_ok(array_length(jobs_result_array(_d, buffer_f32, 99)) == 0, "nothing after the end");
    // write into it
    buffer_poke(_b, 0, buffer_u32, 123456789);
    jt_code(jobs_data_write(_d, 8, _b, 0, 4), JobsError.Ok, "data_write");
    jt_ok(jobs_data_read(_d, 8, buffer_u32) == 123456789 && jobs_data_read(_d, 4, buffer_f32) == 1.5 && jobs_data_read(_d, 12, buffer_f32) == 4.5, "only those bytes");
    jt_code(jobs_data_write(_d, 62, _b, 0, 4), JobsError.BufferTooSmall, "write past the end");
    jt_code(jobs_data_write(_d, 0, _b, 62, 4), JobsError.BufferTooSmall, "write from past the end of the buffer");
    jobs_hold(true);
    var _job = jobs_hash(_d, JobsHash.CRC32);
    jt_code(jobs_data_write(_d, 0, _b, 0, 4), JobsError.Busy, "write while a job needs it");
    jobs_hold(false);
    jt_job(_job, "hash of a block");
    // out
    var _out = buffer_create(64, buffer_fixed, 1);
    buffer_fill(_out, 0, buffer_u8, 7, 64);
    jt_ok(jobs_data_to_buffer(_d, 8, 4, _out, 20) == 4 && buffer_peek(_out, 20, buffer_u32) == 123456789 && buffer_peek(_out, 19, buffer_u8) == 7 && buffer_peek(_out, 24, buffer_u8) == 7, "data_to_buffer");
    jt_code(jobs_data_to_buffer(_d, 0, -1, _out, 8), JobsError.BufferTooSmall, "a buffer that is too small");
    jt_code(jobs_data_to_buffer(_d, 100, 1, _out, 0), JobsError.InvalidArgument, "offset past the end");
    jobs_data_destroy(_d);
    // sources: parts, one use, wrong ranges
    var _s = jobs_source(_b, 4, 8);
    jt_ok(jobs_data_size(_s) == 8 && jobs_data_read(_s, 0, buffer_f32) == 1.5, "source of a part");
    jt_job(jobs_hash(_s, JobsHash.CRC32), "first use");
    jt_code(jobs_hash(_s, JobsHash.CRC32), JobsError.InvalidHandle, "second use");
    jt_code(jobs_source(_b, 60, 8), JobsError.BufferTooSmall, "source past the end");
    jt_code(jobs_source(_b, -1), JobsError.InvalidArgument, "source from before the start");
    _s = jobs_source(_b, 60);
    jt_ok(jobs_data_size(_s) == 4, "to the end");
    jobs_data_destroy(_s);
    // a source given with wrong arguments is used up too
    _s = jobs_source(_b);
    jt_code(jobs_sort(_s, buffer_string, false), JobsError.InvalidArgument, "type of sort");
    jt_code(jobs_data_size(_s), JobsError.InvalidHandle, "source used up");
    _d = jobs_data_create(10);
    jt_ok(jobs_data_size(_d) == 10 && jobs_data_read(_d, 9, buffer_u8) == 0, "data_create");
    jobs_data_destroy(_d);
    jt_code(jobs_data_create(-1), JobsError.InvalidArgument, "size -1");
    _s = jobs_source_text("ñandú 🎮");
    jt_ok(jobs_data_read_text(_s, 0, -1) == "ñandú 🎮" && jobs_data_size(_s) == string_byte_length("ñandú 🎮"), "text with all kinds of letters");
    jobs_data_destroy(_s);
    _d = jobs_data_from_array([1, 2, 300], buffer_u16);
    jt_ok(jobs_data_size(_d) == 6 && jobs_data_read(_d, 4, buffer_u16) == 300, "data_from_array");
    jobs_data_destroy(_d);
    buffer_delete(_b);
    buffer_delete(_out);
}

function jt_sort()
{
    var _types = [buffer_u8, buffer_s8, buffer_u16, buffer_s16, buffer_u32, buffer_s32, buffer_f32, buffer_f64];
    for (var _k = 0; _k < 8; _k++)
    {
        var _type = _types[_k], _n = 3000, _a = array_create(_n);
        for (var _i = 0; _i < _n; _i++) switch (_type)
        {
            case buffer_u8: _a[_i] = irandom(255); break;
            case buffer_s8: _a[_i] = irandom_range(-128, 127); break;
            case buffer_u16: _a[_i] = irandom(65535); break;
            case buffer_s16: _a[_i] = irandom_range(-32768, 32767); break;
            case buffer_u32: _a[_i] = irandom(2000000000) * 2; break;
            case buffer_s32: _a[_i] = irandom(2000000000) * choose(-1, 1); break;
            default: _a[_i] = irandom_range(-400000, 400000) / 4; break;
        }
        // floats have 24 bits: keep the array's numbers as the buffer will have them
        var _s1 = jobs_source_array(_a, _type), _s2 = jobs_source_array(_a, _type);
        array_sort(_a, true);
        var _compare = function(_j)
        {
            var _r = jobs_result_array(_j, type), _n = array_length(a), _good = array_length(_r) == _n && jobs_get_value(_j, 0) == _n;
            for (var _i = 0; _good && _i < _n; _i++) _good = _r[_i] == a[down ? _n - 1 - _i : _i];
            jt_ok(_good, $"same as array_sort, type {type}, descending {down}");
        };
        jt_job(jobs_sort(_s1, _type, false), $"sort type {_type}", method({ a: _a, type: _type, down: false }, _compare));
        jt_job(jobs_sort(_s2, _type, true), $"sort down type {_type}", method({ a: _a, type: _type, down: true }, _compare));
    }
    // large enough for several threads
    var _many = 200000, _b = buffer_create(_many * 4, buffer_fixed, 4);
    for (var _i = 0; _i < _many; _i++) buffer_write(_b, buffer_f32, random_range(-1000, 1000));
    jt_job(jobs_sort(jobs_source(_b), buffer_f32, false), "sort 200000", function(_j)
    {
        var _r = jobs_result_array(_j, buffer_f32), _good = array_length(_r) == 200000;
        for (var _i = 1; _good && _i < 200000; _i++) _good = _r[_i - 1] <= _r[_i];
        jt_ok(_good, "in order");
        jt_ok(jobs_get_time(_j) >= 0 && jobs_get_work_time(_j) >= 0 && jobs_get_progress(_j) == 1, "times and progress");
        jt_log($"  200,000 numbers sorted in {jobs_get_time(_j)} ms, {jobs_get_work_time(_j)} ms of work");
    });
    buffer_delete(_b);
    jt_job(jobs_sort(jobs_source_array([], buffer_f32), buffer_f32, false), "sort nothing", function(_j) { jt_ok(jobs_data_size(_j) == 0 && jobs_get_value(_j, 0) == 0, "empty result"); });
    // records: 12 bytes, key s16 at 6. Equal keys keep their order
    _b = buffer_create(500 * 12, buffer_fixed, 1);
    for (var _i = 0; _i < 500; _i++) { buffer_write(_b, buffer_u32, _i); buffer_write(_b, buffer_u16, 7); buffer_write(_b, buffer_s16, irandom_range(-20, 20)); buffer_write(_b, buffer_f32, _i); }
    jt_job(jobs_sort_records(jobs_source(_b), 12, buffer_s16, 6, false, false), "sort records", function(_j)
    {
        var _r = jobs_result_buffer(_j), _good = jobs_data_size(_j) == 6000;
        for (var _i = 1; _good && _i < 500; _i++)
        {
            var _k0 = buffer_peek(_r, _i * 12 - 6, buffer_s16), _k1 = buffer_peek(_r, _i * 12 + 6, buffer_s16);
            _good = _k0 < _k1 || (_k0 == _k1 && buffer_peek(_r, _i * 12 - 12, buffer_u32) < buffer_peek(_r, _i * 12, buffer_u32));
            if (buffer_peek(_r, _i * 12, buffer_u32) != buffer_peek(_r, _i * 12 + 8, buffer_f32)) _good = false;
        }
        jt_ok(_good, "records in order, whole, equal ones as they were");
        buffer_delete(_r);
    });
    jt_job(jobs_sort_records(jobs_source(_b), 12, buffer_s16, 6, true, true), "sort indices", method({ b: _b }, function(_j)
    {
        var _r = jobs_result_array(_j, buffer_u32), _good = array_length(_r) == 500;
        for (var _i = 1; _good && _i < 500; _i++) _good = buffer_peek(b, _r[_i - 1] * 12 + 6, buffer_s16) >= buffer_peek(b, _r[_i] * 12 + 6, buffer_s16);
        jt_ok(_good, "indices in order, largest first");
        buffer_delete(b);
    }));
    jt_code(jobs_sort_records(jobs_source_array([1, 2], buffer_f32), 4, buffer_f32, 2, false, false), JobsError.InvalidArgument, "a key outside the record");
    jt_job(jobs_sort(jobs_source_array([1, 2, 3], buffer_u8), buffer_f32, false), "less than one number", function(_j) { jt_ok(jobs_get_value(_j, 0) == 0 && jobs_data_size(_j) == 0, "bytes after the last whole number are left out"); });
}

function jt_filter()
{
    var _n = 4000, _a = array_create(_n);
    for (var _i = 0; _i < _n; _i++) _a[_i] = irandom(100) / 4;
    for (var _k = 0; _k < 8; _k++)
    {
        var _want = [];
        for (var _i = 0; _i < _n; _i++)
        {
            var _v = _a[_i], _keep = false;
            switch (_k)
            {
                case JobsCompare.Equal: _keep = _v == 10; break;
                case JobsCompare.NotEqual: _keep = _v != 10; break;
                case JobsCompare.Less: _keep = _v < 10; break;
                case JobsCompare.LessEqual: _keep = _v <= 10; break;
                case JobsCompare.Greater: _keep = _v > 10; break;
                case JobsCompare.GreaterEqual: _keep = _v >= 10; break;
                case JobsCompare.Between: _keep = _v >= 10 && _v <= 15; break;
                case JobsCompare.Outside: _keep = _v < 10 || _v > 15; break;
            }
            if (_keep) array_push(_want, _v);
        }
        jt_job(jobs_filter(jobs_source_array(_a, buffer_f32), buffer_f32, _k, 10, 15), $"filter {_k}", method({ want: _want, k: _k }, function(_j)
        {
            jt_ok(array_equals(jobs_result_array(_j, buffer_f32), want) && jobs_get_value(_j, 0) == array_length(want), $"filter {k} like a loop");
        }));
    }
    var _b = buffer_create(800, buffer_fixed, 1);
    for (var _i = 0; _i < 100; _i++) { buffer_write(_b, buffer_s32, _i); buffer_write(_b, buffer_f32, _i mod 10); }
    jt_job(jobs_filter_records(jobs_source(_b), 8, buffer_f32, 4, JobsCompare.Equal, 3, 0, false), "filter records", function(_j)
    {
        jt_ok(jobs_get_value(_j, 0) == 10 && jobs_data_size(_j) == 80 && jobs_data_read(_j, 8, buffer_s32) == 13, "whole records");
    });
    jt_job(jobs_filter_records(jobs_source(_b), 8, buffer_f32, 4, JobsCompare.Between, 3, 4, true), "filter indices", function(_j)
    {
        var _r = jobs_result_array(_j, buffer_u32);
        jt_ok(array_length(_r) == 20 && _r[0] == 3 && _r[1] == 4 && _r[2] == 13, "indices");
    });
    buffer_delete(_b);
    jt_code(jobs_filter(jobs_source_array(_a, buffer_f32), buffer_f32, 99, 0, 0), JobsError.InvalidArgument, "comparison 99");
}

function jt_stats()
{
    jt_job(jobs_stats(jobs_source_array([4, -2, 10, 4], buffer_s16), buffer_s16), "stats", function(_j)
    {
        var _s = jobs_stats_read(_j);
        jt_ok(_s.count == 4 && _s.sum == 16 && _s.mean == 4 && _s.minimum == -2 && _s.maximum == 10 && _s.index_min == 1 && _s.index_max == 2, $"numbers: {_s}");
        jt_near(_s.variance, 18, 0.0001, "variance");
        jt_ok(jobs_data_size(_j) == 64 && jobs_data_read(_j, 8, buffer_f64) == 16, "also as the result");
        jt_ok(jobs_get_value(_j, 8) == 0 && jobs_last_error_code() == JobsError.InvalidArgument, "value 8");
    });
    var _n = 150000, _b = buffer_create(_n * 8, buffer_fixed, 1), _sum = 0;
    for (var _i = 0; _i < _n; _i++) { var _v = irandom(1000); _sum += _v; buffer_write(_b, buffer_u32, _v); buffer_write(_b, buffer_f32, -_i); }
    jt_job(jobs_stats_records(jobs_source(_b), 8, buffer_u32, 0), "stats of records", method({ want: _sum }, function(_j) { jt_ok(jobs_get_value(_j, JobsStat.Sum) == want && jobs_get_value(_j, JobsStat.Count) == 150000, "sum of 150000"); }));
    jt_job(jobs_stats_records(jobs_source(_b), 8, buffer_f32, 4), "stats of records 2", function(_j) { jt_ok(jobs_get_value(_j, JobsStat.Min) == -149999 && jobs_get_value(_j, JobsStat.IndexMin) == 149999, "smallest"); });
    buffer_delete(_b);
}

function jt_math()
{
    // the same as a loop in GML
    var _n = 5000, _b = buffer_create(_n * 16, buffer_fixed, 4), _want = array_create(_n * 4), _dt = 0.25;
    for (var _i = 0; _i < _n; _i++)
    {
        var _x = random(1000), _y = random(1000), _vx = random_range(-50, 50), _vy = random_range(-50, 50);
        buffer_write(_b, buffer_f32, _x); buffer_write(_b, buffer_f32, _y); buffer_write(_b, buffer_f32, _vx); buffer_write(_b, buffer_f32, _vy);
        _x += _vx * _dt;
        if (_x < 0 || _x > 1000) _vx = -_vx;
        _y = clamp(_y + _vy * _dt, 0, 1000);
        _want[_i * 4] = _x; _want[_i * 4 + 1] = _y; _want[_i * 4 + 2] = _vx; _want[_i * 4 + 3] = _vy;
    }
    jt_job(jobs_math(jobs_source(_b), "x:f32 y:f32 vx:f32 vy:f32", "x += vx * p0; vx = (x < 0 or x > p1) ? -vx : vx; y = clamp(y + vy * p0, 0, p1)", [_dt, 1000]), "math", method({ want: _want }, function(_j)
    {
        var _r = jobs_result_array(_j, buffer_f32), _good = array_length(_r) == array_length(want) && jobs_get_value(_j, 0) == 5000;
        for (var _i = 0; _good && _i < array_length(_r); _i++) _good = abs(_r[_i] - want[_i]) < 0.01;
        jt_ok(_good, "like the loop in GML");
    }));
    buffer_delete(_b);
    // every function against GameMaker's
    var _tests = [
        ["min(a, b)", function(a, b) { return min(a, b); }], ["max(a, b)", function(a, b) { return max(a, b); }], ["clamp(a, -1, 1)", function(a, b) { return clamp(a, -1, 1); }],
        ["lerp(a, b, 0.25)", function(a, b) { return lerp(a, b, 0.25); }], ["abs(a)", function(a, b) { return abs(a); }], ["floor(a)", function(a, b) { return floor(a); }],
        ["ceil(a)", function(a, b) { return ceil(a); }], ["round(b)", function(a, b) { return round(b); }], ["frac(b)", function(a, b) { return frac(b); }], ["sign(a)", function(a, b) { return sign(a); }],
        ["sqrt(b)", function(a, b) { return sqrt(b); }], ["sqr(a)", function(a, b) { return sqr(a); }], ["power(b, 1.5)", function(a, b) { return power(b, 1.5); }], ["exp(a)", function(a, b) { return exp(a); }],
        ["ln(b)", function(a, b) { return ln(b); }], ["log2(b)", function(a, b) { return log2(b); }], ["log10(b)", function(a, b) { return log10(b); }], ["sin(a)", function(a, b) { return sin(a); }],
        ["cos(a)", function(a, b) { return cos(a); }], ["tan(a)", function(a, b) { return tan(a); }], ["arcsin(a / 4)", function(a, b) { return arcsin(a / 4); }], ["arccos(a / 4)", function(a, b) { return arccos(a / 4); }],
        ["arctan(a)", function(a, b) { return arctan(a); }], ["arctan2(a, b)", function(a, b) { return arctan2(a, b); }], ["dsin(a * 50)", function(a, b) { return dsin(a * 50); }], ["dcos(a * 50)", function(a, b) { return dcos(a * 50); }],
        ["point_distance(a, b, 3, 4)", function(a, b) { return point_distance(a, b, 3, 4); }], ["point_direction(a, b, 3, 4)", function(a, b) { return point_direction(a, b, 3, 4); }],
        ["a mod 2", function(a, b) { return a mod 2; }], ["b div 2", function(a, b) { return b div 2; }], ["-a", function(a, b) { return -a; }], ["!(a > 0)", function(a, b) { return a > 0 ? 0 : 1; }],
        ["a > 0 and b > 1", function(a, b) { return a > 0 && b > 1 ? 1 : 0; }], ["a < 0 or b < 1", function(a, b) { return a < 0 || b < 1 ? 1 : 0; }], ["a == a ? 1 : 2", function(a, b) { return 1; }],
        ["a != b", function(a, b) { return 1; }], ["(a + b) * 2 - 1 / b", function(a, b) { return (a + b) * 2 - 1 / b; }], ["pi", function(a, b) { return pi; }], ["$ff + 1e2 + .5", function(a, b) { return 355.5; }],
        ["i", function(a, b, i) { return i; }], ["n", function(a, b, i) { return 4; }]];
    var _a = [-1.75, 0.6, 2.2, -0.4], _bb = [0.3, 2.3, 1.1, 3.8], _flat = [];
    for (var _i = 0; _i < 4; _i++) array_push(_flat, _a[_i], _bb[_i]);
    var _data = jobs_data_from_array(_flat, buffer_f64);
    for (var _k = 0; _k < array_length(_tests); _k++)
    {
        var _w = array_create(4), _f = _tests[_k][1];
        for (var _i = 0; _i < 4; _i++) _w[_i] = real(_f(_a[_i], _bb[_i], _i));
        jt_job(jobs_math_multi([_data], "a:f64 b:f64", "r = " + _tests[_k][0], "r:f64"), "math " + _tests[_k][0], method({ w: _w, what: _tests[_k][0] }, function(_j)
        {
            var _r = jobs_result_array(_j, buffer_f64), _good = array_length(_r) == 4;
            for (var _i = 0; _good && _i < 4; _i++) _good = abs(_r[_i] - w[_i]) < 0.0001;
            jt_ok(_good, $"{what} = {_r}, expected {w}");
        }));
    }
    jobs_data_destroy(_data);
    // several sources, other types, a variable
    jt_job(jobs_math_multi([jobs_source_array([1, 2, 3], buffer_u8), jobs_source_array([10, 20, 30], buffer_f32)], "a:u8 | b:f32", "t = a * b; lo = t; hi = t + 1000", "lo:s16 hi:f64"), "two sources", function(_j)
    {
        jt_ok(jobs_data_size(_j) == 30 && jobs_data_read(_j, 20, buffer_s16) == 90 && jobs_data_read(_j, 12, buffer_f64) == 1040, "another layout");
    });
    jt_job(jobs_math(jobs_source_array([300, -5, 2.5], buffer_f32), "v:f32", "v = random(5, 1) - random(5, 2)"), "random", function(_j) { var _r = jobs_result_array(_j, buffer_f32); jt_ok(abs(_r[0]) < 5 && _r[0] != _r[1] && _r[0] != 0, "random numbers"); });
    jt_ok(jobs_math_check("x:f32", "x = x + 1", "") == "", "a good program");
    var _bad = ["x = ", "x = x +* 2", "x = nothing + 1", "x = foo(1)", "x = (1", "= 3", "x = min(1)", "i = 2"];
    for (var _i = 0; _i < array_length(_bad); _i++) jt_ok(jobs_math_check("x:f32", _bad[_i], "") != "", $"says what is wrong with '{_bad[_i]}'");
    jt_ok(jobs_math_check("x:f31", "x = 1", "") != "" && jobs_math_check("", "x = 1", "") != "" && jobs_math_check("x:f32", "x = 1", "y:f32") != "", "bad layouts");
    jt_code(jobs_math(jobs_source_array([1], buffer_f32), "x:f32", "x = y"), JobsError.InvalidArgument, "a bad program does not start");
    jt_job(jobs_math_multi([jobs_source_array([1, 2], buffer_f32), jobs_source_array([1], buffer_f32)], "a:f32|b:f32", "c = a + b", "c:f32"), "sources of different length", function(_j) { jt_ok(jobs_data_size(_j) == 4 && jobs_get_value(_j, 0) == 1 && jobs_data_read(_j, 0, buffer_f32) == 2, "as many records as the shortest has"); });
}

function jt_hash()
{
    var _known = [[JobsHash.CRC32, "123456789", "cbf43926"], [JobsHash.MD5, "abc", "900150983cd24fb0d6963f7d28e17f72"], [JobsHash.SHA1, "abc", "a9993e364706816aba3e25717850c26c9cd0d89d"],
        [JobsHash.SHA256, "abc", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"], [JobsHash.XXH64, "abc", "44bc2cf5ad770999"], [JobsHash.XXH64, "", "ef46db3751d8e999"], [JobsHash.MD5, "", "d41d8cd98f00b204e9800998ecf8427e"]];
    for (var _i = 0; _i < array_length(_known); _i++)
        jt_job(jobs_hash(jobs_source_text(_known[_i][1]), _known[_i][0]), $"hash {_i}", method({ want: _known[_i][2] }, function(_j) { jt_ok(jobs_get_text(_j) == want, $"{jobs_get_text(_j)}, expected {want}"); }));
    var _b = jt_random(123457);
    jt_job(jobs_hash(jobs_source(_b), JobsHash.MD5), "md5", method({ want: buffer_md5(_b, 0, 123457) }, function(_j) { jt_ok(jobs_get_text(_j) == want, "like buffer_md5"); }));
    jt_job(jobs_hash(jobs_source(_b), JobsHash.SHA1), "sha1", method({ want: buffer_sha1(_b, 0, 123457) }, function(_j)
    {
        if (os_browser == browser_not_a_browser) jt_ok(jobs_get_text(_j) == want, "like buffer_sha1");
        else if (jobs_get_text(_j) != want) jt_log($"  buffer_sha1 of this browser build says {want}, jobs_hash {jobs_get_text(_j)}");
    }));
    for (var _i = 0; _i < 123457; _i++) buffer_poke(_b, _i, buffer_u8, (_i * _i + _i div 7) mod 256);
    jt_job(jobs_hash(jobs_source(_b), JobsHash.SHA1), "sha1 of a pattern", function(_j) { jt_ok(jobs_get_text(_j) == "417ef08348806723702fb34aeca4ad541364cd21", "like Python's: " + jobs_get_text(_j)); });
    buffer_delete(_b);
    jt_code(jobs_hash(jobs_source_text("x"), 17), JobsError.InvalidArgument, "algorithm 17");
}

function jt_compression()
{
    var _n = 400000, _b = jt_random(_n, true), _md5 = buffer_md5(_b, 0, _n);
    // ours to GameMaker
    jt_job(jobs_compress(jobs_source(_b), JobsCompression.Zlib, 6), "compress", method({ want: _md5, n: _n }, function(_j)
    {
        jt_ok(jobs_data_size(_j) < n * 0.6, $"smaller: {jobs_data_size(_j)} of {n}");
        var _c = jobs_result_buffer(_j), _d = buffer_decompress(_c);
        jt_ok(_d >= 0 && buffer_md5(_d, 0, n) == want, "buffer_decompress reads it");
        buffer_delete(_c);
        if (_d >= 0) buffer_delete(_d);
    }));
    // GameMaker's to ours
    var _c = buffer_compress(_b, 0, _n);
    var _whole = method({ want: _md5 }, function(_j) { jt_result_md5(_j, want, "the same bytes again"); });
    jt_job(jobs_decompress(jobs_source(_c), JobsCompression.Zlib, 0), "decompress buffer_compress", _whole);
    jt_job(jobs_decompress(jobs_source(_c), JobsCompression.Automatic, 0), "decompress, kind found by itself", _whole);
    jt_job(jobs_decompress(jobs_source(_c), JobsCompression.Zlib, 1000), "decompress with a limit", undefined, JobsStatus.Failed);
    buffer_poke(_c, 5000, buffer_u8, 255 - buffer_peek(_c, 5000, buffer_u8));
    jt_job(jobs_decompress(jobs_source(_c), JobsCompression.Zlib, 0), "damaged data", undefined, JobsStatus.Failed);
    buffer_delete(_c);
    // there and back in one chain
    var _formats = [JobsCompression.Zlib, JobsCompression.Gzip, JobsCompression.Deflate];
    for (var _i = 0; _i < 3; _i++) jt_job(jobs_decompress(jobs_compress(jobs_source(_b), _formats[_i], 1 + _i * 4), _formats[_i], 0), $"there and back {_i}", _whole);
    buffer_delete(_b);
    jt_job(jobs_decompress(jobs_compress(jobs_source_text(""), JobsCompression.Gzip, 9), JobsCompression.Gzip, 0), "nothing, compressed", function(_j) { jt_ok(jobs_data_size(_j) == 0, "still nothing"); });
    jt_job(jobs_decompress(jobs_source_text("this is not compressed"), JobsCompression.Automatic, 0), "no compressed data", function(_j, _m)
    {
        jt_ok(jobs_get_error_code(_j) == JobsError.BadData && _m != "" && jobs_get_error(_j) == _m, "BadData: " + _m);
    }, JobsStatus.Failed);
    jt_code(jobs_compress(jobs_source_text("x"), 0, 10), JobsError.InvalidArgument, "level 10");
}

function jt_files()
{
    if (os_type == os_android && os_browser == browser_not_a_browser) // included files stay inside the APK: the game saves a copy
    {
        var _copy = buffer_load("gmjobs_test.json");
        buffer_save(_copy, "gmjobs_test.json");
        buffer_delete(_copy);
    }
    jt_job(jobs_file_read("gmjobs_test.json"), "read an included file", function(_j)
    {
        jt_ok(jobs_get_value(_j, 0) == jobs_data_size(_j) && string_pos("\"levels\"", jobs_data_read_text(_j, 0, -1)) > 0, $"{jobs_data_size(_j)} bytes");
    });
    jt_job(jobs_file_read_part("gmjobs_test.json", 2, 6), "read a part", function(_j) { jt_ok(jobs_data_size(_j) == 6 && jobs_data_read_text(_j, 0, -1) == "\"name\"", "6 bytes: " + jobs_data_read_text(_j, 0, -1)); });
    jt_job(jobs_file_read("gmjobs_no_such_file.bin"), "a missing file", function(_j, _m) { jt_ok(jobs_get_error_code(_j) == JobsError.FileNotFound && _m != "", $"FileNotFound: {jobs_get_error_code(_j)} {_m}"); }, JobsStatus.Failed);
    jt_code(jobs_file_read(""), JobsError.InvalidArgument, "no name");
    jt_code(jobs_file_read_part("a", -5, 1), JobsError.InvalidArgument, "offset -5");
    if (os_browser != browser_not_a_browser)
    {
        jt_code(jobs_file_write("x.bin", jobs_source_text("x")), JobsError.NotSupported, "writing in a browser");
        jt_code(jobs_file_append("x.bin", jobs_source_text("x")), JobsError.NotSupported, "appending in a browser");
        return;
    }
    if (directory_exists("gmjobs_autotest_dir")) directory_destroy("gmjobs_autotest_dir");
    jt_code(jobs_file_write("", jobs_source_text("x")), JobsError.InvalidArgument, "writing without a name");
    var _b = jt_random(250000);
    jt_job(jobs_file_write("gmjobs_autotest_dir/sub/ñ data.bin", jobs_source(_b)), "write into folders that are not there", method({ b: _b }, function(_j)
    {
        var _c = buffer_load("gmjobs_autotest_dir/sub/ñ data.bin");
        jt_ok(_c >= 0 && buffer_get_size(_c) == 250000 && jt_same(b, _c, 250000), "buffer_load reads the same");
        if (_c >= 0) buffer_delete(_c);
        buffer_delete(b);
    }));
    // one after the other: the second waits for the first
    jobs_hold(true);
    var _one = jobs_file_write("gmjobs_autotest_append.txt", jobs_source_text("one ")), _two = jobs_file_append("gmjobs_autotest_append.txt", jobs_source_text("two"));
    jt_code(jobs_add_dependency(_two, _one), JobsError.Ok, "add_dependency");
    jt_code(jobs_add_dependency(_one, _two), JobsError.InvalidArgument, "a circle");
    jobs_hold(false);
    jt_job(_one, "write");
    jt_job(_two, "append");
}

function jt_files2()
{
    if (os_browser != browser_not_a_browser) return;
    jt_job(jobs_file_read("gmjobs_autotest_append.txt"), "read it again", function(_j) { jt_ok(jobs_data_read_text(_j, 0, -1) == "one two", "both parts: " + jobs_data_read_text(_j, 0, -1)); });
    jt_job(jobs_file_read("gmjobs_autotest_dir/sub/ñ data.bin"), "read from a folder", function(_j) { jt_ok(jobs_data_size(_j) == 250000, "size"); });
    // the same file again and again: the last one wins, also when the first has much more to do, and reads come in their turn
    var _long = jt_random(400000, true), _n = 6;
    jobs_file_write("gmjobs_autotest_same.bin", jobs_compress(jobs_source(_long), JobsCompression.Gzip, 9), function() {});
    buffer_delete(_long);
    for (var _i = 0; _i < _n; _i++)
    {
        jobs_file_write("gmjobs_autotest_same.bin", jobs_source_text($"save {_i}"), function() {});
        jt_job(jobs_file_read("gmjobs_autotest_same.bin"), $"read between writes {_i}", method({ i: _i }, function(_j) { jt_ok(jobs_data_read_text(_j, 0, -1) == $"save {i}", $"read {i}: " + jobs_data_read_text(_j, 0, -1)); }));
    }
    var _stopped = jobs_file_write("gmjobs_autotest_same.bin", jobs_source_text("not this"), function() {});
    var _after = jobs_file_append("gmjobs_autotest_same.bin", jobs_source_text("!"), function() {});
    jobs_cancel(_stopped);
    jt_job(jobs_file_read("gmjobs_autotest_same.bin"), "a cancelled write does not stop the next one", method({ n: _n }, function(_j)
    {
        var _is = jobs_data_read_text(_j, 0, -1);
        jt_ok(_is == $"save {n - 1}!" || _is == "not this!", "appended: " + _is); // it may have been written already
    }));
    // a whole save game in one chain: compress, then write; read, then decompress
    var _text = json_stringify({ points: 1234, list: array_create(5000, 7) });
    jt_job(jobs_file_write("gmjobs_autotest_save.gz", jobs_compress(jobs_source_text(_text), JobsCompression.Gzip, 6)), "compress and write", method({ text: _text }, function(_j)
    {
        jt_job(jobs_decompress(jobs_file_read("gmjobs_autotest_save.gz"), JobsCompression.Automatic, 0), "read and decompress", method({ text: text }, function(_k) { jt_ok(jobs_data_read_text(_k, 0, -1) == text, "the same save game"); }));
    }));
}

function jt_json()
{
    // json_stringify writes these as marked texts, and json_parse reads them back
    var _special = json_stringify({ a: int64(123456789012), b: int64(-5), c: infinity, d: "@home" });
    jt_job(jobs_json_parse(jobs_source_text(_special)), "marked numbers", method({ text: _special }, function(_j)
    {
        var _o = jobs_json_to_struct(_j), _p = json_parse(text);
        jt_ok(_o.a == _p.a && _o.b == -5 && _o.c == _p.c && _o.d == "@home" && typeof(_o.a) == typeof(_p.a), $"like json_parse: {_o.a} {_o.b} {_o.c}, {_p.a} {_p.b} {_p.c} from {text}");
    }));
    var _src = { name: "Ana á 🎮 \"x\" \\ \n", hp: 12.5, big: 123456789012.5, neg: -0.001, items: [{ id: 1 }, { id: 2, tags: ["a", "b"] }, 3], ok: true, no: false, none: {}, empty: [], deep: [[1, 2], [3, [4]]] };
    jt_job(jobs_json_parse(jobs_source_text(json_stringify(_src))), "json", method({ src: _src }, function(_j)
    {
        var _o = jobs_json_to_struct(_j);
        jt_ok(is_struct(_o) && _o.name == src.name && _o.hp == 12.5 && _o.big == 123456789012.5 && abs(_o.neg + 0.001) <= 0.0000001 && _o.items[1].tags[1] == "b" && _o.items[2] == 3 && _o.ok && !_o.no
            && array_length(_o.empty) == 0 && struct_names_count(_o.none) == 0 && _o.deep[1][1][0] == 4, $"json_to_struct: {string_replace_all(string(_o), "\n", " ")}");
        jt_ok(struct_names_count(_o) == struct_names_count(src), "all members");
        jt_ok(jobs_json_type(_j, 0) == JobsJson.Object && jobs_json_count(_j, 0) == 10, "type and count");
        var _v = jobs_json_find(_j, 0, "items[1].tags[0]");
        jt_ok(jobs_json_string(_j, _v) == "a" && jobs_json_type(_j, _v) == JobsJson.String, "find");
        jt_ok(jobs_json_find(_j, 0, "items[9]") == -1 && jobs_json_find(_j, 0, "nothing.here") == -1 && jobs_json_type(_j, -1) == -1, "find what is not there");
        jt_ok(jobs_json_real(_j, jobs_json_get(_j, 0, "hp")) == 12.5 && jobs_json_real(_j, jobs_json_get(_j, 0, "ok")) == 1 && jobs_json_string(_j, jobs_json_get(_j, 0, "name")) == src.name, "get");
        var _items = jobs_json_get(_j, 0, "items"), _x = jobs_json_at(_j, _items, 0), _n = 0;
        repeat (jobs_json_count(_j, _items)) { _n++; if (_n == 3) jt_ok(jobs_json_real(_j, _x) == 3, "next"); _x = jobs_json_next(_j, _x); }
        jt_ok(_n == 3 && jobs_json_name(_j, _items) == "items" && jobs_json_at(_j, _items, 3) == -1, "name, at");
        jt_ok(array_length(jobs_json_to_struct(_j, _items)) == 3 && jobs_json_to_struct(_j, 9999) == undefined, "only a part");
        // the block outlives the job
        var _d = jobs_data_take(_j);
        jt_ok(_d > 0 && jobs_json_real(_d, jobs_json_find(_d, 0, "big")) == 123456789012.5, "data_take");
        jobs_data_destroy(_d);
    }));
    var _bad = ["{\"a\":1,}", "[1,2", "{a:1}", "nul", "[1 2]", "\"abc", "[01]", "", "[1]x", "{\"a\" 1}"];
    for (var _i = 0; _i < array_length(_bad); _i++)
        jt_job(jobs_json_parse(jobs_source_text(_bad[_i])), $"bad json {_i}", function(_j, _m) { jt_ok(jobs_get_error_code(_j) == JobsError.BadData && _m != "", "says where: " + _m); }, JobsStatus.Failed);
    jt_job(jobs_json_parse(jobs_file_read("gmjobs_test.json")), "read and parse a file", function(_j) { jt_ok(jobs_json_real(_j, jobs_json_find(_j, 0, "levels[2].enemies[1].hp")) == 75, "a value deep inside"); });
    // large
    var _list = [];
    for (var _i = 0; _i < 3000; _i++) array_push(_list, { id: _i, pos: [_i / 2, -_i], label: $"unit {_i}" });
    jt_job(jobs_json_parse(jobs_source_text(json_stringify(_list))), "large json", function(_j)
    {
        jt_ok(jobs_json_count(_j, 0) == 3000 && jobs_json_string(_j, jobs_json_find(_j, 0, "[2999].label")) == "unit 2999" && jobs_json_real(_j, jobs_json_find(_j, 0, "[1001].pos[0]")) == 500.5, "3000 units");
    });
    jt_job(jobs_sort(jobs_source_array([1, 2], buffer_f32), buffer_f32, false), "no json", function(_j) { jt_ok(jobs_json_type(_j, 0) == -1 && jobs_last_error_code() == JobsError.BadData, "json functions on another job"); });
}

/// 8 x 6 pixels with different colours
function jt_picture()
{
    var _b = buffer_create(192, buffer_fixed, 1);
    for (var _i = 0; _i < 48; _i++) { buffer_write(_b, buffer_u8, _i * 5); buffer_write(_b, buffer_u8, 255 - _i * 3); buffer_write(_b, buffer_u8, (_i * 37) mod 256); buffer_write(_b, buffer_u8, _i mod 3 == 0 ? 255 : 100 + _i); }
    return _b;
}

function jt_images()
{
    var _b = jt_picture(), _md5 = buffer_md5(_b, 0, 192);
    var _same = method({ want: _md5 }, function(_j) { jt_result_md5(_j, want, "the same picture again"); });
    var _ops = [JobsImageOp.SwapRedBlue, JobsImageOp.Invert, JobsImageOp.FlipX, JobsImageOp.FlipY, JobsImageOp.Rotate180];
    for (var _i = 0; _i < 5; _i++) jt_job(jobs_image_convert(jobs_image_convert(jobs_source(_b), 8, 6, _ops[_i]), 0, 0, _ops[_i]), $"convert {_ops[_i]} twice", _same);
    jt_job(jobs_image_convert(jobs_image_convert(jobs_source(_b), 8, 6, JobsImageOp.Rotate90), 0, 0, JobsImageOp.Rotate270), "rotate 90 and 270", _same);
    jt_job(jobs_image_convert(jobs_source(_b), 8, 6, JobsImageOp.Rotate90), "rotate 90", method({ first: buffer_peek(_b, 7 * 4, buffer_u32) }, function(_j)
    {
        jt_ok(jobs_data_width(_j) == 6 && jobs_data_height(_j) == 8 && jobs_get_value(_j, 0) == 6 && jobs_get_value(_j, 1) == 8, "width and height change places");
        jt_ok(jobs_data_read(_j, 0, buffer_u32) == first, "counter-clockwise: the top right pixel is now at the top left");
    }));
    jt_job(jobs_image_convert(jobs_source(_b), 8, 6, JobsImageOp.ToAlpha8), "alpha", function(_j) { jt_ok(jobs_data_size(_j) == 48 && jobs_data_read(_j, 0, buffer_u8) == 255 && jobs_data_read(_j, 1, buffer_u8) == 101, "one byte per pixel"); });
    jt_job(jobs_image_convert(jobs_image_convert(jobs_source(_b), 8, 6, JobsImageOp.ToGray8), 8, 6, JobsImageOp.FromGray8), "gray and back", function(_j)
    {
        jt_ok(jobs_data_size(_j) == 192 && jobs_data_read(_j, 4, buffer_u8) == jobs_data_read(_j, 5, buffer_u8) && jobs_data_read(_j, 7, buffer_u8) == 255, "gray, opaque");
    });
    jt_job(jobs_image_convert(jobs_source(_b), 8, 6, JobsImageOp.Grayscale), "grayscale", function(_j) { jt_ok(jobs_data_read(_j, 40, buffer_u8) == jobs_data_read(_j, 41, buffer_u8) && jobs_data_read(_j, 7, buffer_u8) == 101, "gray, alpha as it was"); });
    jt_job(jobs_image_resize(jobs_source(_b), 8, 6, 16, 12, JobsFilter.Nearest), "twice as large", method({ at: buffer_peek(_b, (2 * 8 + 3) * 4, buffer_u32) }, function(_j)
    {
        jt_ok(jobs_data_width(_j) == 16 && jobs_data_height(_j) == 12 && jobs_data_read(_j, (5 * 16 + 7) * 4, buffer_u32) == at && jobs_data_read(_j, (4 * 16 + 6) * 4, buffer_u32) == at, "pixels doubled");
    }));
    jt_job(jobs_image_color_matrix(jobs_source(_b), 8, 6, [1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0]), "identity matrix", _same);
    jt_job(jobs_image_color_matrix(jobs_source(_b), 8, 6, [0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1]), "matrix", method({ red: buffer_peek(_b, 8, buffer_u8), blue: buffer_peek(_b, 10, buffer_u8) }, function(_j)
    {
        jt_ok(jobs_data_read(_j, 8, buffer_u8) == blue && jobs_data_read(_j, 10, buffer_u8) == red && jobs_data_read(_j, 11, buffer_u8) == 255, "red and blue swapped, opaque");
    }));
    // PNG: there and back, and read by GameMaker itself
    jt_job(jobs_image_decode_png(jobs_image_encode_png(jobs_source(_b), 8, 6, 6)), "PNG there and back", method({ want: _md5 }, function(_j)
    {
        jt_ok(jobs_get_value(_j, 0) == 8 && jobs_get_value(_j, 1) == 6, "its size");
        jt_result_md5(_j, want, "the same pixels");
    }));
    jt_job(jobs_image_convert(jobs_image_convert(jobs_source(_b), 8, 6, JobsImageOp.Premultiply), 0, 0, JobsImageOp.Unpremultiply), "premultiply and back", method({ b: _b }, function(_j)
    {
        var _good = true;
        for (var _i = 0; _i < 192; _i++) if (abs(jobs_data_read(_j, _i, buffer_u8) - buffer_peek(b, _i, buffer_u8)) > 2) _good = false;
        jt_ok(_good, "nearly the same");
        buffer_delete(b);
    }));
    jt_job(jobs_image_decode_png(jobs_source_text("not a PNG")), "no PNG", undefined, JobsStatus.Failed);
    if (os_browser == browser_not_a_browser)
    {
        var _big = jt_random(300 * 200 * 4, true);
        for (var _i = 0; _i < 60000; _i++) buffer_poke(_big, _i * 4 + 3, buffer_u8, 255);
        jt_job(jobs_file_write("gmjobs_autotest_picture.png", jobs_image_encode_png(jobs_source(_big), 300, 200, 6)), "save a PNG", method({ b: _big }, function(_j)
        {
            var _s = sprite_add("gmjobs_autotest_picture.png", 1, false, false, 0, 0);
            if (jt_ok(_s >= 0 && sprite_get_width(_s) == 300 && sprite_get_height(_s) == 200, "sprite_add reads it"))
            {
                var _f = surface_create(300, 200), _r = buffer_create(240000, buffer_fixed, 1);
                surface_set_target(_f);
                draw_clear_alpha(c_black, 0);
                gpu_set_blendenable(false);
                draw_sprite(_s, 0, 0, 0);
                gpu_set_blendenable(true);
                surface_reset_target();
                buffer_get_surface(_r, _f, 0);
                jt_ok(jt_same(b, _r, 240000), "GameMaker draws exactly the pixels we saved");
                buffer_delete(_r);
                surface_free(_f);
            }
            if (_s >= 0) sprite_delete(_s);
            buffer_delete(b);
        }));
    }
    // one colour stays one colour; surfaces
    var _surf = surface_create(120, 80);
    surface_set_target(_surf);
    draw_clear_alpha(make_colour_rgb(51, 102, 204), 1);
    surface_reset_target();
    jt_job(jobs_image_blur(jobs_image_resize(jobs_source_surface(_surf), 120, 80, 77, 33, JobsFilter.Lanczos), 0, 0, 9.5), "resize and blur a surface", function(_j)
    {
        jt_ok(jobs_data_width(_j) == 77 && jobs_data_height(_j) == 33, "size");
        var _good = true;
        for (var _i = 0; _i < 77 * 33; _i += 13) if (abs(jobs_data_read(_j, _i * 4, buffer_u8) - 51) > 1 || abs(jobs_data_read(_j, _i * 4 + 2, buffer_u8) - 204) > 1 || jobs_data_read(_j, _i * 4 + 3, buffer_u8) != 255) _good = false;
        jt_ok(_good, "one colour stays that colour");
        var _s = jobs_result_surface(_j);
        jt_ok(surface_exists(_s) && surface_get_width(_s) == 77 && abs(colour_get_red(surface_getpixel(_s, 40, 20)) - 51) <= 1, "result_surface");
        jt_ok(jobs_result_surface(_j, _s) == _s, "used again");
        surface_free(_s);
    });
    surface_free(_surf);
    // the same bits on every platform: the values every platform must give
    var _noise = buffer_create(64 * 64 * 4, buffer_fixed, 1), _v = 1;
    repeat (64 * 64 * 4) { _v = (_v * 171 + 11213) mod 53125; buffer_write(_noise, buffer_u8, _v mod 256); }
    var _print = function(_j) { jt_ok(jobs_get_text(_j) == want, $"{what}: {jobs_get_text(_j)}, expected {want}"); };
    jt_job(jobs_hash(jobs_image_blur(jobs_source(_noise), 64, 64, 4.5), JobsHash.XXH64), "blur hash", method({ what: "blur", want: "e34b3a38f4ddc3fe" }, _print));
    jt_job(jobs_hash(jobs_image_resize(jobs_source(_noise), 64, 64, 100, 41, JobsFilter.Lanczos), JobsHash.XXH64), "lanczos hash", method({ what: "lanczos", want: "2b9f03f859c23d41" }, _print));
    jt_job(jobs_hash(jobs_image_resize(jobs_source(_noise), 64, 64, 23, 150, JobsFilter.Linear), JobsHash.XXH64), "linear hash", method({ what: "linear", want: "fcbd3b583e77d92a" }, _print));
    buffer_delete(_noise);
    var _s = jobs_data_create(16);
    jt_code(jobs_image_blur(_s, 2, 2, -1), JobsError.InvalidArgument, "radius -1");
    jt_code(jobs_image_resize(_s, 2, 2, 0, 5, 1), JobsError.InvalidArgument, "new width 0");
    jt_code(jobs_image_color_matrix(_s, 2, 2, [1, 2]), JobsError.InvalidArgument, "a matrix of 2");
    jt_code(jobs_image_convert(_s, 2, 2, 50), JobsError.InvalidArgument, "operation 50");
    jt_code(jobs_image_encode_png(_s, 2, 2, 0), JobsError.InvalidArgument, "level 0");
    jt_job(jobs_image_blur(_s, 5, 5, 1), "wrong size", function(_j, _m) { jt_ok(_m != "", "says it: " + _m); }, JobsStatus.Failed);
    jobs_data_destroy(_s);
}

function jt_grids()
{
    // # = wall, 9 = mud. From 0, 0 around the walls to 6, 0: 10 steps
    var _rows = ["1#11111", "1#1#1#1", "1111191", "1####11", "1111111"], _cells = [];
    for (var _y = 0; _y < 5; _y++) for (var _x = 0; _x < 7; _x++) { var _c = string_char_at(_rows[_y], _x + 1); array_push(_cells, _c == "#" ? 0 : real(_c)); }
    var _d = jobs_data_from_array(_cells, buffer_u8);
    var _dist = jobs_grid_distance(_d, 7, 5, [6, 0], false, 0);
    jt_job(_dist, "distances", function(_j)
    {
        jt_ok(jobs_data_read(_j, 24, buffer_f32) == 0 && jobs_data_read(_j, 20, buffer_f32) == 1 && jobs_data_read(_j, 0, buffer_f32) == 10, $"counted by hand: {jobs_data_read(_j, 0, buffer_f32)}");
        jt_ok(jobs_data_read(_j, 4, buffer_f32) == -1 && jobs_get_value(_j, 1) >= 10 && jobs_get_value(_j, 0) == 27, $"walls are -1; {jobs_get_value(_j, 0)} cells");
        jt_ok(jobs_data_width(_j) == 7 && jobs_data_height(_j) == 5, "it knows its size");
    });
    jt_job(jobs_grid_flow(_dist, 0, 0), "flow", function(_j)
    {
        var _x = 0, _y = 0, _steps = 0;
        repeat (40)
        {
            var _k = jobs_data_read(_j, _y * 7 + _x, buffer_u8);
            if (_k > 7) break;
            _x += round(lengthdir_x(1, _k * 45));
            _y += round(lengthdir_y(1, _k * 45));
            _steps++;
        }
        jt_ok(_x == 6 && _y == 0 && _steps <= 10, $"following it leads to the goal: {_x}, {_y} after {_steps}");
    });
    jt_job(jobs_grid_path(_d, 7, 5, 0, 0, 6, 0, false), "path", function(_j)
    {
        var _r = jobs_result_array(_j, buffer_s32);
        jt_ok(jobs_get_value(_j, 0) == 11 && jobs_get_value(_j, 1) == 10 && array_length(_r) == 22 && _r[0] == 0 && _r[1] == 0 && _r[20] == 6 && _r[21] == 0, $"path {_r}");
    });
    jt_job(jobs_grid_path(_d, 7, 5, 0, 0, 1, 0, true), "path into a wall", function(_j) { jt_ok(jobs_get_value(_j, 0) == 0 && jobs_data_size(_j) == 0, "no way is no failure"); });
    jt_job(jobs_grid_distance_field(_d, 7, 5, 1), "distance field", function(_j)
    {
        jt_ok(jobs_data_read(_j, 4, buffer_f32) == 1 && jobs_data_read(_j, 0, buffer_f32) == -1, "inside negative");
        jt_near(jobs_data_read(_j, 28 * 4, buffer_f32), -sqrt(2), 0.0001, "diagonal");
    });
    jt_job(jobs_grid_distance(_d, 7, 5, [6, 0], true, 3), "distances with a limit", function(_j) { jt_ok(jobs_data_read(_j, 0, buffer_f32) == -1 && jobs_get_value(_j, 1) <= 3, "far cells are -1"); });
    jt_code(jobs_grid_distance(_d, 7, 5, [], false, 0), JobsError.InvalidArgument, "no goals");
    jt_code(jobs_grid_distance(_d, 7, 5, [1], false, 0), JobsError.InvalidArgument, "half a goal");
    jobs_data_destroy(_d);
    // as long as the way GameMaker's own path finder takes
    var _n = 60, _g = mp_grid_create(0, 0, _n, _n, 1, 1), _b = buffer_create(_n * _n, buffer_fixed, 1);
    for (var _y = 0; _y < _n; _y++) for (var _x = 0; _x < _n; _x++)
    {
        var _wall = irandom(3) == 0 && _x + _y > 0 && _x + _y < 2 * _n - 2;
        buffer_write(_b, buffer_u8, _wall ? 0 : 1);
        if (_wall) mp_grid_add_cell(_g, _x, _y);
    }
    var _p = path_add(), _way = mp_grid_path(_g, _p, 0.5, 0.5, _n - 0.5, _n - 0.5, false);
    jt_job(jobs_grid_path(jobs_source(_b), _n, _n, 0, 0, _n - 1, _n - 1, false), "a way through 3600 cells", method({ way: _way, theirs: path_get_length(_p) }, function(_j)
    {
        jt_ok((jobs_get_value(_j, 0) > 0) == bool(way) && (!way || abs(jobs_get_value(_j, 1) - theirs) < 1.5), $"cost {jobs_get_value(_j, 1)}, mp_grid_path {way} {theirs}");
    }));
    path_delete(_p);
    mp_grid_destroy(_g);
    buffer_delete(_b);
}

function jt_chains()
{
    // sort, keep the small ones, square them, add them up: four jobs, started at once
    var _a = array_create(1000);
    for (var _i = 0; _i < 1000; _i++) _a[_i] = (_i * 7) mod 1000;
    var _sorted = jobs_sort(jobs_source_array(_a, buffer_f32), buffer_f32, false);
    var _small = jobs_filter(_sorted, buffer_f32, JobsCompare.Less, 4, 0);
    jt_job(jobs_stats(jobs_math(_small, "v:f32", "v = v * v"), buffer_f32), "a chain of four", function(_j) { jt_ok(jobs_get_value(_j, JobsStat.Sum) == 14 && jobs_get_value(_j, JobsStat.Count) == 4, "0 + 1 + 4 + 9"); });
    // two jobs use one result
    jt_job(jobs_stats(_sorted, buffer_f32), "second use of a result", function(_j) { jt_ok(jobs_get_value(_j, JobsStat.Max) == 999, "999"); });
    // a failure goes down the chain
    var _bad = jobs_json_parse(jobs_source_text("{"));
    var _after = jobs_hash(_bad, JobsHash.MD5);
    jt_job(jobs_hash(_after, JobsHash.MD5), "after a failure", function(_j, _m) { jt_ok(jobs_get_error_code(_j) == JobsError.SourceFailed && _m != "", "SourceFailed: " + _m); }, JobsStatus.Failed);
    jt_job(_after, "the one between", undefined, JobsStatus.Failed);
    // groups
    var _g = [];
    for (var _i = 0; _i < 10; _i++) array_push(_g, jobs_hash(jobs_source_text(string(_i)), JobsHash.XXH64));
    jt_job(jobs_group(_g), "group", function(_j) { jt_ok(jobs_get_value(_j, 0) == 10 && jobs_get_value(_j, 1) == 0, "10 done"); });
    _g = [jobs_hash(jobs_source_text("x"), JobsHash.MD5), jobs_json_parse(jobs_source_text("["))];
    jt_job(jobs_group(_g), "group with a failure", function(_j) { jt_ok(jobs_get_value(_j, 0) == 1 && jobs_get_value(_j, 1) == 1, "1 and 1"); }, JobsStatus.Failed);
    jt_job(jobs_group([]), "empty group");
    // priority and hold
    jobs_hold(true);
    var _low = jobs_hash(jobs_source_text("a"), JobsHash.MD5), _high = jobs_hash(jobs_source_text("b"), JobsHash.MD5);
    jt_code(jobs_set_priority(_low, JobsPriority.Low), JobsError.Ok, "set_priority");
    jt_code(jobs_set_priority(_high, JobsPriority.High), JobsError.Ok, "set_priority");
    jt_code(jobs_set_priority(_high, 3), JobsError.InvalidArgument, "priority 3");
    jt_ok(jobs_get_status(_low) == JobsStatus.Waiting && jobs_get_error_code(_low) == JobsError.NotFinished && jobs_data_size(_low) == JobsError.NotFinished && jobs_result_buffer(_low) == -1
        && jobs_result_array(_low, buffer_u8) == undefined, "held jobs have no result");
    jobs_hold(false);
    jt_job(_low, "low");
    jt_job(_high, "high");
}

function jt_cancel()
{
    var _b = jt_random(1500000, true);
    jobs_hold(true);
    var _a = jobs_compress(jobs_source(_b), JobsCompression.Zlib, 9), _next = jobs_hash(_a, JobsHash.MD5), _free = jobs_hash(jobs_source_text("free"), JobsHash.MD5);
    jt_job(_a, "cancelled", function(_j, _m) { jt_ok(jobs_get_error_code(_j) == JobsError.Cancelled && jobs_data_size(_j) < 0, "Cancelled, no result"); }, JobsStatus.Cancelled);
    jt_job(_next, "needs the cancelled one", function(_j) { jt_ok(jobs_get_error_code(_j) == JobsError.SourceFailed, $"SourceFailed: {jobs_get_error_code(_j)}"); }, JobsStatus.Cancelled);
    jt_job(_free, "not cancelled", function(_j) { jt_ok(!jobs_cancel(_j), "too late to cancel"); });
    jt_ok(jobs_cancel(_a), "cancel");
    jobs_hold(false);
    // while it runs, probably
    var _c = jobs_compress(jobs_source(_b), JobsCompression.Zlib, 9);
    jt_job(_c, "cancelled while running", undefined, JobsStatus.Cancelled);
    jobs_cancel(_c);
    // destroyed: no callback at all
    global.jt_never = 0;
    var _d = jobs_compress(jobs_source(_b), JobsCompression.Zlib, 9, function() { global.jt_never++; });
    jt_code(jobs_destroy(_d), JobsError.Ok, "destroy");
    jt_ok(jobs_get_status(_d) == JobsStatus.None && jobs_is_finished(_d), "gone");
    buffer_delete(_b);
}

function jt_callbacks()
{
    jt_ok(global.jt_never == 0, "a destroyed job calls nobody");
    // arguments, the frame it comes in, and one more for a job that has finished
    global.jt_here = true;
    global.jt.pending++;
    var _job = jobs_hash(jobs_source_text("abc"), JobsHash.MD5, function(_j, _status, _message)
    {
        global.jt.pending--;
        jt_ok(!global.jt_here, "not while the function that started it runs");
        jt_ok(_status == JobsStatus.Done && _message == "" && jobs_get_text(_j) == "900150983cd24fb0d6963f7d28e17f72", "callback(job, status, message)");
        jobs_keep(_j);
        global.jt.pending++;
        jobs_on_finish(_j, function(_k) { global.jt.pending--; jt_ok(jobs_get_text(_k) != "", "on_finish of a finished job"); jobs_destroy(_k); });
        jt_job(jobs_hash(jobs_source_text("abc"), JobsHash.SHA1), "a job started in a callback");
    });
    jobs_wait(_job, -1); // finished, but the callback still comes later
    jt_ok(jobs_is_finished(_job), "finished");
    global.jt_here = false;
    // kept without a callback
    global.jt_kept = jobs_hash(jobs_source_text("kept"), JobsHash.MD5);
    jobs_keep(global.jt_kept);
}

function jt_waiting()
{
    // frames have passed since the last part
    jt_ok(jobs_get_status(global.jt_kept) == JobsStatus.Done && jobs_get_text(global.jt_kept) == md5_string_utf8("kept"), "kept jobs stay");
    jt_code(jobs_destroy(global.jt_kept), JobsError.Ok, "until they are destroyed");
    var _b = jt_random(600000, true), _job = jobs_compress(jobs_source(_b), JobsCompression.Gzip, 9);
    var _s = jobs_wait(_job, 0);
    jt_ok(_s != JobsStatus.None, $"wait 0 ms returns: {_s}");
    jt_ok(jobs_wait(_job, -1) == JobsStatus.Done && jobs_data_size(_job) > 0, "wait until it is done");
    jobs_destroy(_job);
    // a whole chain at once
    var _c = jobs_hash(jobs_decompress(jobs_compress(jobs_source(_b), JobsCompression.Zlib, 1), JobsCompression.Zlib, 0), JobsHash.MD5);
    jt_ok(jobs_wait(_c, 20000) == JobsStatus.Done && jobs_get_text(_c) == buffer_md5(_b, 0, 600000), "wait for a chain");
    jobs_destroy(_c);
    buffer_delete(_b);
    repeat (20) jobs_keep(jobs_hash(jobs_source_text("x"), JobsHash.MD5));
    jt_ok(jobs_wait_all(20000), "wait_all");
    jt_ok(jobs_cancel_all() == 0, "nothing left to cancel");
    jobs_hold(true);
    repeat (5) jobs_hash(jobs_source_text("x"), JobsHash.MD5);
    jt_ok(jobs_cancel_all() == 5, "cancel_all");
    jobs_hold(false);
    jobs_shutdown(); // forgets the kept ones
}

function jt_many()
{
    global.jt_count = 0;
    global.jt_sum = os_browser == browser_not_a_browser ? 2000 : 400;
    global.jt.pending++;
    repeat (global.jt_sum)
    {
        jobs_math(jobs_source_array([1, 2, 3], buffer_f32), "v:f32", "v = v * 2", undefined, function(_j, _status)
        {
            global.jt_count++;
            if (_status != JobsStatus.Done || jobs_data_read(_j, 8, buffer_f32) != 6) global.jt_count += 1000000;
            if (global.jt_count == global.jt_sum) global.jt.pending--;
        });
    }
}

function jt_slices()
{
    jt_ok(global.jt_count == global.jt_sum, $"{global.jt_count} of {global.jt_sum} answered once");
    jt_ok(jobs_set_workers(0) == 0, "set_workers(0)");
    var _i = jobs_get_info();
    jt_ok(_i.workers == 0 && _i.web_workers == 0, "no threads");
    var _b = jt_random(800000, true);
    jt_job(jobs_hash(jobs_decompress(jobs_compress(jobs_source(_b), JobsCompression.Zlib, 6), JobsCompression.Zlib, 0), JobsHash.MD5), "in slices", method({ want: buffer_md5(_b, 0, 800000), t: get_timer() }, function(_j)
    {
        jt_ok(jobs_get_text(_j) == want, "the same result without threads");
        jt_log($"  in slices: {(get_timer() - t) div 1000} ms, {jobs_get_work_time(_j)} ms of work for the hash");
    }));
    jt_job(jobs_sort(jobs_source(_b), buffer_u8, false), "sort in slices", function(_j) { jt_ok(jobs_data_read(_j, 0, buffer_u8) == 97, "sorted"); });
    jt_job(jobs_file_read("gmjobs_test.json"), "file without threads");
    buffer_delete(_b);
}

function jt_slices_end()
{
    jt_ok(jobs_set_workers(2) == 2, "set_workers(2)");
    jt_job(jobs_hash(jobs_source_text("abc"), JobsHash.MD5), "with two threads");
    var _n = jobs_set_workers(-1);
    jt_ok(_n >= 1, $"as many as fit: {_n}");
    jt_job(jobs_hash(jobs_source_text("abc"), JobsHash.MD5), "with all threads");
}

function jt_shutdown()
{
    var _b = jt_random(700000, true), _native = os_browser == browser_not_a_browser;
    if (_native)
    {
        file_delete("gmjobs_autotest_last.gz");
        // the save game is on its way when the game ends: it is finished, and what it needs too
        jobs_file_write("gmjobs_autotest_last.gz", jobs_compress(jobs_source(_b), JobsCompression.Gzip, 6));
    }
    repeat (30) jobs_compress(jobs_source(_b), JobsCompression.Gzip, 9, function() { jt_ok(false, "a callback after shutdown"); });
    var _t = get_timer();
    jobs_shutdown();
    jt_log($"  shutdown with 30 jobs waiting: {(get_timer() - _t) div 1000} ms");
    var _i = jobs_get_info();
    jt_ok(_i.jobs == 0 && _i.data_blocks == 0, "nothing is left");
    if (_native) jt_ok(file_exists("gmjobs_autotest_last.gz"), "the file was finished");
    jt_job(jobs_hash(jobs_source(_b), JobsHash.MD5), "works again after it", method({ want: buffer_md5(_b, 0, 700000) }, function(_j) { jt_ok(jobs_get_text(_j) == want, "and right"); }));
    buffer_delete(_b);
}
