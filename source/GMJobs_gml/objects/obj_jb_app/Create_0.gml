/// The demo's controller: shows one page at a time, and runs the autotest
pages = [DemoCrowd, DemoParticles, DemoPicture, DemoSmooth];
names = ["1 Crowd", "2 Particles", "3 Picture", "4 Frame time", "5 Tests", "6 Benchmark"];
page = -1;
scene = undefined;
bench = undefined;
draw_set_font(-1);
display_set_gui_size(DEMO_W, DEMO_H);

open_page = function(_page)
{
    if (scene != undefined) scene.clean();
    scene = undefined;
    page = _page;
    if (_page < 4)
    {
        var _make = pages[_page];
        scene = new _make();
        scene.auto = autotest;
    }
    else if (_page == 4) { if (!variable_global_exists("jt") || global.jt.done) jt_start(); }
    else if (bench == undefined || bench.done) bench = new JobsBench();
};

// Unattended run: GMJOBS_AUTOTEST=1, the argument -autotest, or ?autotest=1 in a browser. Tests, every page with a picture, the
// benchmark, then the log file, and the game ends
autotest = DEMO_AUTOTEST || (os_browser == browser_not_a_browser && environment_get_variable("GMJOBS_AUTOTEST") != "");
for (var _i = 0; _i <= parameter_count(); _i++) if (string_pos("autotest", parameter_string(_i)) > 0) autotest = true;
order = [4, 0, 1, 2, 3, 5];
turn = -1;
shot = false;
hold = false;
frames = 0;
random_set_seed(1);
if (autotest) exception_unhandled_handler(function(_e)
{
    show_debug_message($"JB: exception {_e.longMessage}");
    if (os_browser == browser_not_a_browser)
    {
        var _f = file_text_open_write("gmjobs_autotest_log.txt");
        file_text_write_string(_f, $"{_e.longMessage}\nRESULT=FAIL\n");
        file_text_close(_f);
    }
    return 1;
});
else open_page(0);
