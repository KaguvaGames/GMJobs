// The demo's pages. Each one is a short, separate example of one way to use jobs.

#macro DEMO_W 1280
#macro DEMO_H 720
#macro DEMO_AUTOTEST false // tools/windows/jb_apk.ps1 -Autotest turns it on: Android has no environment variables

function demo_text(_x, _y, _text, _color = c_white, _scale = 1)
{
    // letters drawn larger or smaller need the filter, or some of their lines come out double
    var _filter = gpu_get_texfilter();
    if (_scale != 1) gpu_set_texfilter(true);
    draw_text_transformed_color(_x, _y, _text, _scale, _scale, 0, _color, _color, _color, _color, 1);
    gpu_set_texfilter(_filter);
}

// ---------------------------------------------------------------------------------------------------------------------
// 1. A crowd follows the mouse around walls. One distance grid leads all of them, however many there are: it is made again
//    in the background whenever the goal changes cells, and nobody waits for it.
// ---------------------------------------------------------------------------------------------------------------------
function DemoCrowd() constructor
{
    title = "One map of directions for 800 walkers";
    help = "Move the mouse: they find the way around the walls. Click: put or remove a wall";
    cell = 16;
    w = DEMO_W div cell;
    h = (DEMO_H - 112) div cell;
    top = 112;
    walls = buffer_create(w * h, buffer_fixed, 1);
    buffer_fill(walls, 0, buffer_u8, 1, w * h);
    blocks = [];       // the cells with a wall, to draw them
    flow = -1;         // the newest map of directions, a buffer: one byte per cell
    job = 0;           // the one that is being made
    changed = true;
    goal_x = w div 2;
    goal_y = h div 2;
    made_ms = 0;
    auto = false;
    count = 800;
    px = array_create(count);
    py = array_create(count);
    speed_of = array_create(count);

    static wall = function(_cx, _cy, _value) { if (_cx >= 0 && _cy >= 0 && _cx < w && _cy < h) buffer_poke(walls, _cy * w + _cx, buffer_u8, _value); };
    for (var _i = 0; _i < 26; _i++)
    {
        var _x = 4 + irandom(w - 12), _y = 3 + irandom(h - 8), _long = 5 + irandom(9), _down = irandom(1);
        for (var _k = 0; _k < _long; _k++) wall(_x + (_down ? 0 : _k), _y + (_down ? _k : 0), 0);
    }
    for (var _i = 0; _i < count; _i++) { px[_i] = random(w); py[_i] = random(h); speed_of[_i] = random_range(5, 11); }

    static step = function()
    {
        var _seconds = min(delta_time / 1000000, 0.05);
        var _gx = auto ? w / 2 + lengthdir_x(w * 0.42, current_time / 25) : device_mouse_x_to_gui(0) / cell, _gy = auto ? h / 2 + lengthdir_y(h * 0.42, current_time / 25) : (device_mouse_y_to_gui(0) - top) / cell;
        _gx = clamp(floor(_gx), 0, w - 1);
        _gy = clamp(floor(_gy), 0, h - 1);
        if (_gx != goal_x || _gy != goal_y) { goal_x = _gx; goal_y = _gy; changed = true; }
        if (!auto && mouse_check_button_pressed(mb_left) && device_mouse_y_to_gui(0) > top) { wall(_gx, _gy, buffer_peek(walls, _gy * w + _gx, buffer_u8) == 0 ? 1 : 0); changed = true; }
        if (changed && job == 0)
        {
            changed = false;
            blocks = [];
            for (var _i = 0; _i < w * h; _i++) if (buffer_peek(walls, _i, buffer_u8) == 0) array_push(blocks, _i);
            // distances, then directions: the second job waits for the first
            job = jobs_grid_flow(jobs_grid_distance(jobs_source(walls), w, h, [goal_x, goal_y], true, 0), w, h, function(_job, _status)
            {
                if (_status == JobsStatus.Done)
                {
                    if (flow != -1) buffer_delete(flow);
                    flow = jobs_result_buffer(_job);
                    made_ms = jobs_get_time(_job);
                }
                job = 0;
            });
        }
        if (flow == -1) return;
        for (var _i = 0; _i < count; _i++)
        {
            var _x = px[_i], _y = py[_i], _k = buffer_peek(flow, floor(_y) * w + floor(_x), buffer_u8);
            if (_k > 7) // at the goal, or inside a new wall: start somewhere else
            {
                px[_i] = random(w);
                py[_i] = random(h);
                continue;
            }
            // towards the middle of the next cell
            var _tx = floor(_x) + 0.5 + round(dcos(_k * 45)), _ty = floor(_y) + 0.5 - round(dsin(_k * 45)), _d = point_direction(_x, _y, _tx, _ty), _v = speed_of[_i] * _seconds;
            px[_i] = clamp(_x + lengthdir_x(_v, _d), 0, w - 0.01);
            py[_i] = clamp(_y + lengthdir_y(_v, _d), 0, h - 0.01);
        }
    };

    static draw = function()
    {
        draw_set_color(#3b4a5a);
        for (var _i = 0; _i < array_length(blocks); _i++)
        {
            var _bx = (blocks[_i] mod w) * cell, _by = top + (blocks[_i] div w) * cell;
            draw_rectangle(_bx, _by, _bx + cell - 2, _by + cell - 2, false);
        }
        draw_set_color(#81b29a);
        draw_primitive_begin(pr_trianglelist);
        for (var _i = 0; _i < count; _i++)
        {
            var _x = px[_i] * cell, _y = top + py[_i] * cell;
            draw_vertex(_x, _y - 4);
            draw_vertex(_x + 3, _y + 3);
            draw_vertex(_x - 3, _y + 3);
            if (_i mod 300 == 299) { draw_primitive_end(); draw_primitive_begin(pr_trianglelist); }
        }
        draw_primitive_end();
        draw_set_color(#f2cc8f);
        draw_circle(goal_x * cell + cell / 2, top + goal_y * cell + cell / 2, 10, false);
        demo_text(24, DEMO_H - 30, $"the map of {w * h} cells was ready after {string_format(made_ms, 1, 2)} ms, {fps} fps", #9fb3c8);
    };

    static clean = function()
    {
        if (job > 0) jobs_destroy(job); // its callback won't come any more
        if (flow != -1) buffer_delete(flow);
        buffer_delete(walls);
    };
}

// ---------------------------------------------------------------------------------------------------------------------
// 2. 100,000 particles: jobs_math moves them, a second program makes the triangles, and the result goes to the graphics card
//    as it is. No GML loop touches a particle.
// ---------------------------------------------------------------------------------------------------------------------
function DemoParticles() constructor
{
    title = "100,000 particles without a GML loop";
    help = "Hold the mouse button: they fly towards it";
    count = os_browser == browser_not_a_browser ? 100000 : 30000;
    if (os_browser != browser_not_a_browser) title = "30,000 particles without a GML loop";
    auto = false;
    vertex_format_begin();
    vertex_format_add_position();
    vertex_format_add_color();
    format = vertex_format_end();
    triangles = -1;
    job = 0;
    wait_for = 0;
    moved_ms = 0;
    time = 0;
    var _b = buffer_create(count * 16, buffer_fixed, 4);
    buffer_fill(_b, 0, buffer_f32, 0, count * 16);
    state = jobs_data_from_buffer(_b);
    buffer_delete(_b);
    move = "new = vx == 0 and vy == 0;"
        + " a = random(6.2832, 1); r = sqrt(random(1, 2));"
        + " x = new ? 640 + cos(a) * r * 300 : x; y = new ? 400 + sin(a) * r * 250 : y;"
        + " vx = new ? sin(a) * 60 * r : vx; vy = new ? -cos(a) * 60 * r : vy;"
        + " d = max(60, point_distance(x, y, p1, p2)); k = p3 * (0.3 + frac(i * 0.618034)) / d;"
        + " vx += ((p1 - x) * k + (p2 - y) * k * 0.6 - vx * 0.5) * p0; vy += ((p2 - y) * k - (p1 - x) * k * 0.6 - vy * 0.5) * p0;"
        + " x += vx * p0; y += vy * p0;"
        + " vx = (x < 0 or x > 1280) ? -vx : vx; vy = (y < 112 or y > 720) ? -vy : vy;"
        + " x = clamp(x, 0, 1280); y = clamp(y, 112, 720)";
    // three corners: x, y, colour (0xAABBGGRR) each
    paint = "s = min(255, point_distance(0, 0, vx, vy) * 0.9); c = $78000000 + floor(255 - s * 0.4) * 65536 + floor(110 + s * 0.4) * 256 + floor(60 + s * 0.75);"
        + " x1 = x - 1; y1 = y + 1; c1 = c; x2 = x + 1; y2 = y + 1; c2 = c; x3 = x; y3 = y - 1.2; c3 = c";

    static step = function()
    {
        time += min(delta_time / 1000000, 0.05);
        if (job != 0) return;
        var _pull = auto || mouse_check_button(mb_left), _x = auto ? 640 + lengthdir_x(140, current_time / 25) : device_mouse_x_to_gui(0), _y = auto ? 400 + lengthdir_y(80, current_time / 18) : device_mouse_y_to_gui(0);
        var _layout = "x:f32 y:f32 vx:f32 vy:f32";
        var _moved = jobs_math(state, _layout, move, [time, _x, _y, _pull ? 420 : 0]);
        time = 0;
        jobs_keep(_moved);
        wait_for = _moved;
        job = jobs_math_multi([_moved], _layout, paint, "x1:f32 y1:f32 c1:u32 x2:f32 y2:f32 c2:u32 x3:f32 y3:f32 c3:u32", undefined, function(_job, _status)
        {
            job = 0;
            if (_status != JobsStatus.Done) { show_debug_message("JB: particles: " + jobs_get_error(_job)); jobs_destroy(wait_for); return; }
            moved_ms = jobs_get_time(wait_for) + jobs_get_time(_job);
            jobs_data_destroy(state);
            state = jobs_data_take(wait_for); // the new places, without copying
            jobs_destroy(wait_for);
            var _b = jobs_result_buffer(_job);
            if (triangles != -1) vertex_delete_buffer(triangles);
            triangles = vertex_create_buffer_from_buffer(_b, format);
            buffer_delete(_b);
        });
    };

    static draw = function()
    {
        if (triangles != -1) vertex_submit(triangles, pr_trianglelist, -1);
        demo_text(24, DEMO_H - 30, $"moved and turned into triangles in {string_format(moved_ms, 1, 2)} ms on other threads, {fps} fps", #9fb3c8);
    };

    static clean = function()
    {
        if (job > 0) { jobs_destroy(job); jobs_destroy(wait_for); }
        jobs_data_destroy(state);
        if (triangles != -1) vertex_delete_buffer(triangles);
        vertex_format_delete(format);
    };
}

// ---------------------------------------------------------------------------------------------------------------------
// 3. A picture: blur for a pause menu, a small sharp version for a save slot, and a PNG of it, all from one copy
// ---------------------------------------------------------------------------------------------------------------------
function DemoPicture() constructor
{
    title = "A picture of the game: blurred, small, as a PNG";
    help = "Click: take a new picture";
    auto = false;
    blurred = -1;
    small = -1;
    original = -1;
    text = "";
    pending = 0;
    ms = 0;

    static shoot = function()
    {
        if (pending > 0) return;
        if (!surface_exists(original)) original = surface_create(640, 360);
        surface_set_target(original);
        draw_clear_alpha(#1d3557, 1);
        for (var _i = 0; _i < 60; _i++)
        {
            draw_set_color(make_colour_hsv(irandom(255), 170, 230));
            var _x = random(640), _y = random(360);
            if (_i mod 2) draw_circle(_x, _y, 8 + random(40), _i mod 3 == 0); else draw_rectangle(_x, _y, _x + 20 + random(80), _y + 10 + random(50), _i mod 5 == 0);
        }
        demo_text(150, 150, "GMJobs", c_white, 5);
        surface_reset_target();
        var _pixels = jobs_source_surface(original), _b = jobs_result_buffer(_pixels);
        jobs_data_destroy(_pixels);
        var _picture = jobs_data_from_buffer(_b); // for two jobs
        buffer_delete(_b);
        pending = 3;
        var _t = { t: get_timer() };
        jobs_image_blur(_picture, 640, 360, 12, function(_job, _status) { pending--; if (_status == JobsStatus.Done) { blurred = jobs_result_surface(_job, blurred); ms = jobs_get_time(_job); } });
        var _thumb = jobs_image_resize(_picture, 640, 360, 256, 144, JobsFilter.Lanczos, function(_job, _status) { pending--; if (_status == JobsStatus.Done) small = jobs_result_surface(_job, small); });
        jobs_image_encode_png(_thumb, 0, 0, 6, function(_job, _status) { pending--; if (_status == JobsStatus.Done) text = $"the small one as a PNG: {jobs_data_size(_job)} bytes"; });
        jobs_data_destroy(_picture); // the jobs keep what they need
    };
    shoot();

    static step = function() { if (!auto && mouse_check_button_pressed(mb_left) && device_mouse_y_to_gui(0) > 112) shoot(); };

    static draw = function()
    {
        if (surface_exists(original)) draw_surface_stretched(original, 24, 130, 600, 337);
        if (surface_exists(blurred)) draw_surface_stretched(blurred, 656, 130, 600, 337);
        if (surface_exists(small)) draw_surface(small, 24, 500);
        demo_text(300, 510, text, #9fb3c8);
        demo_text(300, 534, $"blur of 640 x 360 with radius 12: {string_format(ms, 1, 2)} ms", #9fb3c8);
    };

    static clean = function()
    {
        // the callbacks of this page may still come: they only touch this struct, which lives as long as they do
        if (surface_exists(original)) surface_free(original);
        if (surface_exists(blurred)) surface_free(blurred);
        if (surface_exists(small)) surface_free(small);
    };
}

// ---------------------------------------------------------------------------------------------------------------------
// 4. What it is for: sorting 100,000 numbers again and again, in GML and as a job
// ---------------------------------------------------------------------------------------------------------------------
function DemoSmooth() constructor
{
    title = "The same work, with and without stopping the game";
    help = "Click: change between GML and jobs";
    count = os_browser == browser_not_a_browser ? 100000 : 30000;
    auto = false;
    use_jobs = true;
    job = 0;
    sorted = 0;
    every = 0;
    times = array_create(240, 0);
    at = 0;
    numbers = array_create(count);
    for (var _i = 0; _i < count; _i++) numbers[_i] = random(1000);
    data = jobs_data_from_array(numbers, buffer_f32);

    static step = function()
    {
        if (!auto && mouse_check_button_pressed(mb_left) && device_mouse_y_to_gui(0) > 112) use_jobs = !use_jobs;
        times[at] = delta_time / 1000;
        at = (at + 1) mod 240;
        every += min(delta_time / 1000000, 0.03); // the time a sort took doesn't count
        if (every < 0.5) return;
        if (use_jobs)
        {
            if (job != 0) return;
            job = jobs_sort(data, buffer_f32, false, function() { job = 0; sorted++; });
        }
        else
        {
            var _a = array_create(count);
            array_copy(_a, 0, numbers, 0, count);
            array_sort(_a, true);
            sorted++;
        }
        every = 0;
    };

    static draw = function()
    {
        demo_text(24, 124, use_jobs ? "with jobs_sort, twice a second" : "with array_sort, twice a second", use_jobs ? #81b29a : #e07a5f, 1.6);
        demo_text(24, 160, $"{count} numbers, sorted {sorted} times", #9fb3c8);
        var _angle = current_time / 4;
        draw_set_color(#f2cc8f);
        for (var _i = 0; _i < 12; _i++) draw_circle(1050 + lengthdir_x(90, _angle + _i * 30), 260 + lengthdir_y(90, _angle + _i * 30), 4 + _i, false);
        demo_text(24, 360, "milliseconds of each frame", #9fb3c8);
        draw_set_color(#3b4a5a);
        draw_line(24, 680 - 16.7 * 3, 1256, 680 - 16.7 * 3);
        for (var _i = 0; _i < 240; _i++)
        {
            var _ms = times[(at + _i) mod 240];
            draw_set_color(_ms > 25 ? #e07a5f : #81b29a);
            draw_rectangle(24 + _i * 5, 680 - min(280, _ms * 3), 27 + _i * 5, 680, false);
        }
    };

    static clean = function()
    {
        if (job > 0) jobs_destroy(job);
        jobs_data_destroy(data);
    };
}
