// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include "core/GMExtUtils.h"

// Internal function used for fetching dispatched function calls to GML
GMEXPORT double __EXT_NATIVE__GMJobs_invocation_handler(char* __ret_buffer, double __ret_buffer_length);

// Internal function used for queueing buffers to native code
GMEXPORT double __EXT_NATIVE__GMJobs_queue_buffer(char* __arg_buffer, double __arg_buffer_length);

GMEXPORT char* __EXT_NATIVE__jobs_get_version();
GMEXPORT double __EXT_NATIVE__jobs_is_ready();
GMEXPORT double __EXT_NATIVE__jobs_last_error_code();
GMEXPORT char* __EXT_NATIVE__jobs_last_error();
GMEXPORT double __EXT_NATIVE__jobs_get_info(char* __ret_buffer, double __ret_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_set_workers(double count);
GMEXPORT double __EXT_NATIVE__jobs_set_frame_budget(double milliseconds);
GMEXPORT double __EXT_NATIVE__jobs_shutdown();
GMEXPORT double __EXT_NATIVE____jobs_frame();
GMEXPORT double __EXT_NATIVE____jobs_set_save_area(char* path);
GMEXPORT double __EXT_NATIVE__jobs_get_status(double job);
GMEXPORT double __EXT_NATIVE__jobs_is_finished(double job);
GMEXPORT double __EXT_NATIVE__jobs_get_progress(double job);
GMEXPORT double __EXT_NATIVE__jobs_get_error_code(double job);
GMEXPORT char* __EXT_NATIVE__jobs_get_error(double job);
GMEXPORT double __EXT_NATIVE__jobs_get_value(double job, double index);
GMEXPORT char* __EXT_NATIVE__jobs_get_text(double job);
GMEXPORT double __EXT_NATIVE__jobs_get_time(double job);
GMEXPORT double __EXT_NATIVE__jobs_get_work_time(double job);
GMEXPORT double __EXT_NATIVE__jobs_cancel(double job);
GMEXPORT double __EXT_NATIVE__jobs_cancel_all();
GMEXPORT double __EXT_NATIVE__jobs_destroy(double job);
GMEXPORT double __EXT_NATIVE__jobs_keep(double job);
GMEXPORT double __EXT_NATIVE__jobs_set_priority(double job, double priority);
GMEXPORT double __EXT_NATIVE__jobs_set_default_priority(double priority);
GMEXPORT double __EXT_NATIVE__jobs_add_dependency(double job, double needed);
GMEXPORT double __EXT_NATIVE__jobs_hold(double hold);
GMEXPORT double __EXT_NATIVE__jobs_wait(double job, double milliseconds);
GMEXPORT double __EXT_NATIVE__jobs_wait_all(double milliseconds);
GMEXPORT double __EXT_NATIVE__jobs_group(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_on_finish(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_source(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_source_text(char* text);
GMEXPORT double __EXT_NATIVE__jobs_data_from_buffer(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_data_create(double size);
GMEXPORT double __EXT_NATIVE__jobs_data_write(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_data_destroy(double data);
GMEXPORT double __EXT_NATIVE__jobs_data_take(double job);
GMEXPORT double __EXT_NATIVE__jobs_data_size(double source);
GMEXPORT double __EXT_NATIVE__jobs_data_width(double source);
GMEXPORT double __EXT_NATIVE__jobs_data_height(double source);
GMEXPORT double __EXT_NATIVE__jobs_data_to_buffer(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_data_read(double source, double offset, double type);
GMEXPORT char* __EXT_NATIVE__jobs_data_read_text(double source, double offset, double size);
GMEXPORT double __EXT_NATIVE__jobs_sort(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_sort_records(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_filter(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_filter_records(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_math(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_math_multi(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT char* __EXT_NATIVE__jobs_math_check(char* layouts, char* program, char* result_layout);
GMEXPORT double __EXT_NATIVE__jobs_stats(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_stats_records(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_hash(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_compress(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_decompress(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_file_read(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_file_read_part(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_file_write(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_file_append(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_json_parse(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_json_type(double source, double value);
GMEXPORT double __EXT_NATIVE__jobs_json_count(double source, double value);
GMEXPORT double __EXT_NATIVE__jobs_json_find(double source, double value, char* path);
GMEXPORT double __EXT_NATIVE__jobs_json_get(double source, double value, char* name);
GMEXPORT double __EXT_NATIVE__jobs_json_at(double source, double value, double index);
GMEXPORT double __EXT_NATIVE__jobs_json_next(double source, double value);
GMEXPORT char* __EXT_NATIVE__jobs_json_name(double source, double value);
GMEXPORT double __EXT_NATIVE__jobs_json_real(double source, double value);
GMEXPORT char* __EXT_NATIVE__jobs_json_string(double source, double value);
GMEXPORT double __EXT_NATIVE__jobs_image_resize(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_image_blur(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_image_convert(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_image_color_matrix(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_image_encode_png(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_image_decode_png(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_grid_distance(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_grid_flow(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_grid_path(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__jobs_grid_distance_field(char* __arg_buffer, double __arg_buffer_length);

