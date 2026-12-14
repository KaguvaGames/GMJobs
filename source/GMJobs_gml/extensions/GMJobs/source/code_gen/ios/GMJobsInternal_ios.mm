// ##### extgen :: Auto-generated file do not edit!! #####

#import "GMJobsInternal_ios.h"
#import "native/GMJobsInternal_exports.h"
#import <objc/runtime.h>


extern "C" const char* extOptGetString(char* _ext, char* _opt);

// Adapter: matches const signature expected by the C++ API
static const char* ExtOptGetString(const char* ext, const char* opt)
{
    return extOptGetString(const_cast<char*>(ext), const_cast<char*>(opt));
}

static BOOL GMIsSubclassOf(Class cls, Class base)
{
    for (Class c = cls; c != Nil; c = class_getSuperclass(c)) {
        if (c == base) return YES;
    }
    return NO;
}

static void GMInjectSelectorsIntoSubclass(Class subclass, Class base)
{
    // Build set of methods already defined on subclass
    unsigned subCount = 0;
    Method *subList = class_copyMethodList(subclass, &subCount);

    CFMutableSetRef owned = CFSetCreateMutable(kCFAllocatorDefault, 0, NULL);
    for (unsigned i = 0; i < subCount; ++i) {
        CFSetAddValue(owned, method_getName(subList[i]));
    }

    // Walk base class methods
    unsigned baseCount = 0;
    Method *baseList = class_copyMethodList(base, &baseCount);

    for (unsigned i = 0; i < baseCount; ++i) {
        SEL sel = method_getName(baseList[i]);
        const char *name = sel_getName(sel);

        // Only inject extension selectors (methods prefixed with __EXT_NATIVE__)
        if (!name || strncmp(name, "__EXT_NATIVE__", 13) != 0) continue;

        // Add only if subclass doesn't already have it
        if (!CFSetContainsValue(owned, sel)) {
            IMP imp = method_getImplementation(baseList[i]);
            const char *types = method_getTypeEncoding(baseList[i]);
            if (class_addMethod(subclass, sel, imp, types)) {
                CFSetAddValue(owned, sel);
            }
        }
    }

    if (subList) free(subList);
    if (baseList) free(baseList);
    if (owned) CFRelease(owned);
}

@implementation GMJobsInternal

+ (void)load
{
    // Find all loaded classes
    int num = objc_getClassList(NULL, 0);
    if (num <= 0) return;

    Class *classes = (Class *)malloc(sizeof(Class) * (unsigned)num);
    num = objc_getClassList(classes, num);

    Class base = [GMJobsInternal class];

    for (int i = 0; i < num; ++i) {
        Class cls = classes[i];
        if (cls == base) continue;

        // We only care about direct or indirect subclasses
        if (GMIsSubclassOf(cls, base)) {
            GMInjectSelectorsIntoSubclass(cls, base);
        }
    }

    free(classes);

    gm::details::GMRTRunnerInterface ri{};
    ri.ExtOptGetString = &ExtOptGetString;
    GMExtensionInitialise(&ri, sizeof(ri));
}

