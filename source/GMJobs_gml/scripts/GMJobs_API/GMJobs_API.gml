// ##### extgen :: Auto-generated file do not edit!! #####

// #####################################################################
// # Macros
// #####################################################################

// #####################################################################
// # Enums
// #####################################################################

enum JobsError
{
    Ok = 0,
    InvalidHandle = -1,
    InvalidArgument = -2,
    OutOfMemory = -3,
    NotFinished = -4,
    NotSupported = -5,
    FileNotFound = -6,
    FileFailed = -7,
    BadData = -8,
    Cancelled = -9,
    SourceFailed = -10,
    TooLate = -11,
    BufferTooSmall = -12,
    Busy = -13,
    JobFailed = -14
}

enum JobsStatus
{
    None = 0,
    Waiting = 1,
    Queued = 2,
    Running = 3,
    Done = 4,
    Failed = 5,
    Cancelled = 6
}

enum JobsPriority
{
    Low = 0,
    Normal = 1,
    High = 2
}

enum JobsCompare
{
    Equal = 0,
    NotEqual = 1,
    Less = 2,
    LessEqual = 3,
    Greater = 4,
    GreaterEqual = 5,
    Between = 6,
    Outside = 7
}

enum JobsStat
{
    Count = 0,
    Sum = 1,
    Mean = 2,
    Min = 3,
    Max = 4,
    Variance = 5,
    IndexMin = 6,
    IndexMax = 7
}

enum JobsHash
{
    CRC32 = 0,
    MD5 = 1,
    SHA1 = 2,
    SHA256 = 3,
    XXH64 = 4
}

enum JobsCompression
{
    Zlib = 0,
    Gzip = 1,
    Deflate = 2,
    Automatic = 3
}

enum JobsFilter
{
    Nearest = 0,
    Linear = 1,
    Lanczos = 2
}

enum JobsImageOp
{
    SwapRedBlue = 0,
    Grayscale = 1,
    Invert = 2,
    Premultiply = 3,
    Unpremultiply = 4,
    FlipX = 5,
    FlipY = 6,
    Rotate90 = 7,
    Rotate180 = 8,
    Rotate270 = 9,
    ToGray8 = 10,
    ToAlpha8 = 11,
    FromGray8 = 12
}

enum JobsJson
{
    Null = 0,
    False = 1,
    True = 2,
    Number = 3,
    String = 4,
    Array = 5,
    Object = 6
}

// #####################################################################
// # Constructors
// #####################################################################

/**
 * @returns {Struct.JobsInfo}
 */
function JobsInfo() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 2294327213;

    self.workers = undefined;
    self.web_workers = undefined;
    self.cores = undefined;
    self.waiting = undefined;
    self.queued = undefined;
    self.running = undefined;
    self.jobs = undefined;
    self.finished = undefined;
    self.data_blocks = undefined;
    self.data_bytes = undefined;

}

// #####################################################################
// # Codecs
// #####################################################################

