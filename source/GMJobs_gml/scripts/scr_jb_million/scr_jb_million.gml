// A million: one jobs_math formula moves a million points along the lines of a strange attractor, and writes their colours. Its result has the
// layout of a vertex buffer, so it goes to the graphics card as it is. No GML loop touches a point.

function DemoMillion() constructor
{
    title = "";
    help = "";
    film = false;
    auto = false;
    var _phone = os_type == os_android || os_type == os_ios, _web = os_browser != browser_not_a_browser;
    count = _web ? 150000 : (_phone ? 250000 : 1000000);
    wide = _phone || _web ? DEMO_W : 1920;
    tall = _phone || _web ? DEMO_H : 1080;
    float = surface_format_is_supported(surface_rgba16float); // light that can pile up beyond white
    light = (float ? 0.115 : 0.045) * sqrt(1000000 / count) * (wide / 1920);
    vertex_format_begin();
    vertex_format_add_position_3d();
    vertex_format_add_colour();
    format = vertex_format_end();
    points = -1;
    job = 0;
    ms = 0;
    age = 0;       // seconds of this shape
    time = 0;
    turn = 0;
    tilt = 16;
    waited = 0;
    drag = undefined;
    surfaces = array_create(5, -1);

    // name, size, middle, speed, seconds, the formula of the speed at X, Y, Z, colours of slow and fast points
    kinds = [
        ["Aizawa", 1.55, [0, 0, 0.35], 1.1, 3.2, "u = (Z - 0.7) * X - 3.5 * Y; v = 3.5 * X + (Z - 0.7) * Y; w = 0.6 + 0.95 * Z - Z * Z * Z / 3 - (X * X + Y * Y) * (1 + 0.25 * Z) + 0.1 * Z * X * X * X", [0.25, 0.35, 1.3], [1.4, 0.45, 0.35]],
        ["Halvorsen", 9.5, [-3, -3, -3], 0.3, 3.6, "u = -1.89 * X - 4 * Y - 4 * Z - Y * Y; v = -1.89 * Y - 4 * Z - 4 * X - Z * Z; w = -1.89 * Z - 4 * X - 4 * Y - X * X", [0.1, 0.6, 1.1], [1.5, 0.7, 0.2]],
        ["Thomas", 4.2, [0, 0, 0], 3.2, 4.4, "u = sin(Y) - 0.19 * X; v = sin(Z) - 0.19 * Y; w = sin(X) - 0.19 * Z", [0.5, 0.12, 1.2], [1.2, 0.8, 0.9]],
        ["Lorenz", 26, [0, 0, 25], 0.26, 4.4, "u = 10 * (Y - X); v = X * (28 - Z) - Y; w = X * Y - 2.6667 * Z", [0.05, 0.75, 0.8], [1.5, 0.35, 0.6]]];
    kind = 0;

    static program = function(_formula)
    {
        return "X = x * p1 + p2; Y = y * p1 + p3; Z = z * p1 + p4;" + _formula + ";"
            + " l = sqrt(u * u + v * v + w * w) * p5 / p1; k = p5 / p1 * min(1, 3 / max(l, 0.000001)) * p0;"
            + " a = x + u * k; b = y + v * k; c = z + w * k;"
            + " ok = a * a + b * b + c * c < 5; q = random(6.2832, 1); r = 0.4 * sqrt(random(1, 2)); h = random(2, 3) - 1;"
            + " x = ok ? a : cos(q) * r; y = ok ? b : sin(q) * r; z = ok ? c : h * 0.4;"
            + " f = min(1, l * 0.5); R = p7 + (p10 - p7) * f; G = p8 + (p11 - p8) * f; B = p9 + (p12 - p9) * f;"
            + " paint = $FF000000 + floor(min(255, B * p6)) * 65536 + floor(min(255, G * p6)) * 256 + floor(min(255, R * p6))";
    };
    // a full ball to begin with
    var _b = buffer_create(count * 16, buffer_fixed, 4);
    buffer_fill(_b, 0, buffer_u32, 0, count * 16);
    var _empty = jobs_data_from_buffer(_b);
    buffer_delete(_b);
    var _start = jobs_math(_empty, "x:f32 y:f32 z:f32 paint:u32", "q = random(6.2832, 1); h = random(2, 2) - 1; r = power(random(1, 3), 0.3333); s = sqrt(1 - h * h) * r; x = cos(q) * s; y = sin(q) * s; z = h * r; paint = $FF000000");
    jobs_keep(_start);
    jobs_data_destroy(_empty);
    state = _start;

    static next = function() { kind = (kind + 1) mod array_length(kinds); age = 0; };

    static begin_step = function(_dt)
    {
        var _k = kinds[kind], _c = _k[6], _f = _k[7];
        return jobs_math(state, "x:f32 y:f32 z:f32 paint:u32", program(_k[5]), [_dt, _k[1], _k[2][0], _k[2][1], _k[2][2], _k[3] * min(1, 0.25 + age), 255 * light, _c[0], _c[1], _c[2], _f[0], _f[1], _f[2]]);
    };

    /// Takes a finished step: its result is the vertex buffer, and the start of the next step
    static take = function()
    {
        if (jobs_get_status(job) != JobsStatus.Done) show_debug_message("JB: a million: " + jobs_get_error(job));
        else
        {
            ms = lerp(ms, jobs_get_time(job), ms == 0 ? 1 : 0.1);
            var _b = jobs_result_buffer(job);
            if (points != -1) vertex_delete_buffer(points);
            points = vertex_create_buffer_from_buffer(_b, format);
            buffer_delete(_b);
            jobs_destroy(state);
            state = job;
            job = 0;
            return;
        }
        jobs_destroy(job);
        job = 0;
    };

    static step = function()
    {
        var _dt = film ? 1 / 60 : min(delta_time / 1000000, 0.05);
        time += _dt;
        waited += _dt;
        age += _dt;
        if (drag == undefined) turn += _dt * 24;
        if (!film)
        {
            var _x = device_mouse_x_to_gui(0), _y = device_mouse_y_to_gui(0);
            if (mouse_check_button_pressed(mb_left) && _y > 44) drag = [_x, _y];
            if (!mouse_check_button(mb_left)) drag = undefined;
            if (drag != undefined) { turn += (_x - drag[0]) * 0.3; tilt = clamp(tilt + (_y - drag[1]) * 0.3, -80, 80); drag = [_x, _y]; }
            if (keyboard_check_pressed(vk_space)) next();
        }
        if (age > (film ? kinds[kind][4] : 12)) next();
        if (job != 0)
        {
            if (film) jobs_wait(job, 5000);
            if (!jobs_is_finished(job)) return;
            take();
        }
        job = begin_step(film ? 1 / 60 : min(waited, 0.03));
        jobs_keep(job);
        waited = 0;
    };

    static canvas = function(_i, _w, _h, _format)
    {
        if (!surface_exists(surfaces[_i])) surfaces[_i] = surface_create(_w, _h, _format);
        return surfaces[_i];
    };

    static draw = function()
    {
        var _kind = float ? surface_rgba16float : surface_rgba8unorm, _qw = wide div 4, _qh = tall div 4;
        var _world = matrix_get(matrix_world), _view = matrix_get(matrix_view), _projection = matrix_get(matrix_projection);
        var _depth = surface_get_depth_disable();
        surface_depth_disable(true);
        surface_set_target(canvas(0, wide, tall, _kind));
        draw_clear_alpha(c_black, 1);
        if (points != -1)
        {
            var _far = 2.75 + 0.3 * dsin(time * 21);
            var _up = os_type == os_windows && os_browser == browser_not_a_browser ? 1 : -1; // Direct3D and OpenGL draw surfaces the other way round
            matrix_set(matrix_view, matrix_build_lookat(lengthdir_x(_far, turn) * dcos(tilt), lengthdir_y(_far, turn) * dcos(tilt), dsin(tilt) * _far, 0, 0, 0, 0, 0, 1));
            matrix_set(matrix_projection, matrix_build_projection_perspective_fov(_up * 44, _up * wide / tall, 0.1, 20));
            gpu_set_blendmode_ext(bm_one, bm_one);
            vertex_submit(points, pr_pointlist, -1);
            gpu_set_blendmode(bm_normal);
        }
        surface_reset_target();
        gpu_set_texfilter(true);
        gpu_set_blendenable(false);
        surface_set_target(canvas(4, wide div 2, tall div 2, _kind)); // half the size first, so that the blur sees every point
        draw_surface_stretched(surfaces[0], 0, 0, wide div 2, tall div 2);
        surface_reset_target();
        for (var _i = 0; _i < 2; _i++)
        {
            surface_set_target(canvas(1 + _i, _qw, _qh, _kind));
            shader_set(shd_jb_blur);
            shader_set_uniform_f(shader_get_uniform(shd_jb_blur, "u_step"), _i ? 0 : 1 / _qw, _i ? 1 / _qh : 0);
            draw_surface_stretched(surfaces[_i ? 1 : 4], 0, 0, _qw, _qh);
            shader_reset();
            surface_reset_target();
        }
        surface_set_target(canvas(3, wide, tall, surface_rgba8unorm));
        shader_set(shd_jb_light);
        texture_set_stage(shader_get_sampler_index(shd_jb_light, "u_glow"), surface_get_texture(surfaces[2]));
        shader_set_uniform_f(shader_get_uniform(shd_jb_light, "u_power"), float ? 1.0 : 1.7);
        draw_surface(surfaces[0], 0, 0);
        shader_reset();
        surface_reset_target();
        gpu_set_blendenable(true);
        surface_depth_disable(_depth);
        matrix_set(matrix_world, _world);
        matrix_set(matrix_view, _view);
        matrix_set(matrix_projection, _projection);
        gpu_set_blendenable(false);
        draw_surface_stretched(surfaces[3], 0, 44, DEMO_W, DEMO_H - 44);
        gpu_set_blendenable(true);
        gpu_set_texfilter(false);
        demo_text(24, 56, $"{string_replace_all(string_format(count, 7, 0), " ", "")} points, moved and coloured in {string_format(ms, 1, 1)} ms on {jobs_get_info().workers} threads, {fps} fps", c_white);
        demo_text(24, DEMO_H - 34, $"{kinds[kind][0]}'s attractor.   Drag: turn   Space: the next shape", #9fb3c8);
    };

    static clean = function()
    {
        if (job != 0) { jobs_wait(job, 2000); jobs_destroy(job); }
        jobs_destroy(state);
        if (points != -1) vertex_delete_buffer(points);
        vertex_format_delete(format);
        for (var _i = 0; _i < 5; _i++) if (surface_exists(surfaces[_i])) surface_free(surfaces[_i]);
    };
}
