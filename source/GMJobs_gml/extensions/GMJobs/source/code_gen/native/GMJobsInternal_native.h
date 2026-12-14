// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include <cstdint>
#include <string_view>
#include <vector>
#include <array>
#include <optional>
#include "core/GMExtWire.h"

namespace gm_consts
{
}


namespace gm_enums
{
    enum class JobsError : std::int32_t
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
    };

    enum class JobsStatus : std::int32_t
    {
        None = 0,
        Waiting = 1,
        Queued = 2,
        Running = 3,
        Done = 4,
        Failed = 5,
        Cancelled = 6
    };

    enum class JobsPriority : std::int32_t
    {
        Low = 0,
        Normal = 1,
        High = 2
    };

    enum class JobsCompare : std::int32_t
    {
        Equal = 0,
        NotEqual = 1,
        Less = 2,
        LessEqual = 3,
        Greater = 4,
        GreaterEqual = 5,
        Between = 6,
        Outside = 7
    };

    enum class JobsStat : std::int32_t
    {
        Count = 0,
        Sum = 1,
        Mean = 2,
        Min = 3,
        Max = 4,
        Variance = 5,
        IndexMin = 6,
        IndexMax = 7
    };

    enum class JobsHash : std::int32_t
    {
        CRC32 = 0,
        MD5 = 1,
        SHA1 = 2,
        SHA256 = 3,
        XXH64 = 4
    };

    enum class JobsCompression : std::int32_t
    {
        Zlib = 0,
        Gzip = 1,
        Deflate = 2,
        Automatic = 3
    };

    enum class JobsFilter : std::int32_t
    {
        Nearest = 0,
        Linear = 1,
        Lanczos = 2
    };

    enum class JobsImageOp : std::int32_t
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
    };

    enum class JobsJson : std::int32_t
    {
        Null = 0,
        False = 1,
        True = 2,
        Number = 3,
        String = 4,
        Array = 5,
        Object = 6
    };

}


namespace gm_structs
{
    struct JobsInfo;

    struct JobsInfo
    {
        double workers;
        double web_workers;
        double cores;
        double waiting;
        double queued;
        double running;
        double jobs;
        double finished;
        double data_blocks;
        double data_bytes;
    };

}

namespace gm::wire::codec
{
    template<>
    inline void writeValue<gm_structs::JobsInfo>(gm::byteio::IByteWriter& _buf, const gm_structs::JobsInfo& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.workers);
        gm::wire::codec::writeValue(_buf, obj.web_workers);
        gm::wire::codec::writeValue(_buf, obj.cores);
        gm::wire::codec::writeValue(_buf, obj.waiting);
        gm::wire::codec::writeValue(_buf, obj.queued);
        gm::wire::codec::writeValue(_buf, obj.running);
        gm::wire::codec::writeValue(_buf, obj.jobs);
        gm::wire::codec::writeValue(_buf, obj.finished);
        gm::wire::codec::writeValue(_buf, obj.data_blocks);
        gm::wire::codec::writeValue(_buf, obj.data_bytes);
    }

    template<>
    inline gm_structs::JobsInfo readValue<gm_structs::JobsInfo>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::JobsInfo obj;
        obj.workers = gm::wire::codec::readValue<double>(_buf);
        obj.web_workers = gm::wire::codec::readValue<double>(_buf);
        obj.cores = gm::wire::codec::readValue<double>(_buf);
        obj.waiting = gm::wire::codec::readValue<double>(_buf);
        obj.queued = gm::wire::codec::readValue<double>(_buf);
        obj.running = gm::wire::codec::readValue<double>(_buf);
        obj.jobs = gm::wire::codec::readValue<double>(_buf);
        obj.finished = gm::wire::codec::readValue<double>(_buf);
        obj.data_blocks = gm::wire::codec::readValue<double>(_buf);
        obj.data_bytes = gm::wire::codec::readValue<double>(_buf);
        return obj;
    }

}

namespace gm::wire::details
{
    template<>
    struct gm_struct_traits<gm_structs::JobsInfo>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 0;
    };

}

