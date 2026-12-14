// ##### extgen :: Auto-generated file do not edit!! #####

#include "GMJobsInternal_native.h"
#include "GMJobsInternal_exports.h"

using namespace gm_structs;
using namespace gm::wire::codec;

static gm::runtime::DispatchQueue __dispatch_queue;

// Internal function used for fetching dispatched function calls to GML
GMEXPORT double __EXT_NATIVE__GMJobs_invocation_handler(char* __ret_buffer, double __ret_buffer_length)
{
    gm::byteio::BufferWriter __bw{ __ret_buffer, static_cast<size_t>(__ret_buffer_length) };
    return __dispatch_queue.fetch(__bw);
}

static std::queue<gm::wire::GMBuffer> __buffer_queue;

// Internal function used for queueing buffers to native code
GMEXPORT double __EXT_NATIVE__GMJobs_queue_buffer(char* __arg_buffer, double __arg_buffer_length)
{
    gm::wire::GMBuffer __buff{__arg_buffer, static_cast<uint64_t>(__arg_buffer_length)};
    __buffer_queue.push(__buff);

    return 1.0;
}

GMEXPORT char* __EXT_NATIVE__jobs_get_version()
{
    static std::string __result;
    __result = jobs_get_version();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_is_ready()
{
    auto&& __result = jobs_is_ready();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_last_error_code()
{
    auto&& __result = jobs_last_error_code();
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__jobs_last_error()
{
    static std::string __result;
    __result = jobs_last_error();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_get_info(char* __ret_buffer, double __ret_buffer_length)
{
    auto&& __result = jobs_get_info();
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: optional<struct JobsInfo>
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__jobs_set_workers(double count)
{
    auto&& __result = jobs_set_workers(static_cast<std::int32_t>(count));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_set_frame_budget(double milliseconds)
{
    auto&& __result = jobs_set_frame_budget(static_cast<double>(milliseconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_shutdown()
{
    jobs_shutdown();
    return 0;
}

GMEXPORT double __EXT_NATIVE____jobs_frame()
{
    auto&& __result = __jobs_frame();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE____jobs_set_save_area(char* path)
{
    auto&& __result = __jobs_set_save_area(path);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_get_status(double job)
{
    auto&& __result = jobs_get_status(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_is_finished(double job)
{
    auto&& __result = jobs_is_finished(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_get_progress(double job)
{
    auto&& __result = jobs_get_progress(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_get_error_code(double job)
{
    auto&& __result = jobs_get_error_code(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__jobs_get_error(double job)
{
    static std::string __result;
    __result = jobs_get_error(static_cast<double>(job));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_get_value(double job, double index)
{
    auto&& __result = jobs_get_value(static_cast<double>(job), static_cast<std::int32_t>(index));
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__jobs_get_text(double job)
{
    static std::string __result;
    __result = jobs_get_text(static_cast<double>(job));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_get_time(double job)
{
    auto&& __result = jobs_get_time(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_get_work_time(double job)
{
    auto&& __result = jobs_get_work_time(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_cancel(double job)
{
    auto&& __result = jobs_cancel(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_cancel_all()
{
    auto&& __result = jobs_cancel_all();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_destroy(double job)
{
    auto&& __result = jobs_destroy(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_keep(double job)
{
    auto&& __result = jobs_keep(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_set_priority(double job, double priority)
{
    auto&& __result = jobs_set_priority(static_cast<double>(job), static_cast<std::int32_t>(priority));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_set_default_priority(double priority)
{
    auto&& __result = jobs_set_default_priority(static_cast<std::int32_t>(priority));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_add_dependency(double job, double needed)
{
    auto&& __result = jobs_add_dependency(static_cast<double>(job), static_cast<double>(needed));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_hold(double hold)
{
    auto&& __result = jobs_hold(static_cast<bool>(hold));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_wait(double job, double milliseconds)
{
    auto&& __result = jobs_wait(static_cast<double>(job), static_cast<std::int32_t>(milliseconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_wait_all(double milliseconds)
{
    auto&& __result = jobs_wait_all(static_cast<std::int32_t>(milliseconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_group(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: jobs, type: Float64[]
    std::vector<double> jobs = gm::wire::codec::readVector<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_group(jobs, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_on_finish(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: job, type: Float64
    double job = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: Function
    gm::wire::GMFunction callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);

    auto&& __result = jobs_on_finish(job, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_source(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: buffer, type: Buffer
    gm::wire::GMBuffer buffer = __buffer_queue.front();
    __buffer_queue.pop();

    // field: offset, type: optional<Float64>
    std::optional<double> offset = gm::wire::codec::readOptional<double>(__br);

    // field: size, type: optional<Float64>
    std::optional<double> size = gm::wire::codec::readOptional<double>(__br);

    auto&& __result = jobs_source(buffer, offset, size);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_source_text(char* text)
{
    auto&& __result = jobs_source_text(text);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_from_buffer(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: buffer, type: Buffer
    gm::wire::GMBuffer buffer = __buffer_queue.front();
    __buffer_queue.pop();

    // field: offset, type: optional<Float64>
    std::optional<double> offset = gm::wire::codec::readOptional<double>(__br);

    // field: size, type: optional<Float64>
    std::optional<double> size = gm::wire::codec::readOptional<double>(__br);

    auto&& __result = jobs_data_from_buffer(buffer, offset, size);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_create(double size)
{
    auto&& __result = jobs_data_create(static_cast<double>(size));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_write(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: data, type: Float64
    double data = gm::wire::codec::readValue<double>(__br);

    // field: data_offset, type: Float64
    double data_offset = gm::wire::codec::readValue<double>(__br);

    // field: buffer, type: Buffer
    gm::wire::GMBuffer buffer = __buffer_queue.front();
    __buffer_queue.pop();

    // field: offset, type: Float64
    double offset = gm::wire::codec::readValue<double>(__br);

    // field: size, type: Float64
    double size = gm::wire::codec::readValue<double>(__br);

    auto&& __result = jobs_data_write(data, data_offset, buffer, offset, size);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_destroy(double data)
{
    auto&& __result = jobs_data_destroy(static_cast<double>(data));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_take(double job)
{
    auto&& __result = jobs_data_take(static_cast<double>(job));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_size(double source)
{
    auto&& __result = jobs_data_size(static_cast<double>(source));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_width(double source)
{
    auto&& __result = jobs_data_width(static_cast<double>(source));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_height(double source)
{
    auto&& __result = jobs_data_height(static_cast<double>(source));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_to_buffer(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: source_offset, type: Float64
    double source_offset = gm::wire::codec::readValue<double>(__br);

    // field: size, type: Float64
    double size = gm::wire::codec::readValue<double>(__br);

    // field: buffer, type: Buffer
    gm::wire::GMBuffer buffer = __buffer_queue.front();
    __buffer_queue.pop();

    // field: offset, type: Float64
    double offset = gm::wire::codec::readValue<double>(__br);

    auto&& __result = jobs_data_to_buffer(source, source_offset, size, buffer, offset);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_data_read(double source, double offset, double type)
{
    auto&& __result = jobs_data_read(static_cast<double>(source), static_cast<double>(offset), static_cast<std::int32_t>(type));
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__jobs_data_read_text(double source, double offset, double size)
{
    static std::string __result;
    __result = jobs_data_read_text(static_cast<double>(source), static_cast<double>(offset), static_cast<double>(size));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_sort(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: type, type: Int32
    std::int32_t type = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: descending, type: Bool
    bool descending = gm::wire::codec::readValue<bool>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_sort(source, type, descending, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_sort_records(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: record_size, type: Int32
    std::int32_t record_size = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: key_type, type: Int32
    std::int32_t key_type = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: key_offset, type: Int32
    std::int32_t key_offset = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: descending, type: Bool
    bool descending = gm::wire::codec::readValue<bool>(__br);

    // field: indices, type: Bool
    bool indices = gm::wire::codec::readValue<bool>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_sort_records(source, record_size, key_type, key_offset, descending, indices, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_filter(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: type, type: Int32
    std::int32_t type = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: compare, type: Int32
    std::int32_t compare = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: a, type: Float64
    double a = gm::wire::codec::readValue<double>(__br);

    // field: b, type: Float64
    double b = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_filter(source, type, compare, a, b, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_filter_records(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: record_size, type: Int32
    std::int32_t record_size = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: key_type, type: Int32
    std::int32_t key_type = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: key_offset, type: Int32
    std::int32_t key_offset = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: compare, type: Int32
    std::int32_t compare = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: a, type: Float64
    double a = gm::wire::codec::readValue<double>(__br);

    // field: b, type: Float64
    double b = gm::wire::codec::readValue<double>(__br);

    // field: indices, type: Bool
    bool indices = gm::wire::codec::readValue<bool>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_filter_records(source, record_size, key_type, key_offset, compare, a, b, indices, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_math(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: layout, type: String
    std::string_view layout = gm::wire::codec::readValue<std::string_view>(__br);

    // field: program, type: String
    std::string_view program = gm::wire::codec::readValue<std::string_view>(__br);

    // field: parameters, type: optional<Float64[]>
    std::optional<std::vector<double>> parameters = gm::wire::codec::readOptional<std::vector<double>>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_math(source, layout, program, parameters, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_math_multi(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: sources, type: Float64[]
    std::vector<double> sources = gm::wire::codec::readVector<double>(__br);

    // field: layouts, type: String
    std::string_view layouts = gm::wire::codec::readValue<std::string_view>(__br);

    // field: program, type: String
    std::string_view program = gm::wire::codec::readValue<std::string_view>(__br);

    // field: result_layout, type: String
    std::string_view result_layout = gm::wire::codec::readValue<std::string_view>(__br);

    // field: parameters, type: optional<Float64[]>
    std::optional<std::vector<double>> parameters = gm::wire::codec::readOptional<std::vector<double>>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_math_multi(sources, layouts, program, result_layout, parameters, callback);
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__jobs_math_check(char* layouts, char* program, char* result_layout)
{
    static std::string __result;
    __result = jobs_math_check(layouts, program, result_layout);
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_stats(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: type, type: Int32
    std::int32_t type = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_stats(source, type, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_stats_records(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: record_size, type: Int32
    std::int32_t record_size = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: key_type, type: Int32
    std::int32_t key_type = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: key_offset, type: Int32
    std::int32_t key_offset = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_stats_records(source, record_size, key_type, key_offset, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_hash(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: algorithm, type: Int32
    std::int32_t algorithm = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_hash(source, algorithm, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_compress(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: format, type: Int32
    std::int32_t format = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: level, type: Int32
    std::int32_t level = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_compress(source, format, level, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_decompress(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: format, type: Int32
    std::int32_t format = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: max_size, type: Float64
    double max_size = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_decompress(source, format, max_size, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_file_read(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: path, type: String
    std::string_view path = gm::wire::codec::readValue<std::string_view>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_file_read(path, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_file_read_part(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: path, type: String
    std::string_view path = gm::wire::codec::readValue<std::string_view>(__br);

    // field: offset, type: Float64
    double offset = gm::wire::codec::readValue<double>(__br);

    // field: size, type: Float64
    double size = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_file_read_part(path, offset, size, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_file_write(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: path, type: String
    std::string_view path = gm::wire::codec::readValue<std::string_view>(__br);

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_file_write(path, source, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_file_append(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: path, type: String
    std::string_view path = gm::wire::codec::readValue<std::string_view>(__br);

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_file_append(path, source, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_json_parse(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_json_parse(source, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_json_type(double source, double value)
{
    auto&& __result = jobs_json_type(static_cast<double>(source), static_cast<double>(value));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_json_count(double source, double value)
{
    auto&& __result = jobs_json_count(static_cast<double>(source), static_cast<double>(value));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_json_find(double source, double value, char* path)
{
    auto&& __result = jobs_json_find(static_cast<double>(source), static_cast<double>(value), path);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_json_get(double source, double value, char* name)
{
    auto&& __result = jobs_json_get(static_cast<double>(source), static_cast<double>(value), name);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_json_at(double source, double value, double index)
{
    auto&& __result = jobs_json_at(static_cast<double>(source), static_cast<double>(value), static_cast<double>(index));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_json_next(double source, double value)
{
    auto&& __result = jobs_json_next(static_cast<double>(source), static_cast<double>(value));
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__jobs_json_name(double source, double value)
{
    static std::string __result;
    __result = jobs_json_name(static_cast<double>(source), static_cast<double>(value));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_json_real(double source, double value)
{
    auto&& __result = jobs_json_real(static_cast<double>(source), static_cast<double>(value));
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__jobs_json_string(double source, double value)
{
    static std::string __result;
    __result = jobs_json_string(static_cast<double>(source), static_cast<double>(value));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__jobs_image_resize(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: new_width, type: Int32
    std::int32_t new_width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: new_height, type: Int32
    std::int32_t new_height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: filter, type: Int32
    std::int32_t filter = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_image_resize(source, width, height, new_width, new_height, filter, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_image_blur(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: radius, type: Float64
    double radius = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_image_blur(source, width, height, radius, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_image_convert(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: operation, type: Int32
    std::int32_t operation = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_image_convert(source, width, height, operation, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_image_color_matrix(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: matrix, type: Float64[]
    std::vector<double> matrix = gm::wire::codec::readVector<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_image_color_matrix(source, width, height, matrix, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_image_encode_png(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: level, type: Int32
    std::int32_t level = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_image_encode_png(source, width, height, level, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_image_decode_png(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_image_decode_png(source, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_grid_distance(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: goals, type: Float64[]
    std::vector<double> goals = gm::wire::codec::readVector<double>(__br);

    // field: diagonal, type: Bool
    bool diagonal = gm::wire::codec::readValue<bool>(__br);

    // field: max_distance, type: Float64
    double max_distance = gm::wire::codec::readValue<double>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_grid_distance(source, width, height, goals, diagonal, max_distance, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_grid_flow(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_grid_flow(source, width, height, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_grid_path(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: x1, type: Int32
    std::int32_t x1 = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: y1, type: Int32
    std::int32_t y1 = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: x2, type: Int32
    std::int32_t x2 = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: y2, type: Int32
    std::int32_t y2 = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: diagonal, type: Bool
    bool diagonal = gm::wire::codec::readValue<bool>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_grid_path(source, width, height, x1, y1, x2, y2, diagonal, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__jobs_grid_distance_field(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: source, type: Float64
    double source = gm::wire::codec::readValue<double>(__br);

    // field: width, type: Int32
    std::int32_t width = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: height, type: Int32
    std::int32_t height = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: threshold, type: Int32
    std::int32_t threshold = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = jobs_grid_distance_field(source, width, height, threshold, callback);
    return static_cast<double>(__result);
}