/**
 * @func __JobsInfo_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.JobsInfo} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __JobsInfo_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: workers, type: Float64
        if (!is_numeric(self.workers)) show_error($"{_where} :: self.workers expected number", true);
        buffer_write(_buffer, buffer_f64, self.workers);

        // field: web_workers, type: Float64
        if (!is_numeric(self.web_workers)) show_error($"{_where} :: self.web_workers expected number", true);
        buffer_write(_buffer, buffer_f64, self.web_workers);

        // field: cores, type: Float64
        if (!is_numeric(self.cores)) show_error($"{_where} :: self.cores expected number", true);
        buffer_write(_buffer, buffer_f64, self.cores);

        // field: waiting, type: Float64
        if (!is_numeric(self.waiting)) show_error($"{_where} :: self.waiting expected number", true);
        buffer_write(_buffer, buffer_f64, self.waiting);

        // field: queued, type: Float64
        if (!is_numeric(self.queued)) show_error($"{_where} :: self.queued expected number", true);
        buffer_write(_buffer, buffer_f64, self.queued);

        // field: running, type: Float64
        if (!is_numeric(self.running)) show_error($"{_where} :: self.running expected number", true);
        buffer_write(_buffer, buffer_f64, self.running);

        // field: jobs, type: Float64
        if (!is_numeric(self.jobs)) show_error($"{_where} :: self.jobs expected number", true);
        buffer_write(_buffer, buffer_f64, self.jobs);

        // field: finished, type: Float64
        if (!is_numeric(self.finished)) show_error($"{_where} :: self.finished expected number", true);
        buffer_write(_buffer, buffer_f64, self.finished);

        // field: data_blocks, type: Float64
        if (!is_numeric(self.data_blocks)) show_error($"{_where} :: self.data_blocks expected number", true);
        buffer_write(_buffer, buffer_f64, self.data_blocks);

        // field: data_bytes, type: Float64
        if (!is_numeric(self.data_bytes)) show_error($"{_where} :: self.data_bytes expected number", true);
        buffer_write(_buffer, buffer_f64, self.data_bytes);

    }
}

/**
 * @func __JobsInfo_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.JobsInfo}
 * @ignore
 */
function __JobsInfo_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new JobsInfo();
    with (_inst)
    {
        // field: workers, type: Float64
        self.workers = buffer_read(_buffer, buffer_f64);

        // field: web_workers, type: Float64
        self.web_workers = buffer_read(_buffer, buffer_f64);

        // field: cores, type: Float64
        self.cores = buffer_read(_buffer, buffer_f64);

        // field: waiting, type: Float64
        self.waiting = buffer_read(_buffer, buffer_f64);

        // field: queued, type: Float64
        self.queued = buffer_read(_buffer, buffer_f64);

        // field: running, type: Float64
        self.running = buffer_read(_buffer, buffer_f64);

        // field: jobs, type: Float64
        self.jobs = buffer_read(_buffer, buffer_f64);

        // field: finished, type: Float64
        self.finished = buffer_read(_buffer, buffer_f64);

        // field: data_blocks, type: Float64
        self.data_blocks = buffer_read(_buffer, buffer_f64);

        // field: data_bytes, type: Float64
        self.data_bytes = buffer_read(_buffer, buffer_f64);

    }

    return _inst;
}

// #####################################################################
// # Functions
// #####################################################################

// Skipping function jobs_get_version (no wrapper is required)


// Skipping function jobs_is_ready (no wrapper is required)


// Skipping function jobs_last_error_code (no wrapper is required)


// Skipping function jobs_last_error (no wrapper is required)


/**
 * @returns {Struct.JobsInfo}
 */
function jobs_get_info()
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __jobs_get_info(buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    if (buffer_read(__ret_buffer__, buffer_bool))
    {
        __result__ = __JobsInfo_decode(__ret_buffer__, buffer_tell(__ret_buffer__));
    }
    else
    {
        __result__ = undefined;
    }
    return __result__;
}

// Skipping function jobs_set_workers (no wrapper is required)


// Skipping function jobs_set_frame_budget (no wrapper is required)


// Skipping function jobs_shutdown (no wrapper is required)


// Skipping function __jobs_frame (no wrapper is required)


// Skipping function __jobs_set_save_area (no wrapper is required)


// Skipping function jobs_get_status (no wrapper is required)


// Skipping function jobs_is_finished (no wrapper is required)


// Skipping function jobs_get_progress (no wrapper is required)


// Skipping function jobs_get_error_code (no wrapper is required)


// Skipping function jobs_get_error (no wrapper is required)


// Skipping function jobs_get_value (no wrapper is required)


// Skipping function jobs_get_text (no wrapper is required)


// Skipping function jobs_get_time (no wrapper is required)


// Skipping function jobs_get_work_time (no wrapper is required)


// Skipping function jobs_cancel (no wrapper is required)


// Skipping function jobs_cancel_all (no wrapper is required)


