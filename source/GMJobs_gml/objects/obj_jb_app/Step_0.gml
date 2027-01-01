/// @desc Pages and the autotest
if (!jobs_is_ready()) exit; // a browser that loads the WebAssembly part late
if (!autotest)
{
    for (var _i = 0; _i < array_length(names); _i++) if (keyboard_check_pressed(ord(string(_i + 1)))) open_page(_i);
    if (mouse_check_button_pressed(mb_left) && device_mouse_y_to_gui(0) < 44) open_page(clamp(device_mouse_x_to_gui(0) div (DEMO_W / array_length(names)), 0, array_length(names) - 1));
}
else
{
    frames++;
    if (turn < 0 && frames < 30) exit; // let the window appear
    var _over = turn < 0 || ((page < 4 || page == 6) && frames > 200) || (page == 4 && global.jt.done && frames > 5) || (page == 5 && bench.done) || (page == 7 && (scene.done || !scene.good));
    if (page == 3 && frames == 60) scene.use_jobs = false;
    if (page >= 0 && (page < 4 || page == 6 || page == 7) && frames == 150) shot = true;
    if (_over)
    {
        if (page == 5 || page == 4) shot = true;
        if ((page == 4 || page == 5) && !hold) { hold = true; exit; } // one more frame for the picture
        hold = false;
        turn++;
        frames = 0;
        if (turn < array_length(order)) open_page(order[turn]);
        else
        {
            var _t = global.jt, _text = $"{jobs_get_version()} on os {os_type}, browser {os_browser}\n", _result = _t.failed == 0 ? "PASS" : "FAIL";
            for (var _i = 0; _i < array_length(_t.lines); _i++) _text += _t.lines[_i] + "\n";
            for (var _i = 0; _i < array_length(bench.lines); _i++) _text += "BENCH " + bench.lines[_i] + "\n";
            for (var _i = 0; _i < array_length(bench.rows); _i++) { var _r = bench.rows[_i]; _text += $"ROW {bench.tasks[_r.task].title} | {_r.n} | {bench_number(_r.gml)} | {bench_number(_r.blocks)} | {bench_number(_r.ready)}\n"; }
            _text += $"{_t.passed} passed, {_t.failed} failed\nRESULT={_result}\n";
            show_debug_message($"JB: {_t.passed} passed, {_t.failed} failed RESULT={_result}");
            autotest = false;
            if (os_browser == browser_not_a_browser)
            {
                var _f = file_text_open_write("gmjobs_autotest_log.txt");
                file_text_write_string(_f, _text);
                file_text_close(_f);
                game_end();
            }
            exit;
        }
    }
}
if (show != "" && ++film_frames > 60 * 17) game_end();
if (scene != undefined) scene.step();
if (page == 4) jt_step();
if (page == 5 && !bench.done) bench.step();
