/// @desc Pictures for the autotest: after the GUI is drawn
if (show != "" && film_frames > 4 && film_frames mod (show == "quick" ? 80 : (show == "60" ? 1 : 2)) == 0) surface_save(scene.surfaces[3], (show == "60" ? "million/" : "show/") + string_replace_all(string_format(show == "60" ? film_frames - 5 : film_frames div 2, 4, 0), " ", "0") + ".png");
if (shot)
{
    shot = false;
    show_debug_message($"JB: shot {names[page]}");
    if (os_browser == browser_not_a_browser) screen_save(game_save_id + $"gmjobs_autotest_{page + 1}.png");
}