// Skipping function jobs_destroy (no wrapper is required)


// Skipping function jobs_keep (no wrapper is required)


// Skipping function jobs_set_priority (no wrapper is required)


// Skipping function jobs_set_default_priority (no wrapper is required)


// Skipping function jobs_add_dependency (no wrapper is required)


// Skipping function jobs_hold (no wrapper is required)


// Skipping function jobs_wait (no wrapper is required)


// Skipping function jobs_wait_all (no wrapper is required)


/**
 * @param {Array[Real]} _jobs
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_group(_jobs, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _jobs, type: Float64[]
    if (!is_array(_jobs)) show_error($"{_GMFUNCTION_} :: _jobs expected array", true);
    var __length__ = array_length(_jobs);
    buffer_write(__args_buffer__, buffer_u32, __length__);
    for (var _i = 0; _i < __length__; ++_i)
    {
        if (!is_numeric(_jobs[_i])) show_error($"{_GMFUNCTION_} :: _jobs[_i] expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _jobs[_i]);
    }

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_group(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _job
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_on_finish(_job, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _job, type: Float64
    if (!is_numeric(_job)) show_error($"{_GMFUNCTION_} :: _job expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _job);

    // param: _callback, type: Function
    if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
    var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
    buffer_write(__args_buffer__, buffer_u64, _callback_handle);

    var __return_value__ = __jobs_on_finish(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {Real} _size
 * @returns {Real}
 */
