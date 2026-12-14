/// @desc Pictures for the autotest: after the GUI is drawn
if (shot)
{
    shot = false;
    show_debug_message($"JB: shot {names[page]}");
    if (os_browser == browser_not_a_browser) screen_save(game_save_id + $"gmjobs_autotest_{page + 1}.png");
}
