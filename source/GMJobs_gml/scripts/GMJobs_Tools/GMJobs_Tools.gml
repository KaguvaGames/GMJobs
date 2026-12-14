// GMJobs helpers written in GML. Part of the extension: copy this script with GMJobs_API and ExtensionCore_api.

// Runs the jobs' housekeeping every frame, also while the game is paused, from the moment the game starts
global.__jobs_ticker = time_source_create(time_source_global, 1, time_source_units_frames, function() { __jobs_frame(); }, [], -1);
time_source_start(global.__jobs_ticker);
if (os_type == os_android || os_type == os_ios || os_type == os_tvos) __jobs_set_save_area(game_save_id);

/// @func jobs_result_buffer(source, [type], [alignment])
/// @desc A new buffer with the bytes of a finished job's result, or of a data block. Delete it with buffer_delete.
/// @param {Real} source a finished job, or a block
/// @param {Constant.BufferType} [type] buffer_fixed if left out
/// @param {Real} [alignment] 1 if left out
/// @returns {Id.Buffer} -1 if the job failed or has not finished (jobs_last_error says which)
function jobs_result_buffer(_source, _type = buffer_fixed, _alignment = 1)
{
    var _size = jobs_data_size(_source);
    if (_size < 0) return -1;
    var _buffer = buffer_create(max(1, _size), _type, _alignment);
    if (_size > 0) jobs_data_to_buffer(_source, 0, _size, _buffer, 0);
    buffer_set_used_size(_buffer, _size); // the extension's writes don't move it
    return _buffer;
}

/// @func jobs_result_array(source, type, [first], [count])
/// @desc The numbers of a finished job's result, or of a data block, as an array.
/// @param {Real} source a finished job, or a block
/// @param {Constant.BufferDataType} type of the numbers: buffer_f32...
/// @param {Real} [first] index of the first number to read
/// @param {Real} [count] -1 = to the end
/// @returns {Array<Real>} undefined if the job failed or has not finished
function jobs_result_array(_source, _type, _first = 0, _count = -1)
{
    var _size = jobs_data_size(_source), _each = buffer_sizeof(_type);
    if (_size < 0) return undefined;
    var _n = _size div _each - _first;
    if (_count >= 0) _n = min(_n, _count);
    if (_n <= 0) return [];
    var _buffer = buffer_create(_n * _each, buffer_fixed, 1), _array = array_create(_n);
    jobs_data_to_buffer(_source, _first * _each, _n * _each, _buffer, 0);
    buffer_set_used_size(_buffer, _n * _each);
    for (var _i = 0; _i < _n; _i++) _array[_i] = buffer_read(_buffer, _type);
    buffer_delete(_buffer);
    return _array;
}

/// @func jobs_source_array(array, type)
/// @desc Like jobs_source, from an array of numbers.
/// @param {Array<Real>} array
/// @param {Constant.BufferDataType} type
/// @returns {Real} for one job
function jobs_source_array(_array, _type)
{
    var _buffer = __jobs_array_buffer(_array, _type), _source = jobs_source(_buffer, 0, array_length(_array) * buffer_sizeof(_type));
    buffer_delete(_buffer);
    return _source;
}

/// @func jobs_data_from_array(array, type)
/// @desc Like jobs_data_from_buffer, from an array of numbers.
/// @param {Array<Real>} array
/// @param {Constant.BufferDataType} type
/// @returns {Real} a block: free it with jobs_data_destroy
function jobs_data_from_array(_array, _type)
{
    var _buffer = __jobs_array_buffer(_array, _type), _data = jobs_data_from_buffer(_buffer, 0, array_length(_array) * buffer_sizeof(_type));
    buffer_delete(_buffer);
    return _data;
}

/// @ignore
function __jobs_array_buffer(_array, _type)
{
    var _n = array_length(_array), _buffer = buffer_create(max(1, _n * buffer_sizeof(_type)), buffer_fixed, 1);
    for (var _i = 0; _i < _n; _i++) buffer_write(_buffer, _type, _array[_i]);
    return _buffer;
}

/// @func jobs_source_surface(surface)
/// @desc Like jobs_source, with the pixels of a surface (RGBA). Reading a surface back is slow on every platform: once in a
///       while, not every frame.
/// @param {Id.Surface} surface
/// @returns {Real} for one job
function jobs_source_surface(_surface)
{
    var _buffer = buffer_create(surface_get_width(_surface) * surface_get_height(_surface) * 4, buffer_fixed, 1);
    buffer_get_surface(_buffer, _surface, 0);
    var _source = jobs_source(_buffer);
    buffer_delete(_buffer);
    return _source;
}

