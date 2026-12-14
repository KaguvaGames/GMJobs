/**
 * @function_partial jobs_get_version
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_is_ready
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial jobs_last_error_code
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_last_error
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_get_info
 * @returns {Struct.JobsInfo}
 * @function_end
 */

/**
 * @function_partial jobs_set_workers
 * @param {Real} count
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_set_frame_budget
 * @param {Real} milliseconds
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_shutdown
 * @function_end
 */

/**
 * @function_partial __jobs_frame
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial __jobs_set_save_area
 * @param {String} path
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_get_status
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_is_finished
 * @param {Real} job
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial jobs_get_progress
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_get_error_code
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_get_error
 * @param {Real} job
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_get_value
 * @param {Real} job
 * @param {Real} index
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_get_text
 * @param {Real} job
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_get_time
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_get_work_time
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_cancel
 * @param {Real} job
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial jobs_cancel_all
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_destroy
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_keep
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_set_priority
 * @param {Real} job
 * @param {Real} priority
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_set_default_priority
 * @param {Real} priority
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_add_dependency
 * @param {Real} job
 * @param {Real} needed
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_hold
 * @param {Bool} hold
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_wait
 * @param {Real} job
 * @param {Real} milliseconds
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_wait_all
 * @param {Real} milliseconds
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial jobs_group
 * @param {Array[Real]} jobs
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_on_finish
 * @param {Real} job
 * @param {Function} callback
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_source
 * @param {Buffer} buffer
 * @param {Real} [offset]
 * @param {Real} [size]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_source_text
 * @param {String} text
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_from_buffer
 * @param {Buffer} buffer
 * @param {Real} [offset]
 * @param {Real} [size]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_create
 * @param {Real} size
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_write
 * @param {Real} data
 * @param {Real} data_offset
 * @param {Buffer} buffer
 * @param {Real} offset
 * @param {Real} size
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_destroy
 * @param {Real} data
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_take
 * @param {Real} job
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_size
 * @param {Real} source
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_width
 * @param {Real} source
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_height
 * @param {Real} source
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_to_buffer
 * @param {Real} source
 * @param {Real} source_offset
 * @param {Real} size
 * @param {Buffer} buffer
 * @param {Real} offset
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_read
 * @param {Real} source
 * @param {Real} offset
 * @param {Real} type
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_data_read_text
 * @param {Real} source
 * @param {Real} offset
 * @param {Real} size
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_sort
 * @param {Real} source
 * @param {Real} type
 * @param {Bool} descending
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_sort_records
 * @param {Real} source
 * @param {Real} record_size
 * @param {Real} key_type
 * @param {Real} key_offset
 * @param {Bool} descending
 * @param {Bool} indices
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_filter
 * @param {Real} source
 * @param {Real} type
 * @param {Real} compare
 * @param {Real} a
 * @param {Real} b
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_filter_records
 * @param {Real} source
 * @param {Real} record_size
 * @param {Real} key_type
 * @param {Real} key_offset
 * @param {Real} compare
 * @param {Real} a
 * @param {Real} b
 * @param {Bool} indices
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_math
 * @param {Real} source
 * @param {String} layout
 * @param {String} program
 * @param {Array[Real]} [parameters]
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_math_multi
 * @param {Array[Real]} sources
 * @param {String} layouts
 * @param {String} program
 * @param {String} result_layout
 * @param {Array[Real]} [parameters]
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_math_check
 * @param {String} layouts
 * @param {String} program
 * @param {String} result_layout
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_stats
 * @param {Real} source
 * @param {Real} type
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_stats_records
 * @param {Real} source
 * @param {Real} record_size
 * @param {Real} key_type
 * @param {Real} key_offset
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_hash
 * @param {Real} source
 * @param {Real} algorithm
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_compress
 * @param {Real} source
 * @param {Real} format
 * @param {Real} level
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_decompress
 * @param {Real} source
 * @param {Real} format
 * @param {Real} max_size
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_file_read
 * @param {String} path
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_file_read_part
 * @param {String} path
 * @param {Real} offset
 * @param {Real} size
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_file_write
 * @param {String} path
 * @param {Real} source
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_file_append
 * @param {String} path
 * @param {Real} source
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_parse
 * @param {Real} source
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_type
 * @param {Real} source
 * @param {Real} value
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_count
 * @param {Real} source
 * @param {Real} value
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_find
 * @param {Real} source
 * @param {Real} value
 * @param {String} path
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_get
 * @param {Real} source
 * @param {Real} value
 * @param {String} name
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_at
 * @param {Real} source
 * @param {Real} value
 * @param {Real} index
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_next
 * @param {Real} source
 * @param {Real} value
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_name
 * @param {Real} source
 * @param {Real} value
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_json_real
 * @param {Real} source
 * @param {Real} value
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_json_string
 * @param {Real} source
 * @param {Real} value
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial jobs_image_resize
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Real} new_width
 * @param {Real} new_height
 * @param {Real} filter
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_image_blur
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Real} radius
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_image_convert
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Real} operation
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_image_color_matrix
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Array[Real]} matrix
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_image_encode_png
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Real} level
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_image_decode_png
 * @param {Real} source
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_grid_distance
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Array[Real]} goals
 * @param {Bool} diagonal
 * @param {Real} max_distance
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_grid_flow
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_grid_path
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Real} x1
 * @param {Real} y1
 * @param {Real} x2
 * @param {Real} y2
 * @param {Bool} diagonal
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial jobs_grid_distance_field
 * @param {Real} source
 * @param {Real} width
 * @param {Real} height
 * @param {Real} threshold
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @struct_partial JobsInfo
 * @member {Real} workers
 * @member {Real} web_workers
 * @member {Real} cores
 * @member {Real} waiting
 * @member {Real} queued
 * @member {Real} running
 * @member {Real} jobs
 * @member {Real} finished
 * @member {Real} data_blocks
 * @member {Real} data_bytes
 * @struct_end
 */