function jobs_source(_buffer, _offset, _size)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _buffer, type: Buffer
    if (!buffer_exists(_buffer)) show_error($"{_GMFUNCTION_} :: _buffer expected Id.Buffer", true);
    __GMJobs_queue_buffer(buffer_get_address(_buffer), buffer_get_size(_buffer));

    // param: _offset, type: optional<Float64>
    if (is_undefined(_offset))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_numeric(_offset)) show_error($"{_GMFUNCTION_} :: _offset expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _offset);
    }

    // param: _size, type: optional<Float64>
    if (is_undefined(_size))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_numeric(_size)) show_error($"{_GMFUNCTION_} :: _size expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _size);
    }

    var __return_value__ = __jobs_source(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function jobs_source_text (no wrapper is required)


/**
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {Real} _size
 * @returns {Real}
 */
function jobs_data_from_buffer(_buffer, _offset, _size)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _buffer, type: Buffer
    if (!buffer_exists(_buffer)) show_error($"{_GMFUNCTION_} :: _buffer expected Id.Buffer", true);
    __GMJobs_queue_buffer(buffer_get_address(_buffer), buffer_get_size(_buffer));

    // param: _offset, type: optional<Float64>
    if (is_undefined(_offset))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_numeric(_offset)) show_error($"{_GMFUNCTION_} :: _offset expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _offset);
    }

    // param: _size, type: optional<Float64>
    if (is_undefined(_size))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_numeric(_size)) show_error($"{_GMFUNCTION_} :: _size expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _size);
    }

    var __return_value__ = __jobs_data_from_buffer(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function jobs_data_create (no wrapper is required)


/**
 * @param {Real} _data
 * @param {Real} _data_offset
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {Real} _size
 * @returns {Real}
 */
function jobs_data_write(_data, _data_offset, _buffer, _offset, _size)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _data, type: Float64
    if (!is_numeric(_data)) show_error($"{_GMFUNCTION_} :: _data expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _data);

    // param: _data_offset, type: Float64
    if (!is_numeric(_data_offset)) show_error($"{_GMFUNCTION_} :: _data_offset expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _data_offset);

    // param: _buffer, type: Buffer
    if (!buffer_exists(_buffer)) show_error($"{_GMFUNCTION_} :: _buffer expected Id.Buffer", true);
    __GMJobs_queue_buffer(buffer_get_address(_buffer), buffer_get_size(_buffer));

    // param: _offset, type: Float64
    if (!is_numeric(_offset)) show_error($"{_GMFUNCTION_} :: _offset expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _offset);

    // param: _size, type: Float64
    if (!is_numeric(_size)) show_error($"{_GMFUNCTION_} :: _size expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _size);

    var __return_value__ = __jobs_data_write(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function jobs_data_destroy (no wrapper is required)


// Skipping function jobs_data_take (no wrapper is required)


// Skipping function jobs_data_size (no wrapper is required)


// Skipping function jobs_data_width (no wrapper is required)


// Skipping function jobs_data_height (no wrapper is required)


/**
 * @param {Real} _source
 * @param {Real} _source_offset
 * @param {Real} _size
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Real}
 */
function jobs_data_to_buffer(_source, _source_offset, _size, _buffer, _offset)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _source_offset, type: Float64
    if (!is_numeric(_source_offset)) show_error($"{_GMFUNCTION_} :: _source_offset expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source_offset);

    // param: _size, type: Float64
    if (!is_numeric(_size)) show_error($"{_GMFUNCTION_} :: _size expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _size);

    // param: _buffer, type: Buffer
    if (!buffer_exists(_buffer)) show_error($"{_GMFUNCTION_} :: _buffer expected Id.Buffer", true);
    __GMJobs_queue_buffer(buffer_get_address(_buffer), buffer_get_size(_buffer));

    // param: _offset, type: Float64
    if (!is_numeric(_offset)) show_error($"{_GMFUNCTION_} :: _offset expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _offset);

    var __return_value__ = __jobs_data_to_buffer(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function jobs_data_read (no wrapper is required)


// Skipping function jobs_data_read_text (no wrapper is required)


/**
 * @param {Real} _source
 * @param {Real} _type
 * @param {Bool} _descending
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_sort(_source, _type, _descending, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _type, type: Int32
    if (!is_numeric(_type)) show_error($"{_GMFUNCTION_} :: _type expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _type);

    // param: _descending, type: Bool
    if (!is_bool(_descending)) show_error($"{_GMFUNCTION_} :: _descending expected bool", true);
    buffer_write(__args_buffer__, buffer_bool, _descending);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_sort(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _record_size
 * @param {Real} _key_type
 * @param {Real} _key_offset
 * @param {Bool} _descending
 * @param {Bool} _indices
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_sort_records(_source, _record_size, _key_type, _key_offset, _descending, _indices, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _record_size, type: Int32
    if (!is_numeric(_record_size)) show_error($"{_GMFUNCTION_} :: _record_size expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _record_size);

    // param: _key_type, type: Int32
    if (!is_numeric(_key_type)) show_error($"{_GMFUNCTION_} :: _key_type expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _key_type);

    // param: _key_offset, type: Int32
    if (!is_numeric(_key_offset)) show_error($"{_GMFUNCTION_} :: _key_offset expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _key_offset);

    // param: _descending, type: Bool
    if (!is_bool(_descending)) show_error($"{_GMFUNCTION_} :: _descending expected bool", true);
    buffer_write(__args_buffer__, buffer_bool, _descending);

    // param: _indices, type: Bool
    if (!is_bool(_indices)) show_error($"{_GMFUNCTION_} :: _indices expected bool", true);
    buffer_write(__args_buffer__, buffer_bool, _indices);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_sort_records(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _type
 * @param {Real} _compare
 * @param {Real} _a
 * @param {Real} _b
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_filter(_source, _type, _compare, _a, _b, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _type, type: Int32
    if (!is_numeric(_type)) show_error($"{_GMFUNCTION_} :: _type expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _type);

    // param: _compare, type: Int32
    if (!is_numeric(_compare)) show_error($"{_GMFUNCTION_} :: _compare expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _compare);

    // param: _a, type: Float64
    if (!is_numeric(_a)) show_error($"{_GMFUNCTION_} :: _a expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _a);

    // param: _b, type: Float64
    if (!is_numeric(_b)) show_error($"{_GMFUNCTION_} :: _b expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _b);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_filter(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _record_size
 * @param {Real} _key_type
 * @param {Real} _key_offset
 * @param {Real} _compare
 * @param {Real} _a
 * @param {Real} _b
 * @param {Bool} _indices
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_filter_records(_source, _record_size, _key_type, _key_offset, _compare, _a, _b, _indices, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _record_size, type: Int32
    if (!is_numeric(_record_size)) show_error($"{_GMFUNCTION_} :: _record_size expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _record_size);

    // param: _key_type, type: Int32
    if (!is_numeric(_key_type)) show_error($"{_GMFUNCTION_} :: _key_type expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _key_type);

    // param: _key_offset, type: Int32
    if (!is_numeric(_key_offset)) show_error($"{_GMFUNCTION_} :: _key_offset expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _key_offset);

    // param: _compare, type: Int32
    if (!is_numeric(_compare)) show_error($"{_GMFUNCTION_} :: _compare expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _compare);

    // param: _a, type: Float64
    if (!is_numeric(_a)) show_error($"{_GMFUNCTION_} :: _a expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _a);

    // param: _b, type: Float64
    if (!is_numeric(_b)) show_error($"{_GMFUNCTION_} :: _b expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _b);

    // param: _indices, type: Bool
    if (!is_bool(_indices)) show_error($"{_GMFUNCTION_} :: _indices expected bool", true);
    buffer_write(__args_buffer__, buffer_bool, _indices);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_filter_records(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {String} _layout
 * @param {String} _program
 * @param {Array[Real]} _parameters
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_math(_source, _layout, _program, _parameters, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _layout, type: String
    if (!is_string(_layout)) show_error($"{_GMFUNCTION_} :: _layout expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_layout));
    buffer_write(__args_buffer__, buffer_string, _layout);

    // param: _program, type: String
    if (!is_string(_program)) show_error($"{_GMFUNCTION_} :: _program expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_program));
    buffer_write(__args_buffer__, buffer_string, _program);

    // param: _parameters, type: optional<Float64[]>
    if (is_undefined(_parameters))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_array(_parameters)) show_error($"{_GMFUNCTION_} :: _parameters expected array", true);
        var __length__ = array_length(_parameters);
        buffer_write(__args_buffer__, buffer_u32, __length__);
        for (var _i = 0; _i < __length__; ++_i)
        {
            if (!is_numeric(_parameters[_i])) show_error($"{_GMFUNCTION_} :: _parameters[_i] expected number", true);
            buffer_write(__args_buffer__, buffer_f64, _parameters[_i]);
        }
    }

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_math(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Array[Real]} _sources
 * @param {String} _layouts
 * @param {String} _program
 * @param {String} _result_layout
 * @param {Array[Real]} _parameters
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_math_multi(_sources, _layouts, _program, _result_layout, _parameters, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _sources, type: Float64[]
    if (!is_array(_sources)) show_error($"{_GMFUNCTION_} :: _sources expected array", true);
    var __length__ = array_length(_sources);
    buffer_write(__args_buffer__, buffer_u32, __length__);
    for (var _i = 0; _i < __length__; ++_i)
    {
        if (!is_numeric(_sources[_i])) show_error($"{_GMFUNCTION_} :: _sources[_i] expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _sources[_i]);
    }

    // param: _layouts, type: String
    if (!is_string(_layouts)) show_error($"{_GMFUNCTION_} :: _layouts expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_layouts));
    buffer_write(__args_buffer__, buffer_string, _layouts);

    // param: _program, type: String
    if (!is_string(_program)) show_error($"{_GMFUNCTION_} :: _program expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_program));
    buffer_write(__args_buffer__, buffer_string, _program);

    // param: _result_layout, type: String
    if (!is_string(_result_layout)) show_error($"{_GMFUNCTION_} :: _result_layout expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_result_layout));
    buffer_write(__args_buffer__, buffer_string, _result_layout);

    // param: _parameters, type: optional<Float64[]>
    if (is_undefined(_parameters))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_array(_parameters)) show_error($"{_GMFUNCTION_} :: _parameters expected array", true);
        var __length__ = array_length(_parameters);
        buffer_write(__args_buffer__, buffer_u32, __length__);
        for (var _i = 0; _i < __length__; ++_i)
        {
            if (!is_numeric(_parameters[_i])) show_error($"{_GMFUNCTION_} :: _parameters[_i] expected number", true);
            buffer_write(__args_buffer__, buffer_f64, _parameters[_i]);
        }
    }

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_math_multi(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function jobs_math_check (no wrapper is required)


/**
 * @param {Real} _source
 * @param {Real} _type
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_stats(_source, _type, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _type, type: Int32
    if (!is_numeric(_type)) show_error($"{_GMFUNCTION_} :: _type expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _type);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_stats(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _record_size
 * @param {Real} _key_type
 * @param {Real} _key_offset
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_stats_records(_source, _record_size, _key_type, _key_offset, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _record_size, type: Int32
    if (!is_numeric(_record_size)) show_error($"{_GMFUNCTION_} :: _record_size expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _record_size);

    // param: _key_type, type: Int32
    if (!is_numeric(_key_type)) show_error($"{_GMFUNCTION_} :: _key_type expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _key_type);

    // param: _key_offset, type: Int32
    if (!is_numeric(_key_offset)) show_error($"{_GMFUNCTION_} :: _key_offset expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _key_offset);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_stats_records(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _algorithm
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_hash(_source, _algorithm, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _algorithm, type: Int32
    if (!is_numeric(_algorithm)) show_error($"{_GMFUNCTION_} :: _algorithm expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _algorithm);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_hash(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _format
 * @param {Real} _level
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_compress(_source, _format, _level, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _format, type: Int32
    if (!is_numeric(_format)) show_error($"{_GMFUNCTION_} :: _format expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _format);

    // param: _level, type: Int32
    if (!is_numeric(_level)) show_error($"{_GMFUNCTION_} :: _level expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _level);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_compress(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _format
 * @param {Real} _max_size
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_decompress(_source, _format, _max_size, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _format, type: Int32
    if (!is_numeric(_format)) show_error($"{_GMFUNCTION_} :: _format expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _format);

    // param: _max_size, type: Float64
    if (!is_numeric(_max_size)) show_error($"{_GMFUNCTION_} :: _max_size expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _max_size);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_decompress(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {String} _path
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_file_read(_path, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _path, type: String
    if (!is_string(_path)) show_error($"{_GMFUNCTION_} :: _path expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_path));
    buffer_write(__args_buffer__, buffer_string, _path);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_file_read(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {String} _path
 * @param {Real} _offset
 * @param {Real} _size
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_file_read_part(_path, _offset, _size, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _path, type: String
    if (!is_string(_path)) show_error($"{_GMFUNCTION_} :: _path expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_path));
    buffer_write(__args_buffer__, buffer_string, _path);

    // param: _offset, type: Float64
    if (!is_numeric(_offset)) show_error($"{_GMFUNCTION_} :: _offset expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _offset);

    // param: _size, type: Float64
    if (!is_numeric(_size)) show_error($"{_GMFUNCTION_} :: _size expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _size);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_file_read_part(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {String} _path
 * @param {Real} _source
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_file_write(_path, _source, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _path, type: String
    if (!is_string(_path)) show_error($"{_GMFUNCTION_} :: _path expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_path));
    buffer_write(__args_buffer__, buffer_string, _path);

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_file_write(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {String} _path
 * @param {Real} _source
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_file_append(_path, _source, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _path, type: String
    if (!is_string(_path)) show_error($"{_GMFUNCTION_} :: _path expected string", true);
    buffer_write(__args_buffer__, buffer_u32, string_byte_length(_path));
    buffer_write(__args_buffer__, buffer_string, _path);

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_file_append(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_json_parse(_source, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_json_parse(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function jobs_json_type (no wrapper is required)


// Skipping function jobs_json_count (no wrapper is required)


// Skipping function jobs_json_find (no wrapper is required)


// Skipping function jobs_json_get (no wrapper is required)


// Skipping function jobs_json_at (no wrapper is required)


// Skipping function jobs_json_next (no wrapper is required)


// Skipping function jobs_json_name (no wrapper is required)


// Skipping function jobs_json_real (no wrapper is required)


// Skipping function jobs_json_string (no wrapper is required)


/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Real} _new_width
 * @param {Real} _new_height
 * @param {Real} _filter
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_image_resize(_source, _width, _height, _new_width, _new_height, _filter, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _new_width, type: Int32
    if (!is_numeric(_new_width)) show_error($"{_GMFUNCTION_} :: _new_width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _new_width);

    // param: _new_height, type: Int32
    if (!is_numeric(_new_height)) show_error($"{_GMFUNCTION_} :: _new_height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _new_height);

    // param: _filter, type: Int32
    if (!is_numeric(_filter)) show_error($"{_GMFUNCTION_} :: _filter expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _filter);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_image_resize(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Real} _radius
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_image_blur(_source, _width, _height, _radius, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _radius, type: Float64
    if (!is_numeric(_radius)) show_error($"{_GMFUNCTION_} :: _radius expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _radius);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_image_blur(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Real} _operation
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_image_convert(_source, _width, _height, _operation, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _operation, type: Int32
    if (!is_numeric(_operation)) show_error($"{_GMFUNCTION_} :: _operation expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _operation);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_image_convert(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Array[Real]} _matrix
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_image_color_matrix(_source, _width, _height, _matrix, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _matrix, type: Float64[]
    if (!is_array(_matrix)) show_error($"{_GMFUNCTION_} :: _matrix expected array", true);
    var __length__ = array_length(_matrix);
    buffer_write(__args_buffer__, buffer_u32, __length__);
    for (var _i = 0; _i < __length__; ++_i)
    {
        if (!is_numeric(_matrix[_i])) show_error($"{_GMFUNCTION_} :: _matrix[_i] expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _matrix[_i]);
    }

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_image_color_matrix(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Real} _level
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_image_encode_png(_source, _width, _height, _level, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _level, type: Int32
    if (!is_numeric(_level)) show_error($"{_GMFUNCTION_} :: _level expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _level);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_image_encode_png(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_image_decode_png(_source, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_image_decode_png(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Array[Real]} _goals
 * @param {Bool} _diagonal
 * @param {Real} _max_distance
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_grid_distance(_source, _width, _height, _goals, _diagonal, _max_distance, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _goals, type: Float64[]
    if (!is_array(_goals)) show_error($"{_GMFUNCTION_} :: _goals expected array", true);
    var __length__ = array_length(_goals);
    buffer_write(__args_buffer__, buffer_u32, __length__);
    for (var _i = 0; _i < __length__; ++_i)
    {
        if (!is_numeric(_goals[_i])) show_error($"{_GMFUNCTION_} :: _goals[_i] expected number", true);
        buffer_write(__args_buffer__, buffer_f64, _goals[_i]);
    }

    // param: _diagonal, type: Bool
    if (!is_bool(_diagonal)) show_error($"{_GMFUNCTION_} :: _diagonal expected bool", true);
    buffer_write(__args_buffer__, buffer_bool, _diagonal);

    // param: _max_distance, type: Float64
    if (!is_numeric(_max_distance)) show_error($"{_GMFUNCTION_} :: _max_distance expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _max_distance);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_grid_distance(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_grid_flow(_source, _width, _height, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_grid_flow(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Real} _x1
 * @param {Real} _y1
 * @param {Real} _x2
 * @param {Real} _y2
 * @param {Bool} _diagonal
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_grid_path(_source, _width, _height, _x1, _y1, _x2, _y2, _diagonal, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _x1, type: Int32
    if (!is_numeric(_x1)) show_error($"{_GMFUNCTION_} :: _x1 expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _x1);

    // param: _y1, type: Int32
    if (!is_numeric(_y1)) show_error($"{_GMFUNCTION_} :: _y1 expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _y1);

    // param: _x2, type: Int32
    if (!is_numeric(_x2)) show_error($"{_GMFUNCTION_} :: _x2 expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _x2);

    // param: _y2, type: Int32
    if (!is_numeric(_y2)) show_error($"{_GMFUNCTION_} :: _y2 expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _y2);

    // param: _diagonal, type: Bool
    if (!is_bool(_diagonal)) show_error($"{_GMFUNCTION_} :: _diagonal expected bool", true);
    buffer_write(__args_buffer__, buffer_bool, _diagonal);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_grid_path(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Real} _source
 * @param {Real} _width
 * @param {Real} _height
 * @param {Real} _threshold
 * @param {Function} _callback
 * @returns {Real}
 */
function jobs_grid_distance_field(_source, _width, _height, _threshold, _callback)
{
    var __available__ = __GMJobs_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMJobs_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _source, type: Float64
    if (!is_numeric(_source)) show_error($"{_GMFUNCTION_} :: _source expected number", true);
    buffer_write(__args_buffer__, buffer_f64, _source);

    // param: _width, type: Int32
    if (!is_numeric(_width)) show_error($"{_GMFUNCTION_} :: _width expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _width);

    // param: _height, type: Int32
    if (!is_numeric(_height)) show_error($"{_GMFUNCTION_} :: _height expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _height);

    // param: _threshold, type: Int32
    if (!is_numeric(_threshold)) show_error($"{_GMFUNCTION_} :: _threshold expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _threshold);

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __jobs_grid_distance_field(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/// @ignore
function __GMJobs_get_decoders()
{
    static __decoders__ = [
        __JobsInfo_decode
    ];
    return __decoders__;
}
/// @ignore
function __GMJobs_get_dispatcher()
{
    static __dispatcher__ = new __GMNativeFunctionDispatcher(function(_buffer, _size) {
        // tools/patch_callbacks_web.py
        var _n = __GMJobs_invocation_handler(_buffer, _size);
        if (_n > 0 && os_browser != browser_not_a_browser)
        {
            var _b = __ext_core_get_async_buffer(); // writes "undefined" over the first byte
            buffer_set_used_size(_b, _n);
            buffer_poke(_b, 0, buffer_u8, EXT_CORE_GM_TYPE_ARRAY);
        }
        return _n;
    }, __GMJobs_get_decoders());
    return __dispatcher__;
}
/// @ignore
function __GMJobs_is_available()
{
    static __available__ = extension_exists("GMJobs");
    return __available__;
}
// #####################################################################
// # Exports
// #####################################################################

#export JobsError, JobsStatus, JobsPriority, JobsCompare, JobsStat, JobsHash, JobsCompression, JobsFilter, JobsImageOp, JobsJson, JobsInfo, jobs_get_info, jobs_group, jobs_on_finish, jobs_source, jobs_data_from_buffer, jobs_data_write, jobs_data_to_buffer, jobs_sort, jobs_sort_records, jobs_filter, jobs_filter_records, jobs_math, jobs_math_multi, jobs_stats, jobs_stats_records, jobs_hash, jobs_compress, jobs_decompress, jobs_file_read, jobs_file_read_part, jobs_file_write, jobs_file_append, jobs_json_parse, jobs_image_resize, jobs_image_blur, jobs_image_convert, jobs_image_color_matrix, jobs_image_encode_png, jobs_image_decode_png, jobs_grid_distance, jobs_grid_flow, jobs_grid_path, jobs_grid_distance_field