- (char*)__EXT_NATIVE__jobs_get_version
{
    return __EXT_NATIVE__jobs_get_version();
}
- (double)__EXT_NATIVE__jobs_is_ready
{
    return __EXT_NATIVE__jobs_is_ready();
}
- (double)__EXT_NATIVE__jobs_last_error_code
{
    return __EXT_NATIVE__jobs_last_error_code();
}
- (char*)__EXT_NATIVE__jobs_last_error
{
    return __EXT_NATIVE__jobs_last_error();
}
- (double)__EXT_NATIVE__jobs_get_info:(char*)__ret_buffer arg1:(double)__ret_buffer_length
{
    return __EXT_NATIVE__jobs_get_info(__ret_buffer, __ret_buffer_length);
}
- (double)__EXT_NATIVE__jobs_set_workers:(double)count
{
    return __EXT_NATIVE__jobs_set_workers(count);
}
- (double)__EXT_NATIVE__jobs_set_frame_budget:(double)milliseconds
{
    return __EXT_NATIVE__jobs_set_frame_budget(milliseconds);
}
- (double)__EXT_NATIVE__jobs_shutdown
{
    return __EXT_NATIVE__jobs_shutdown();
}
- (double)__EXT_NATIVE____jobs_frame
{
    return __EXT_NATIVE____jobs_frame();
}
- (double)__EXT_NATIVE____jobs_set_save_area:(char*)path
{
    return __EXT_NATIVE____jobs_set_save_area(path);
}
- (double)__EXT_NATIVE__jobs_get_status:(double)job
{
    return __EXT_NATIVE__jobs_get_status(job);
}
- (double)__EXT_NATIVE__jobs_is_finished:(double)job
{
    return __EXT_NATIVE__jobs_is_finished(job);
}
- (double)__EXT_NATIVE__jobs_get_progress:(double)job
{
    return __EXT_NATIVE__jobs_get_progress(job);
}
- (double)__EXT_NATIVE__jobs_get_error_code:(double)job
{
    return __EXT_NATIVE__jobs_get_error_code(job);
}
- (char*)__EXT_NATIVE__jobs_get_error:(double)job
{
    return __EXT_NATIVE__jobs_get_error(job);
}
- (double)__EXT_NATIVE__jobs_get_value:(double)job arg1:(double)index
{
    return __EXT_NATIVE__jobs_get_value(job, index);
}
- (char*)__EXT_NATIVE__jobs_get_text:(double)job
{
    return __EXT_NATIVE__jobs_get_text(job);
}
- (double)__EXT_NATIVE__jobs_get_time:(double)job
{
    return __EXT_NATIVE__jobs_get_time(job);
}
- (double)__EXT_NATIVE__jobs_get_work_time:(double)job
{
    return __EXT_NATIVE__jobs_get_work_time(job);
}
- (double)__EXT_NATIVE__jobs_cancel:(double)job
{
    return __EXT_NATIVE__jobs_cancel(job);
}
- (double)__EXT_NATIVE__jobs_cancel_all
{
    return __EXT_NATIVE__jobs_cancel_all();
}
- (double)__EXT_NATIVE__jobs_destroy:(double)job
{
    return __EXT_NATIVE__jobs_destroy(job);
}
- (double)__EXT_NATIVE__jobs_keep:(double)job
{
    return __EXT_NATIVE__jobs_keep(job);
}
- (double)__EXT_NATIVE__jobs_set_priority:(double)job arg1:(double)priority
{
    return __EXT_NATIVE__jobs_set_priority(job, priority);
}
- (double)__EXT_NATIVE__jobs_set_default_priority:(double)priority
{
    return __EXT_NATIVE__jobs_set_default_priority(priority);
}
- (double)__EXT_NATIVE__jobs_add_dependency:(double)job arg1:(double)needed
{
    return __EXT_NATIVE__jobs_add_dependency(job, needed);
}
- (double)__EXT_NATIVE__jobs_hold:(double)hold
{
    return __EXT_NATIVE__jobs_hold(hold);
}
- (double)__EXT_NATIVE__jobs_wait:(double)job arg1:(double)milliseconds
{
    return __EXT_NATIVE__jobs_wait(job, milliseconds);
}
- (double)__EXT_NATIVE__jobs_wait_all:(double)milliseconds
{
    return __EXT_NATIVE__jobs_wait_all(milliseconds);
}
- (double)__EXT_NATIVE__jobs_group:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_group(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_on_finish:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_on_finish(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_source:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_source(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_source_text:(char*)text
{
    return __EXT_NATIVE__jobs_source_text(text);
}
- (double)__EXT_NATIVE__jobs_data_from_buffer:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_data_from_buffer(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_data_create:(double)size
{
    return __EXT_NATIVE__jobs_data_create(size);
}
- (double)__EXT_NATIVE__jobs_data_write:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_data_write(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_data_destroy:(double)data
{
    return __EXT_NATIVE__jobs_data_destroy(data);
}
- (double)__EXT_NATIVE__jobs_data_take:(double)job
{
    return __EXT_NATIVE__jobs_data_take(job);
}
- (double)__EXT_NATIVE__jobs_data_size:(double)source
{
    return __EXT_NATIVE__jobs_data_size(source);
}
- (double)__EXT_NATIVE__jobs_data_width:(double)source
{
    return __EXT_NATIVE__jobs_data_width(source);
}
- (double)__EXT_NATIVE__jobs_data_height:(double)source
{
    return __EXT_NATIVE__jobs_data_height(source);
}
- (double)__EXT_NATIVE__jobs_data_to_buffer:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_data_to_buffer(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_data_read:(double)source arg1:(double)offset arg2:(double)type
{
    return __EXT_NATIVE__jobs_data_read(source, offset, type);
}
- (char*)__EXT_NATIVE__jobs_data_read_text:(double)source arg1:(double)offset arg2:(double)size
{
    return __EXT_NATIVE__jobs_data_read_text(source, offset, size);
}
- (double)__EXT_NATIVE__jobs_sort:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_sort(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_sort_records:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_sort_records(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_filter:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_filter(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_filter_records:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_filter_records(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_math:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_math(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_math_multi:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_math_multi(__arg_buffer, __arg_buffer_length);
}
- (char*)__EXT_NATIVE__jobs_math_check:(char*)layouts arg1:(char*)program arg2:(char*)result_layout
{
    return __EXT_NATIVE__jobs_math_check(layouts, program, result_layout);
}
- (double)__EXT_NATIVE__jobs_stats:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_stats(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_stats_records:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_stats_records(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_hash:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_hash(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_compress:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_compress(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_decompress:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_decompress(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_file_read:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_file_read(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_file_read_part:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_file_read_part(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_file_write:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_file_write(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_file_append:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_file_append(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_json_parse:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_json_parse(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_json_type:(double)source arg1:(double)value
{
    return __EXT_NATIVE__jobs_json_type(source, value);
}
- (double)__EXT_NATIVE__jobs_json_count:(double)source arg1:(double)value
{
    return __EXT_NATIVE__jobs_json_count(source, value);
}
- (double)__EXT_NATIVE__jobs_json_find:(double)source arg1:(double)value arg2:(char*)path
{
    return __EXT_NATIVE__jobs_json_find(source, value, path);
}
- (double)__EXT_NATIVE__jobs_json_get:(double)source arg1:(double)value arg2:(char*)name
{
    return __EXT_NATIVE__jobs_json_get(source, value, name);
}
- (double)__EXT_NATIVE__jobs_json_at:(double)source arg1:(double)value arg2:(double)index
{
    return __EXT_NATIVE__jobs_json_at(source, value, index);
}
- (double)__EXT_NATIVE__jobs_json_next:(double)source arg1:(double)value
{
    return __EXT_NATIVE__jobs_json_next(source, value);
}
- (char*)__EXT_NATIVE__jobs_json_name:(double)source arg1:(double)value
{
    return __EXT_NATIVE__jobs_json_name(source, value);
}
- (double)__EXT_NATIVE__jobs_json_real:(double)source arg1:(double)value
{
    return __EXT_NATIVE__jobs_json_real(source, value);
}
- (char*)__EXT_NATIVE__jobs_json_string:(double)source arg1:(double)value
{
    return __EXT_NATIVE__jobs_json_string(source, value);
}
- (double)__EXT_NATIVE__jobs_image_resize:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_image_resize(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_image_blur:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_image_blur(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_image_convert:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_image_convert(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_image_color_matrix:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_image_color_matrix(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_image_encode_png:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_image_encode_png(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_image_decode_png:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_image_decode_png(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_grid_distance:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_grid_distance(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_grid_flow:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_grid_flow(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_grid_path:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_grid_path(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__jobs_grid_distance_field:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__jobs_grid_distance_field(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__GMJobs_invocation_handler:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__GMJobs_invocation_handler(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__GMJobs_queue_buffer:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__GMJobs_queue_buffer(__arg_buffer, __arg_buffer_length);
}
@end