/// @func jobs_result_surface(source, [surface])
/// @desc Puts the image of a finished job, or of a block, on a surface.
/// @param {Real} source a finished image job (it knows its width and height), or a block from jobs_data_take
/// @param {Id.Surface} [surface] to use again if it has the same size; otherwise it is freed
/// @returns {Id.Surface} a new one if needed; -1 if there is no image
function jobs_result_surface(_source, _surface = -1)
{
    var _w = jobs_data_width(_source), _h = jobs_data_height(_source), _size = jobs_data_size(_source);
    if (_w <= 0 || _h <= 0 || _size != _w * _h * 4) return -1;
    if (surface_exists(_surface) && (surface_get_width(_surface) != _w || surface_get_height(_surface) != _h)) surface_free(_surface);
    if (!surface_exists(_surface)) _surface = surface_create(_w, _h);
    var _buffer = jobs_result_buffer(_source);
    buffer_set_surface(_buffer, _surface, 0);
    buffer_delete(_buffer);
    return _surface;
}

/// @func jobs_stats_read(job)
/// @desc The numbers of a finished jobs_stats in a struct.
/// @param {Real} job
/// @returns {Struct} count, sum, mean, minimum, maximum, variance, index_min, index_max. undefined if there is no result
function jobs_stats_read(_job)
{
    if (jobs_get_status(_job) != JobsStatus.Done) return undefined;
    return {
        count: jobs_get_value(_job, JobsStat.Count), sum: jobs_get_value(_job, JobsStat.Sum), mean: jobs_get_value(_job, JobsStat.Mean),
        minimum: jobs_get_value(_job, JobsStat.Min), maximum: jobs_get_value(_job, JobsStat.Max), variance: jobs_get_value(_job, JobsStat.Variance),
        index_min: jobs_get_value(_job, JobsStat.IndexMin), index_max: jobs_get_value(_job, JobsStat.IndexMax)
    };
}

/// @func jobs_json_to_struct(source, [value])
/// @desc Structs and arrays from a finished jobs_json_parse, like json_parse gives (null becomes undefined). This part runs on the game's thread: take
///       only the piece you need now, jobs_json_to_struct(job, jobs_json_find(job, 0, "levels[3]")).
/// @param {Real} source a finished jobs_json_parse, or a block from jobs_data_take
/// @param {Real} [value] number of the value, 0 = the whole document
/// @returns {Any} undefined if there is no such value
function jobs_json_to_struct(_source, _value = 0)
{
    if (jobs_json_type(_source, _value) < 0) return undefined;
    var _c = { buffer: jobs_result_buffer(_source), node: _value, strings: 0 };
    _c.strings = buffer_peek(_c.buffer, 8, buffer_u32);
    var _result = __jobs_json_value(_c);
    buffer_delete(_c.buffer);
    return _result;
}

/// @ignore
/// json_stringify writes what JSON has no numbers for as texts: @i64@1cbe991a14$i64$, @@infinity$$
function __jobs_json_marked(_text)
{
    switch (_text)
    {
        case "@@infinity$$": return infinity;
        case "@@-infinity$$": return -infinity;
        case "@@nan$$": return NaN;
    }
    if (string_copy(_text, 1, 5) != "@i64@" || string_copy(_text, string_length(_text) - 4, 5) != "$i64$") return _text;
    var _value = int64(0), _minus = string_char_at(_text, 6) == "-"; // browsers write a minus, the rest 16 digits
    for (var _i = _minus ? 7 : 6; _i <= string_length(_text) - 5; _i++)
    {
        var _digit = string_pos(string_lower(string_char_at(_text, _i)), "0123456789abcdef") - 1;
        if (_digit < 0) return _text;
        _value = (_value << 4) | _digit;
    }
    if (_minus) _value = -_value;
    return os_browser == browser_not_a_browser ? _value : real(_value); // like json_parse
}

/// @ignore
function __jobs_json_value(_c)
{
    // docs/JSON_FORMAT.md: 16 bytes per value after 16 bytes of header
    var _b = _c.buffer, _at = 16 + _c.node * 16;
    _c.node++;
    switch (buffer_peek(_b, _at, buffer_u32) mod 8)
    {
        case JobsJson.False: return false;
        case JobsJson.True: return true;
        case JobsJson.Number: return buffer_peek(_b, _at + 8, buffer_f64);
        case JobsJson.String:
            var _text = _c.strings + buffer_peek(_b, _at + 8, buffer_u32), _first = buffer_peek(_b, _text, buffer_u8);
            return _first == 64 ? __jobs_json_marked(buffer_peek(_b, _text, buffer_string)) : buffer_peek(_b, _text, buffer_string);
        case JobsJson.Array:
            var _n = buffer_peek(_b, _at + 8, buffer_u32), _array = array_create(_n);
            for (var _i = 0; _i < _n; _i++) _array[_i] = __jobs_json_value(_c);
            return _array;
        case JobsJson.Object:
            var _members = buffer_peek(_b, _at + 8, buffer_u32), _struct = {};
            repeat (_members)
            {
                var _name = buffer_peek(_b, _c.strings + buffer_peek(_b, 16 + _c.node * 16, buffer_u32) div 8, buffer_string);
                _struct[$ _name] = __jobs_json_value(_c);
            }
            return _struct;
    }
    return undefined; // null
}
