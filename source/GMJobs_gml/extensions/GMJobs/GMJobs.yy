{
  "$GMExtension": "",
  "%Name": "GMJobs",
  "androidactivityinject": null,
  "androidclassname": "GMJobs",
  "androidcodeinjection": "",
  "androidinject": null,
  "androidmanifestinject": null,
  "androidPermissions": [],
  "androidProps": true,
  "androidsourcedir": "",
  "author": "",
  "classname": "GMJobs",
  "copyToTargets": -1,
  "description": "Native worker pool",
  "exportToGame": true,
  "extensionVersion": "1.0.0",
  "files": [
    {
      "$GMExtensionFile": "v1",
      "%Name": "",
      "constants": [],
      "copyToTargets": -1,
      "filename": "GMJobs.ext",
      "final": "jobs_shutdown",
      "functions": [
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_version",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_get_version",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_version",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_is_ready",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_is_ready",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_is_ready",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_last_error_code",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_last_error_code",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_last_error_code",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_last_error",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_last_error",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_last_error",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_get_info",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _ret_buffer\n@param {Real} _ret_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_get_info",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_get_info",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_set_workers",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} count\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_set_workers",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_set_workers",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_set_frame_budget",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} milliseconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_set_frame_budget",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_set_frame_budget",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_shutdown",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_shutdown",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_shutdown",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_frame",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE____jobs_frame",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__jobs_frame",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_set_save_area",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} path\n@returns {Real}",
          "externalName": "__EXT_NATIVE____jobs_set_save_area",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__jobs_set_save_area",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_status",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_get_status",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_status",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_is_finished",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_is_finished",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_is_finished",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_progress",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_get_progress",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_progress",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_error_code",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_get_error_code",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_error_code",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_error",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_get_error",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_error",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_value",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} job\n@param {Real} index\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_get_value",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_value",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_text",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_get_text",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_text",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_time",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_get_time",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_time",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_get_work_time",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_get_work_time",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_get_work_time",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_cancel",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_cancel",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_cancel",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_cancel_all",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_cancel_all",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_cancel_all",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_destroy",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_destroy",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_destroy",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_keep",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_keep",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_keep",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_set_priority",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} job\n@param {Real} priority\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_set_priority",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_set_priority",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_set_default_priority",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} priority\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_set_default_priority",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_set_default_priority",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_add_dependency",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} job\n@param {Real} needed\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_add_dependency",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_add_dependency",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_hold",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} hold\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_hold",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_hold",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_wait",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} job\n@param {Real} milliseconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_wait",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_wait",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_wait_all",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} milliseconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_wait_all",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_wait_all",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_group",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_group",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_group",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_on_finish",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_on_finish",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_on_finish",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_source",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_source",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_source",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_source_text",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} text\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_source_text",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_source_text",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_data_from_buffer",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_from_buffer",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_data_from_buffer",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_create",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} size\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_create",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_create",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_data_write",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_write",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_data_write",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_destroy",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} data\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_destroy",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_destroy",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_take",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} job\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_take",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_take",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_size",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} source\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_size",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_size",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_width",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} source\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_width",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_width",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_height",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} source\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_height",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_height",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_data_to_buffer",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_to_buffer",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_data_to_buffer",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_read",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} offset\n@param {Real} type\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_data_read",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_read",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_data_read_text",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} offset\n@param {Real} size\n@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_data_read_text",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_data_read_text",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_sort",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_sort",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_sort",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_sort_records",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_sort_records",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_sort_records",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_filter",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_filter",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_filter",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_filter_records",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_filter_records",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_filter_records",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_math",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_math",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_math",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_math_multi",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_math_multi",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_math_multi",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_math_check",
          "argCount": 3,
          "args": [
            1,
            1,
            1
          ],
          "documentation": "@param {String} layouts\n@param {String} program\n@param {String} result_layout\n@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_math_check",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_math_check",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_stats",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_stats",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_stats",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_stats_records",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_stats_records",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_stats_records",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_hash",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_hash",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_hash",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_compress",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_compress",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_compress",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_decompress",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_decompress",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_decompress",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_file_read",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_file_read",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_file_read",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_file_read_part",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_file_read_part",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_file_read_part",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_file_write",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_file_write",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_file_write",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_file_append",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_file_append",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_file_append",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_json_parse",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_parse",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_json_parse",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_type",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_type",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_type",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_count",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_count",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_count",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_find",
          "argCount": 3,
          "args": [
            2,
            2,
            1
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@param {String} path\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_find",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_find",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_get",
          "argCount": 3,
          "args": [
            2,
            2,
            1
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@param {String} name\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_get",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_get",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_at",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@param {Real} index\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_at",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_at",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_next",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_next",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_next",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_name",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_json_name",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_name",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_real",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_json_real",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_real",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "jobs_json_string",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} source\n@param {Real} value\n@returns {String}",
          "externalName": "__EXT_NATIVE__jobs_json_string",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "jobs_json_string",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_image_resize",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_image_resize",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_image_resize",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_image_blur",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_image_blur",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_image_blur",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_image_convert",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_image_convert",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_image_convert",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_image_color_matrix",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_image_color_matrix",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_image_color_matrix",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_image_encode_png",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_image_encode_png",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_image_encode_png",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_image_decode_png",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_image_decode_png",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_image_decode_png",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_grid_distance",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_grid_distance",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_grid_distance",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_grid_flow",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_grid_flow",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_grid_flow",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_grid_path",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_grid_path",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_grid_path",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__jobs_grid_distance_field",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__jobs_grid_distance_field",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__jobs_grid_distance_field",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__GMJobs_invocation_handler",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _buffer_ptr\n@param {Real} _buffer_size",
          "externalName": "__EXT_NATIVE__GMJobs_invocation_handler",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__GMJobs_invocation_handler",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__GMJobs_queue_buffer",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _buffer_ptr\n@param {Real} _buffer_size",
          "externalName": "__EXT_NATIVE__GMJobs_queue_buffer",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__GMJobs_queue_buffer",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        }
      ],
      "init": "",
      "kind": 4,
      "name": "",
      "origname": "",
      "ProxyFiles": [
        {
          "$GMProxyFile": "",
          "%Name": "GMJobs.js",
          "name": "GMJobs.js",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 5
        },
        {
          "$GMProxyFile": "",
          "%Name": "GMJobs.dll",
          "name": "GMJobs.dll",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 6
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMJobs.dylib",
          "name": "libGMJobs.dylib",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 1
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMJobs.so",
          "name": "libGMJobs.so",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 7
        }
      ],
      "resourceType": "GMExtensionFile",
      "resourceVersion": "2.0",
      "uncompress": false,
      "usesRunnerInterface": false
    }
  ],
  "gradleinject": null,
  "hasConvertedCodeInjection": true,
  "helpfile": "",
  "HTML5CodeInjection": "",
  "html5Props": false,
  "IncludedResources": [],
  "installdir": "",
  "iosCocoaPodDependencies": "",
  "iosCocoaPods": "",
  "ioscodeinjection": "",
  "iosdelegatename": "",
  "iosplistinject": "",
  "iosProps": true,
  "iosSystemFrameworkEntries": [],
  "iosThirdPartyFrameworkEntries": [
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "GMJobs.xcframework",
      "embed": 0,
      "name": "GMJobs.xcframework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    }
  ],
  "license": "Zlib",
  "maccompilerflags": "",
  "maclinkerflags": "-ObjC",
  "macsourcedir": "",
  "name": "GMJobs",
  "options": [],
  "optionsFile": "options.json",
  "packageId": "",
  "parent": {
    "name": "GMJobs",
    "path": "folders/GMJobs.yy"
  },
  "productId": "",
  "resourceType": "GMExtension",
  "resourceVersion": "2.0",
  "sourcedir": "",
  "supportedTargets": -1,
  "tvosclassname": null,
  "tvosCocoaPodDependencies": "",
  "tvosCocoaPods": "",
  "tvoscodeinjection": "",
  "tvosdelegatename": null,
  "tvosmaccompilerflags": "",
  "tvosmaclinkerflags": "",
  "tvosplistinject": null,
  "tvosProps": false,
  "tvosSystemFrameworkEntries": [],
  "tvosThirdPartyFrameworkEntries": []
}