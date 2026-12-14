package com.gamemaker.ExtensionCore.ExtBridge;
import java.lang.String;
import java.nio.ByteBuffer;
import ${YYAndroidPackageName}.GMExtUtils;

public final class GMJobsBridge {
    static {
        // this is the extension lib name
        System.loadLibrary("GMJobs");
        nativeRegister();
    }
    // this registers the native functions on the C++ layer
    private static native void nativeRegister();

    public static String __EXT_JAVA__GetExtensionOption(String extName, String optName)
    {
        return GMExtUtils.GetExtensionOption(extName, optName);
    }

    public static native double __EXT_JNI__GMJobs_invocation_handler(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__GMJobs_queue_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native String __EXT_JNI__jobs_get_version();
    public static native double __EXT_JNI__jobs_is_ready();
    public static native double __EXT_JNI__jobs_last_error_code();
    public static native String __EXT_JNI__jobs_last_error();
    public static native double __EXT_JNI__jobs_get_info(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__jobs_set_workers(double count);
    public static native double __EXT_JNI__jobs_set_frame_budget(double milliseconds);
    public static native double __EXT_JNI__jobs_shutdown();
    public static native double __EXT_JNI____jobs_frame();
    public static native double __EXT_JNI____jobs_set_save_area(String path);
    public static native double __EXT_JNI__jobs_get_status(double job);
    public static native double __EXT_JNI__jobs_is_finished(double job);
    public static native double __EXT_JNI__jobs_get_progress(double job);
    public static native double __EXT_JNI__jobs_get_error_code(double job);
    public static native String __EXT_JNI__jobs_get_error(double job);
    public static native double __EXT_JNI__jobs_get_value(double job, double index);
    public static native String __EXT_JNI__jobs_get_text(double job);
    public static native double __EXT_JNI__jobs_get_time(double job);
    public static native double __EXT_JNI__jobs_get_work_time(double job);
    public static native double __EXT_JNI__jobs_cancel(double job);
    public static native double __EXT_JNI__jobs_cancel_all();
    public static native double __EXT_JNI__jobs_destroy(double job);
    public static native double __EXT_JNI__jobs_keep(double job);
    public static native double __EXT_JNI__jobs_set_priority(double job, double priority);
    public static native double __EXT_JNI__jobs_set_default_priority(double priority);
    public static native double __EXT_JNI__jobs_add_dependency(double job, double needed);
    public static native double __EXT_JNI__jobs_hold(double hold);
    public static native double __EXT_JNI__jobs_wait(double job, double milliseconds);
    public static native double __EXT_JNI__jobs_wait_all(double milliseconds);
    public static native double __EXT_JNI__jobs_group(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_on_finish(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_source(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_source_text(String text);
    public static native double __EXT_JNI__jobs_data_from_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_data_create(double size);
    public static native double __EXT_JNI__jobs_data_write(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_data_destroy(double data);
    public static native double __EXT_JNI__jobs_data_take(double job);
    public static native double __EXT_JNI__jobs_data_size(double source);
    public static native double __EXT_JNI__jobs_data_width(double source);
    public static native double __EXT_JNI__jobs_data_height(double source);
    public static native double __EXT_JNI__jobs_data_to_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_data_read(double source, double offset, double type);
    public static native String __EXT_JNI__jobs_data_read_text(double source, double offset, double size);
    public static native double __EXT_JNI__jobs_sort(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_sort_records(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_filter(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_filter_records(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_math(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_math_multi(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native String __EXT_JNI__jobs_math_check(String layouts, String program, String result_layout);
    public static native double __EXT_JNI__jobs_stats(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_stats_records(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_hash(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_compress(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_decompress(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_file_read(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_file_read_part(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_file_write(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_file_append(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_json_parse(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_json_type(double source, double value);
    public static native double __EXT_JNI__jobs_json_count(double source, double value);
    public static native double __EXT_JNI__jobs_json_find(double source, double value, String path);
    public static native double __EXT_JNI__jobs_json_get(double source, double value, String name);
    public static native double __EXT_JNI__jobs_json_at(double source, double value, double index);
    public static native double __EXT_JNI__jobs_json_next(double source, double value);
    public static native String __EXT_JNI__jobs_json_name(double source, double value);
    public static native double __EXT_JNI__jobs_json_real(double source, double value);
    public static native String __EXT_JNI__jobs_json_string(double source, double value);
    public static native double __EXT_JNI__jobs_image_resize(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_image_blur(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_image_convert(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_image_color_matrix(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_image_encode_png(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_image_decode_png(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_grid_distance(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_grid_flow(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_grid_path(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__jobs_grid_distance_field(ByteBuffer __arg_buffer, double __arg_buffer_length);
}