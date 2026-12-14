package ${YYAndroidPackageName};
import static com.gamemaker.ExtensionCore.ExtBridge.GMJobsBridge.*;
import java.lang.String;
import java.nio.ByteBuffer;

public class GMJobsInternal extends RunnerSocial {
    public double __EXT_NATIVE__GMJobs_invocation_handler(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__GMJobs_invocation_handler(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__GMJobs_queue_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__GMJobs_queue_buffer(__arg_buffer, __arg_buffer_length);
    }
    public String __EXT_NATIVE__jobs_get_version()
    {
        return __EXT_JNI__jobs_get_version();
    }
    public double __EXT_NATIVE__jobs_is_ready()
    {
        return __EXT_JNI__jobs_is_ready();
    }
    public double __EXT_NATIVE__jobs_last_error_code()
    {
        return __EXT_JNI__jobs_last_error_code();
    }
    public String __EXT_NATIVE__jobs_last_error()
    {
        return __EXT_JNI__jobs_last_error();
    }
    public double __EXT_NATIVE__jobs_get_info(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__jobs_get_info(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__jobs_set_workers(double count)
    {
        return __EXT_JNI__jobs_set_workers(count);
    }
    public double __EXT_NATIVE__jobs_set_frame_budget(double milliseconds)
    {
        return __EXT_JNI__jobs_set_frame_budget(milliseconds);
    }
    public double __EXT_NATIVE__jobs_shutdown()
    {
        return __EXT_JNI__jobs_shutdown();
    }
    public double __EXT_NATIVE____jobs_frame()
    {
        return __EXT_JNI____jobs_frame();
    }
    public double __EXT_NATIVE____jobs_set_save_area(String path)
    {
        return __EXT_JNI____jobs_set_save_area(path);
    }
    public double __EXT_NATIVE__jobs_get_status(double job)
    {
        return __EXT_JNI__jobs_get_status(job);
    }
    public double __EXT_NATIVE__jobs_is_finished(double job)
    {
        return __EXT_JNI__jobs_is_finished(job);
    }
    public double __EXT_NATIVE__jobs_get_progress(double job)
    {
        return __EXT_JNI__jobs_get_progress(job);
    }
    public double __EXT_NATIVE__jobs_get_error_code(double job)
    {
        return __EXT_JNI__jobs_get_error_code(job);
    }
    public String __EXT_NATIVE__jobs_get_error(double job)
    {
        return __EXT_JNI__jobs_get_error(job);
    }
    public double __EXT_NATIVE__jobs_get_value(double job, double index)
    {
        return __EXT_JNI__jobs_get_value(job, index);
    }
    public String __EXT_NATIVE__jobs_get_text(double job)
    {
        return __EXT_JNI__jobs_get_text(job);
    }
    public double __EXT_NATIVE__jobs_get_time(double job)
    {
        return __EXT_JNI__jobs_get_time(job);
    }
    public double __EXT_NATIVE__jobs_get_work_time(double job)
    {
        return __EXT_JNI__jobs_get_work_time(job);
    }
    public double __EXT_NATIVE__jobs_cancel(double job)
    {
        return __EXT_JNI__jobs_cancel(job);
    }
    public double __EXT_NATIVE__jobs_cancel_all()
    {
        return __EXT_JNI__jobs_cancel_all();
    }
    public double __EXT_NATIVE__jobs_destroy(double job)
    {
        return __EXT_JNI__jobs_destroy(job);
    }
    public double __EXT_NATIVE__jobs_keep(double job)
    {
        return __EXT_JNI__jobs_keep(job);
    }
    public double __EXT_NATIVE__jobs_set_priority(double job, double priority)
    {
        return __EXT_JNI__jobs_set_priority(job, priority);
    }
    public double __EXT_NATIVE__jobs_set_default_priority(double priority)
    {
        return __EXT_JNI__jobs_set_default_priority(priority);
    }
    public double __EXT_NATIVE__jobs_add_dependency(double job, double needed)
    {
        return __EXT_JNI__jobs_add_dependency(job, needed);
    }
    public double __EXT_NATIVE__jobs_hold(double hold)
    {
        return __EXT_JNI__jobs_hold(hold);
    }
    public double __EXT_NATIVE__jobs_wait(double job, double milliseconds)
    {
        return __EXT_JNI__jobs_wait(job, milliseconds);
    }
    public double __EXT_NATIVE__jobs_wait_all(double milliseconds)
    {
        return __EXT_JNI__jobs_wait_all(milliseconds);
    }
    public double __EXT_NATIVE__jobs_group(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_group(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_on_finish(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_on_finish(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_source(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_source(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_source_text(String text)
    {
        return __EXT_JNI__jobs_source_text(text);
    }
    public double __EXT_NATIVE__jobs_data_from_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_data_from_buffer(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_data_create(double size)
    {
        return __EXT_JNI__jobs_data_create(size);
    }
    public double __EXT_NATIVE__jobs_data_write(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_data_write(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_data_destroy(double data)
    {
        return __EXT_JNI__jobs_data_destroy(data);
    }
    public double __EXT_NATIVE__jobs_data_take(double job)
    {
        return __EXT_JNI__jobs_data_take(job);
    }
    public double __EXT_NATIVE__jobs_data_size(double source)
    {
        return __EXT_JNI__jobs_data_size(source);
    }
    public double __EXT_NATIVE__jobs_data_width(double source)
    {
        return __EXT_JNI__jobs_data_width(source);
    }
    public double __EXT_NATIVE__jobs_data_height(double source)
    {
        return __EXT_JNI__jobs_data_height(source);
    }
    public double __EXT_NATIVE__jobs_data_to_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_data_to_buffer(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_data_read(double source, double offset, double type)
    {
        return __EXT_JNI__jobs_data_read(source, offset, type);
    }
    public String __EXT_NATIVE__jobs_data_read_text(double source, double offset, double size)
    {
        return __EXT_JNI__jobs_data_read_text(source, offset, size);
    }
    public double __EXT_NATIVE__jobs_sort(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_sort(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_sort_records(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_sort_records(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_filter(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_filter(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_filter_records(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_filter_records(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_math(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_math(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_math_multi(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_math_multi(__arg_buffer, __arg_buffer_length);
    }
    public String __EXT_NATIVE__jobs_math_check(String layouts, String program, String result_layout)
    {
        return __EXT_JNI__jobs_math_check(layouts, program, result_layout);
    }
    public double __EXT_NATIVE__jobs_stats(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_stats(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_stats_records(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_stats_records(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_hash(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_hash(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_compress(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_compress(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_decompress(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_decompress(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_file_read(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_file_read(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_file_read_part(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_file_read_part(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_file_write(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_file_write(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_file_append(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_file_append(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_json_parse(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_json_parse(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_json_type(double source, double value)
    {
        return __EXT_JNI__jobs_json_type(source, value);
    }
    public double __EXT_NATIVE__jobs_json_count(double source, double value)
    {
        return __EXT_JNI__jobs_json_count(source, value);
    }
    public double __EXT_NATIVE__jobs_json_find(double source, double value, String path)
    {
        return __EXT_JNI__jobs_json_find(source, value, path);
    }
    public double __EXT_NATIVE__jobs_json_get(double source, double value, String name)
    {
        return __EXT_JNI__jobs_json_get(source, value, name);
    }
    public double __EXT_NATIVE__jobs_json_at(double source, double value, double index)
    {
        return __EXT_JNI__jobs_json_at(source, value, index);
    }
    public double __EXT_NATIVE__jobs_json_next(double source, double value)
    {
        return __EXT_JNI__jobs_json_next(source, value);
    }
    public String __EXT_NATIVE__jobs_json_name(double source, double value)
    {
        return __EXT_JNI__jobs_json_name(source, value);
    }
    public double __EXT_NATIVE__jobs_json_real(double source, double value)
    {
        return __EXT_JNI__jobs_json_real(source, value);
    }
    public String __EXT_NATIVE__jobs_json_string(double source, double value)
    {
        return __EXT_JNI__jobs_json_string(source, value);
    }
    public double __EXT_NATIVE__jobs_image_resize(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_image_resize(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_image_blur(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_image_blur(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_image_convert(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_image_convert(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_image_color_matrix(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_image_color_matrix(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_image_encode_png(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_image_encode_png(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_image_decode_png(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_image_decode_png(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_grid_distance(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_grid_distance(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_grid_flow(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_grid_flow(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_grid_path(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_grid_path(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__jobs_grid_distance_field(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__jobs_grid_distance_field(__arg_buffer, __arg_buffer_length);
    }
}