std::string jobs_get_version();
bool jobs_is_ready();
std::int32_t jobs_last_error_code();
std::string jobs_last_error();
std::optional<gm_structs::JobsInfo> jobs_get_info();
std::int32_t jobs_set_workers(std::int32_t count);
std::int32_t jobs_set_frame_budget(double milliseconds);
void jobs_shutdown();
std::int32_t __jobs_frame();
std::int32_t __jobs_set_save_area(std::string_view path);
std::int32_t jobs_get_status(double job);
bool jobs_is_finished(double job);
double jobs_get_progress(double job);
std::int32_t jobs_get_error_code(double job);
std::string jobs_get_error(double job);
double jobs_get_value(double job, std::int32_t index);
std::string jobs_get_text(double job);
double jobs_get_time(double job);
double jobs_get_work_time(double job);
bool jobs_cancel(double job);
std::int32_t jobs_cancel_all();
std::int32_t jobs_destroy(double job);
std::int32_t jobs_keep(double job);
std::int32_t jobs_set_priority(double job, std::int32_t priority);
std::int32_t jobs_set_default_priority(std::int32_t priority);
std::int32_t jobs_add_dependency(double job, double needed);
std::int32_t jobs_hold(bool hold);
std::int32_t jobs_wait(double job, std::int32_t milliseconds);
bool jobs_wait_all(std::int32_t milliseconds);
double jobs_group(const std::vector<double>& jobs, const std::optional<gm::wire::GMFunction>& callback);
std::int32_t jobs_on_finish(double job, const gm::wire::GMFunction& callback);
double jobs_source(gm::wire::GMBuffer buffer, std::optional<double> offset, std::optional<double> size);
double jobs_source_text(std::string_view text);
double jobs_data_from_buffer(gm::wire::GMBuffer buffer, std::optional<double> offset, std::optional<double> size);
double jobs_data_create(double size);
std::int32_t jobs_data_write(double data, double data_offset, gm::wire::GMBuffer buffer, double offset, double size);
std::int32_t jobs_data_destroy(double data);
double jobs_data_take(double job);
double jobs_data_size(double source);
std::int32_t jobs_data_width(double source);
std::int32_t jobs_data_height(double source);
double jobs_data_to_buffer(double source, double source_offset, double size, gm::wire::GMBuffer buffer, double offset);
double jobs_data_read(double source, double offset, std::int32_t type);
std::string jobs_data_read_text(double source, double offset, double size);
double jobs_sort(double source, std::int32_t type, bool descending, const std::optional<gm::wire::GMFunction>& callback);
double jobs_sort_records(double source, std::int32_t record_size, std::int32_t key_type, std::int32_t key_offset, bool descending, bool indices, const std::optional<gm::wire::GMFunction>& callback);
double jobs_filter(double source, std::int32_t type, std::int32_t compare, double a, double b, const std::optional<gm::wire::GMFunction>& callback);
double jobs_filter_records(double source, std::int32_t record_size, std::int32_t key_type, std::int32_t key_offset, std::int32_t compare, double a, double b, bool indices, const std::optional<gm::wire::GMFunction>& callback);
double jobs_math(double source, std::string_view layout, std::string_view program, const std::optional<std::vector<double>>& parameters, const std::optional<gm::wire::GMFunction>& callback);
double jobs_math_multi(const std::vector<double>& sources, std::string_view layouts, std::string_view program, std::string_view result_layout, const std::optional<std::vector<double>>& parameters, const std::optional<gm::wire::GMFunction>& callback);
std::string jobs_math_check(std::string_view layouts, std::string_view program, std::string_view result_layout);
double jobs_stats(double source, std::int32_t type, const std::optional<gm::wire::GMFunction>& callback);
double jobs_stats_records(double source, std::int32_t record_size, std::int32_t key_type, std::int32_t key_offset, const std::optional<gm::wire::GMFunction>& callback);
double jobs_hash(double source, std::int32_t algorithm, const std::optional<gm::wire::GMFunction>& callback);
double jobs_compress(double source, std::int32_t format, std::int32_t level, const std::optional<gm::wire::GMFunction>& callback);
double jobs_decompress(double source, std::int32_t format, double max_size, const std::optional<gm::wire::GMFunction>& callback);
double jobs_file_read(std::string_view path, const std::optional<gm::wire::GMFunction>& callback);
double jobs_file_read_part(std::string_view path, double offset, double size, const std::optional<gm::wire::GMFunction>& callback);
double jobs_file_write(std::string_view path, double source, const std::optional<gm::wire::GMFunction>& callback);
double jobs_file_append(std::string_view path, double source, const std::optional<gm::wire::GMFunction>& callback);
double jobs_json_parse(double source, const std::optional<gm::wire::GMFunction>& callback);
std::int32_t jobs_json_type(double source, double value);
double jobs_json_count(double source, double value);
double jobs_json_find(double source, double value, std::string_view path);
double jobs_json_get(double source, double value, std::string_view name);
double jobs_json_at(double source, double value, double index);
double jobs_json_next(double source, double value);
std::string jobs_json_name(double source, double value);
double jobs_json_real(double source, double value);
std::string jobs_json_string(double source, double value);
double jobs_image_resize(double source, std::int32_t width, std::int32_t height, std::int32_t new_width, std::int32_t new_height, std::int32_t filter, const std::optional<gm::wire::GMFunction>& callback);
double jobs_image_blur(double source, std::int32_t width, std::int32_t height, double radius, const std::optional<gm::wire::GMFunction>& callback);
double jobs_image_convert(double source, std::int32_t width, std::int32_t height, std::int32_t operation, const std::optional<gm::wire::GMFunction>& callback);
double jobs_image_color_matrix(double source, std::int32_t width, std::int32_t height, const std::vector<double>& matrix, const std::optional<gm::wire::GMFunction>& callback);
double jobs_image_encode_png(double source, std::int32_t width, std::int32_t height, std::int32_t level, const std::optional<gm::wire::GMFunction>& callback);
double jobs_image_decode_png(double source, const std::optional<gm::wire::GMFunction>& callback);
double jobs_grid_distance(double source, std::int32_t width, std::int32_t height, const std::vector<double>& goals, bool diagonal, double max_distance, const std::optional<gm::wire::GMFunction>& callback);
double jobs_grid_flow(double source, std::int32_t width, std::int32_t height, const std::optional<gm::wire::GMFunction>& callback);
double jobs_grid_path(double source, std::int32_t width, std::int32_t height, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, bool diagonal, const std::optional<gm::wire::GMFunction>& callback);
double jobs_grid_distance_field(double source, std::int32_t width, std::int32_t height, std::int32_t threshold, const std::optional<gm::wire::GMFunction>& callback);