/**
 * @enum_partial JobsError
 * @member Ok
 * @member InvalidHandle
 * @member InvalidArgument
 * @member OutOfMemory
 * @member NotFinished
 * @member NotSupported
 * @member FileNotFound
 * @member FileFailed
 * @member BadData
 * @member Cancelled
 * @member SourceFailed
 * @member TooLate
 * @member BufferTooSmall
 * @member Busy
 * @member JobFailed
 * @enum_end
 */

/**
 * @enum_partial JobsStatus
 * @member None
 * @member Waiting
 * @member Queued
 * @member Running
 * @member Done
 * @member Failed
 * @member Cancelled
 * @enum_end
 */

/**
 * @enum_partial JobsPriority
 * @member Low
 * @member Normal
 * @member High
 * @enum_end
 */

/**
 * @enum_partial JobsCompare
 * @member Equal
 * @member NotEqual
 * @member Less
 * @member LessEqual
 * @member Greater
 * @member GreaterEqual
 * @member Between
 * @member Outside
 * @enum_end
 */

/**
 * @enum_partial JobsStat
 * @member Count
 * @member Sum
 * @member Mean
 * @member Min
 * @member Max
 * @member Variance
 * @member IndexMin
 * @member IndexMax
 * @enum_end
 */

/**
 * @enum_partial JobsHash
 * @member CRC32
 * @member MD5
 * @member SHA1
 * @member SHA256
 * @member XXH64
 * @enum_end
 */

/**
 * @enum_partial JobsCompression
 * @member Zlib
 * @member Gzip
 * @member Deflate
 * @member Automatic
 * @enum_end
 */

/**
 * @enum_partial JobsFilter
 * @member Nearest
 * @member Linear
 * @member Lanczos
 * @enum_end
 */

/**
 * @enum_partial JobsImageOp
 * @member SwapRedBlue
 * @member Grayscale
 * @member Invert
 * @member Premultiply
 * @member Unpremultiply
 * @member FlipX
 * @member FlipY
 * @member Rotate90
 * @member Rotate180
 * @member Rotate270
 * @member ToGray8
 * @member ToAlpha8
 * @member FromGray8
 * @enum_end
 */

/**
 * @enum_partial JobsJson
 * @member Null
 * @member False
 * @member True
 * @member Number
 * @member String
 * @member Array
 * @member Object
 * @enum_end
 */

