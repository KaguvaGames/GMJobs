// Side by side: the same game with the same heavy work, once done in GML and once by jobs.
//
// Two games can't stand still independently in one program. So each scene is first played twice in real time, without and with jobs, and
// every frame is written down: when it began and what it showed. Then both recordings play next to each other, each picture for
// exactly as long as it was on the screen.

/// A number from 0 to 1 that belongs to two others: always the same one
function jb_chance(_i, _k = 0) { return frac(abs(sin(_i * 12.9898 + _k * 78.233)) * 43758.5453); }

/// What all scenes have
function JbRaceScene(_name, _slow, _quick, _seconds) constructor
{
    title = _name;
    slow = _slow;       // what the left side calls
    quick = _quick;     // and the right one
    seconds = _seconds;
    stage = new JbStage();
    meshes = [];
    models = [];
    clock = 0;
    begin_run = function(_jobs) {};
    work = function(_now, _dt, _jobs) { return { clock: _now }; };  // one frame of the game: what to show
    end_run = function() {};
    show = function(_snap) {};
    forget = function(_snap) {};
    view = function(_t) { return [0, 20, 15, 0, 0, 0]; };
    solid = function() { for (var _i = 0; _i < array_length(meshes); _i++) meshes[_i].draw(); };
    lamps = undefined;
    over = function(_w, _h) {};
    close = function() {};
    paint = function(_target, _w, _h)
    {
        var _v = view(clock);
        stage.draw(_target, _w, _h, clock, [_v[0], _v[1], _v[2]], [_v[3], _v[4], _v[5]], solid, lamps);
    };
    static draw = function(_target, _w, _h, _snap)
    {
        clock = _snap.clock;
        show(_snap);
        paint(_target, _w, _h);
        surface_set_target(_target);
        over(_w, _h);
        surface_reset_target();
    };
    static clean = function()
    {
        close();
        for (var _i = 0; _i < array_length(meshes); _i++) meshes[_i].clean();
        for (var _i = 0; _i < array_length(models); _i++) models[_i].clean();
        meshes = [];
        models = [];
        stage.clean();
    };
    /// A mesh that is drawn in many places with put()
    static model = function(_m) { _m.finish(); array_push(models, _m); return _m; };
    static put = function(_m, _x, _y, _z, _turn = 0, _s = 1, _sz = undefined)
    {
        matrix_set(matrix_world, matrix_build(_x, _y, _z, 0, 0, -_turn, _s, _s, _sz ?? _s));
        _m.draw();
    };
    static table = function(_c, _z, _far)
    {
        var _m = new JbMesh();
        _m.kind = JB_TABLE;
        for (var _i = 0; _i < 48; _i++)
        {
            var _a = _i * 7.5, _b = _a + 7.5;
            _m.put(0, 0, _z, 0, 0, 1, _c);
            _m.put(dcos(_a) * _far, dsin(_a) * _far, _z, 0, 0, 1, _c);
            _m.put(dcos(_b) * _far, dsin(_b) * _far, _z, 0, 0, 1, _c);
        }
        array_push(meshes, _m.finish());
        stage.table_far = _far;
    };
}

// ---------------------------------------------------------------------------------------------------------------------
// 1. A train drives through a gate, and the game is saved: a large world, compressed and written
// ---------------------------------------------------------------------------------------------------------------------
function JbRaceSave() : JbRaceScene("Saving a large world", "buffer_compress + buffer_save", "jobs_compress + jobs_file_write", 9) constructor
{
    var _small = os_browser != browser_not_a_browser || os_type == os_android || os_type == os_ios, _bytes = _small ? 3000000 : 9000000;
    // blocks of a world: many alike, some not
    world = buffer_create(_bytes, buffer_fixed, 1);
    var _b = buffer_create(65536, buffer_fixed, 1), _now = 1;
    for (var _i = 0; _i < 65536; _i++) { if (jb_chance(_i) < 0.35) _now = floor(jb_chance(_i, 1) * 24); buffer_poke(_b, _i, buffer_u8, _now); }
    for (var _i = 0; _i + 65536 <= _bytes; _i += 65536)
    {
        buffer_copy(_b, 0, 65536, world, _i);
        repeat (400) buffer_poke(world, _i + irandom(65535), buffer_u8, irandom(255));
    }
    buffer_delete(_b);
    size = _bytes;

    static LINE = 4;          // half of each straight piece
    static ROUND = 4.6;       // radius of the two bends
    around = 4 * LINE + 2 * pi * ROUND;
    speed = around / 4.4;
    place = function(_s)
    {
        _s = ((_s mod around) + around) mod around;
        if (_s < 2 * LINE) return [ROUND, -LINE + _s, 90];
        _s -= 2 * LINE;
        if (_s < pi * ROUND) { var _a = _s / ROUND * 180 / pi; return [dcos(_a) * ROUND, LINE + dsin(_a) * ROUND, 90 + _a]; }
        _s -= pi * ROUND;
        if (_s < 2 * LINE) return [-ROUND, LINE - _s, 270];
        _s -= 2 * LINE;
        var _a = 180 + _s / ROUND * 180 / pi;
        return [dcos(_a) * ROUND, -LINE + dsin(_a) * ROUND, 90 + _a];
    };
    gates = [LINE, LINE + around / 2]; // in the middle of the straight pieces
    first = gates[0] - 1.1 * speed;      // where the train starts

    table(#cfe0b4, -0.6, 260);
    var _m = new JbMesh();
    _m.kind = JB_MATT;
    // the piece of land
    var _ring = [];
    for (var _i = 0; _i < 40; _i++) { var _a = _i * 9, _r = 1 / power(power(abs(dcos(_a)), 5) + power(abs(dsin(_a)), 5), 0.2); array_push(_ring, dcos(_a) * _r * 7, dsin(_a) * _r * 11); }
    _m.stone(_ring, 0, 0, -0.6, 0, #8fd05a, 0, 0.18);
    // the line
    var _bed = [], _in = [], _out = [], _parts = 120;
    for (var _i = 0; _i <= _parts; _i++)
    {
        var _p = place(_i / _parts * around), _nx = -dsin(_p[2]), _ny = dcos(_p[2]);
        array_push(_bed, _p[0], _p[1]);
        array_push(_in, _p[0] + _nx * 0.24, _p[1] + _ny * 0.24);
        array_push(_out, _p[0] - _nx * 0.24, _p[1] - _ny * 0.24);
    }
    _m.strip(_bed, 1.05, 0.05, #d8c7a4, 0.05);
    _m.kind = JB_SMOOTH;
    _m.strip(_in, 0.07, 0.17, #8d97a5, 0.07);
    _m.strip(_out, 0.07, 0.17, #8d97a5, 0.07);
    _m.kind = JB_MATT;
    for (var _i = 0; _i < around / 0.42; _i++)
    {
        var _p = place(_i * 0.42), _c = dcos(_p[2]), _s = dsin(_p[2]), _l = 0.09, _w = 0.40;
        _m.stone([_p[0] + _c * _l - _s * _w, _p[1] + _s * _l + _c * _w, _p[0] - _c * _l - _s * _w, _p[1] - _s * _l + _c * _w, _p[0] - _c * _l + _s * _w, _p[1] - _s * _l - _c * _w, _p[0] + _c * _l + _s * _w, _p[1] + _s * _l - _c * _w], _p[0], _p[1], 0.05, 0.12, #8a5f3f, 0, 0.02);
    }
    // the mountain in the middle
    static _hills = [[0.2, -3.6, 2.9, 4.6], [-1.3, -1.6, 2.1, 2.9], [1.5, -5.3, 2.0, 3.0]];
    for (var _k = 0; _k < 3; _k++)
    {
        var _h = _hills[_k];
        for (var _i = 0; _i < 9; _i++)
        {
            var _a = _i * 40 + _k * 13, _b = _a + 40, _r1 = _h[2] * (0.85 + 0.3 * jb_chance(_i, _k)), _r2 = _h[2] * (0.85 + 0.3 * jb_chance((_i + 1) mod 9, _k)), _f1 = 0.42 + 0.12 * jb_chance(_i, _k + 5), _f2 = 0.42 + 0.12 * jb_chance((_i + 1) mod 9, _k + 5);
            var _ax = _h[0] + dcos(_a) * _r1, _ay = _h[1] + dsin(_a) * _r1, _bx = _h[0] + dcos(_b) * _r2, _by = _h[1] + dsin(_b) * _r2, _px = lerp(_h[0], _ax, _f1), _py = lerp(_h[1], _ay, _f1), _qx = lerp(_h[0], _bx, _f2), _qy = lerp(_h[1], _by, _f2), _z = _h[3] * 0.62;
            _m.tri(_ax, _ay, 0, _bx, _by, 0, _qx, _qy, _z, #9c968f, _h[0], _h[1], 0);
            _m.tri(_ax, _ay, 0, _qx, _qy, _z, _px, _py, _z, #a8a29a, _h[0], _h[1], 0);
            _m.tri(_px, _py, _z, _qx, _qy, _z, _h[0], _h[1], _h[3], _k == 0 ? c_white : #b3ada5, _h[0], _h[1], 0);
        }
    }
    // trees and houses
    static _greens = [ #3f9a45, #58ad46, #2f8656, #74b84a];
    for (var _i = 0; _i < 190; _i++)
    {
        var _x = (jb_chance(_i, 2) * 2 - 1) * 6.5, _y = (jb_chance(_i, 3) * 2 - 1) * 10.4, _good = abs(_x) < 6.4 && point_distance(_x / 7, _y / 11, 0, 0) < 1.12, _s = 0.75 + 0.6 * jb_chance(_i, 4);
        for (var _k = 0; _k < 60 && _good; _k++) if (point_distance(_x, _y, _bed[_k * 4], _bed[_k * 4 + 1]) < 1.1) _good = false;
        for (var _k = 0; _k < 3; _k++) if (point_distance(_x, _y, _hills[_k][0], _hills[_k][1]) < _hills[_k][2] * 0.95) _good = false;
        if (point_distance(_x, _y, 0, 4.2) < 3) _good = false;
        if (_good) _m.tree(_x, _y, 0, _s, _greens[_i & 3], jb_chance(_i, 5) < 0.5, _i * 50);
    }
    static _homes = [[-1.7, 3.4, 0, #f6e7cf, #d9573f], [1.6, 3.1, 1, #f3d2b0, #4f86b8], [0.1, 5.6, 2, #e9eef0, #e08a3c], [-1.9, 6.0, 1, #f6e7cf, #5c9e74], [2.0, 5.6, 0, #f8dcc0, #b5484d]];
    for (var _i = 0; _i < 5; _i++) { var _h = _homes[_i]; _m.house(_h[0], _h[1], 0, 0.75, 0.55, 0.85, _h[3], _h[4], _h[2]); }
    // the gates
    _m.kind = JB_MATT;
    for (var _k = 0; _k < 2; _k++)
    {
        var _p = place(gates[_k]);
        _m.box(_p[0] - 0.95, _p[1] - 0.16, 0, _p[0] - 0.68, _p[1] + 0.16, 2.2, #f4f1ea, 0.04);
        _m.box(_p[0] + 0.68, _p[1] - 0.16, 0, _p[0] + 0.95, _p[1] + 0.16, 2.2, #f4f1ea, 0.04);
        _m.box(_p[0] - 1.1, _p[1] - 0.2, 2.2, _p[0] + 1.1, _p[1] + 0.2, 2.62, #e5533c, 0.06);
    }
    array_push(meshes, _m.finish());

    // the train looks along x
    _m = new JbMesh();
    _m.kind = JB_SMOOTH;
    _m.box(-0.72, -0.34, 0.30, 0.78, 0.34, 0.52, #2f3f63, 0.04);
    _m.box(-0.72, -0.36, 0.52, -0.14, 0.36, 1.32, #d8432f, 0.04);
    _m.box(-0.80, -0.44, 1.32, -0.06, 0.44, 1.44, #ffd257, 0.05);
    _m.box(-0.14, -0.27, 0.52, 0.72, 0.27, 1.02, #d8432f, 0.13);
    _m.tube(0.48, 0, 1.0, 1.42, 0.10, 0.15, #2f3f63, 12);
    _m.ball(0.12, 0, 1.03, 0.13, #ffd257, 10, 6, true);
    _m.box(0.78, -0.30, 0.26, 0.90, 0.30, 0.42, #ffd257, 0.03);
    for (var _k = -1; _k <= 1; _k += 2) for (var _i = 0; _i < 3; _i++) _m.ball(-0.5 + _i * 0.5, _k * 0.30, 0.30, 0.17, #26304a, 10, 6, true);
    engine = model(_m);
    wagons = [];
    static _loads = [[ #3f8fd6, #ffd257], [ #59b36a, #ff8a5c], [ #f0a83a, #7fd0ff], [ #9a6fd0, #ffffff]];
    for (var _k = 0; _k < 4; _k++)
    {
        _m = new JbMesh();
        _m.kind = JB_SMOOTH;
        _m.box(-0.62, -0.34, 0.30, 0.62, 0.34, 0.80, _loads[_k][0], 0.04);
        for (var _i = 0; _i < 6; _i++) _m.ball(-0.40 + (_i mod 3) * 0.40, (_i div 3) * 0.32 - 0.16, 0.86, 0.20, _loads[_k][1], 10, 6, true);
        for (var _s = -1; _s <= 1; _s += 2) for (var _i = 0; _i < 2; _i++) _m.ball(-0.36 + _i * 0.72, _s * 0.30, 0.28, 0.15, #26304a, 10, 6, true);
        array_push(wagons, model(_m));
    }
    _m = new JbMesh();
    _m.ball(0, 0, 0, 1, c_white, 10, 7, true);
    puff = model(_m);
    // a disk: saved
    _m = new JbMesh();
    _m.kind = JB_SMOOTH;
    _m.box(-0.62, -0.09, -0.62, 0.62, 0.09, 0.62, #2f7de0, 0.03);
    _m.box(-0.40, -0.11, -0.05, 0.40, 0.11, 0.50, c_white, 0.02);
    _m.box(-0.30, -0.11, -0.62, 0.30, 0.11, -0.26, #c9d3de, 0.02);
    disk = model(_m);
    lights = [];
    static _lights = [ #fff2d8, #ffae2b, #4bff7a];
    for (var _k = 0; _k < 3; _k++)
    {
        _m = new JbMesh();
        _m.kind = JB_LAMP;
        _m.glow = _k == 0 ? 0.0 : 0.30;
        for (var _i = -2; _i <= 2; _i++) for (var _s = -1; _s <= 1; _s += 2) _m.ball(_i * 0.40, _s * 0.21, 2.41, 0.10, _lights[_k], 8, 6, true);
        array_push(lights, model(_m));
    }

    begin_run = function(_jobs)
    {
        passed = 0;
        asked = [-9, -9];
        saved = [-9, -9];
        now = 0;
    };
    work = function(_now, _dt, _jobs)
    {
        now = _now;
        var _s = first + _now * speed;
        // the front of the train is in the next gate: save
        if (_s + 0.8 >= gates[0] + passed * around / 2)
        {
            var _g = passed & 1;
            passed++;
            asked[_g] = _now;
            var _me = self; // inside the brackets, self is the new struct
            if (_jobs)
            {
                jobs_file_write("race_jobs.sav", jobs_compress(jobs_source(world), JobsCompression.Zlib, 6), method({ me: _me, g: _g }, function(_job, _status) { if (_status == JobsStatus.Done) me.saved[g] = me.now; }));
            }
            else
            {
                var _c = buffer_compress(world, 0, size);
                buffer_save(_c, "race_gml.sav");
                buffer_delete(_c);
                saved[_g] = _now;
            }
        }
        return { clock: _now, asked: [asked[0], asked[1]], saved: [saved[0], saved[1]] };
    };
    show = function(_snap) { snap = _snap; };
    solid = function()
    {
        meshes[0].draw();
        meshes[1].draw();
        var _s = first + clock * speed;
        for (var _i = 0; _i < 5; _i++)
        {
            var _p = place(_s - _i * 1.56);
            put(_i == 0 ? engine : wagons[_i - 1], _p[0], _p[1], 0, _p[2]);
        }
        var _k0 = floor(clock / 0.11);
        for (var _k = max(-6, _k0 - 13); _k <= _k0; _k++)
        {
            var _age = clock - _k * 0.11, _p = place(first + _k * 0.11 * speed + 0.48), _r = 0.34 * jb_ease(_age / 0.7) * (1 - jb_ease((_age - 0.7) / 0.75)) + 0.02;
            put(puff, _p[0] + (jb_chance(_k) - 0.5) * 0.3 * _age, _p[1] + (jb_chance(_k, 1) - 0.5) * 0.3 * _age, 1.5 + _age * 1.6, 0, _r);
        }
        for (var _k = 0; _k < 2; _k++)
        {
            var _p = place(gates[_k]), _since = clock - snap.saved[_k], _which = 0;
            if (snap.asked[_k] > snap.saved[_k]) _which = 1;
            else if (_since < 1.5) _which = 2;
            put(lights[_which], _p[0], _p[1], 0);
            if (_since < 1.5)
            {
                var _size = 1.15 * jb_ease(_since / 0.25) * (1 - jb_ease((_since - 1.15) / 0.35));
                if (_size > 0.02) put(disk, _p[0], _p[1], 3.5 + 0.7 * jb_ease(_since / 0.6), -8 + 30 * dsin(_since * 200), _size * 1.25);
            }
        }
    };
    snap = { clock: 0, asked: [-9, -9], saved: [-9, -9] };
    view = function(_t) { var _a = 74 + _t * 2.2, _d = 22.5 - _t * 0.25; return [dcos(_a) * _d, dsin(_a) * _d, 17, 0, 0.5, -0.1]; };
    stage.fov = 36;
    stage.half = 14;
    stage.haze = [60, 300];
    stage.lens_most = 0.007;
    close = function() { buffer_delete(world); if (file_exists("race_gml.sav")) file_delete("race_gml.sav"); if (file_exists("race_jobs.sav")) file_delete("race_jobs.sav"); };
}

// ---------------------------------------------------------------------------------------------------------------------
// 2. Chicks look for the way to their mother: a fresh map of distances five times a second
// ---------------------------------------------------------------------------------------------------------------------
function JbRaceChicks() : JbRaceScene("A crowd finds its way", "a loop over the grid", "jobs_grid_distance + jobs_grid_flow", 9.5) constructor
{
    static HALF_X = 13;
    static HALF_Y = 15;
    static CELL = 0.08;
    wide = round(2 * HALF_X / CELL);
    deep = round(2 * HALF_Y / CELL);
    count = os_browser == browser_not_a_browser ? 190 : 120;
    hen = function(_t) { return [8.2 * dsin(38 * _t + 25), 9.5 * dsin(25 * _t - 40)]; };
    walls = buffer_create(wide * deep, buffer_fixed, 1);
    buffer_fill(walls, 0, buffer_u8, 1, wide * deep);
    table(#e9d3a4, -0.5, 300);
    var _m = new JbMesh();
    _m.box(-HALF_X - 0.6, -HALF_Y - 0.6, -0.5, HALF_X + 0.6, HALF_Y + 0.6, 0, #9ad45c, 0.2);
    rocks = [];
    static _stones = [ #b9b3aa, #a7a199, #c7bda9];
    static _greens = [ #3f9a45, #58ad46, #2f8656, #74b84a];
    for (var _i = 0; _i < 900 && array_length(rocks) < 46; _i++)
    {
        var _x = (jb_chance(_i, 1) * 2 - 1) * (HALF_X - 1), _y = (jb_chance(_i, 2) * 2 - 1) * (HALF_Y - 1), _r = 0.7 + 1.1 * jb_chance(_i, 3), _good = true;
        for (var _t = 0; _t < 11; _t += 0.15) { var _h = hen(_t); if (point_distance(_x, _y, _h[0], _h[1]) < _r + 0.95) { _good = false; break; } }
        for (var _k = 0; _k < array_length(rocks) && _good; _k++) if (point_distance(_x, _y, rocks[_k][0], rocks[_k][1]) < _r + rocks[_k][2] + 0.25) _good = false;
        if (!_good) continue;
        array_push(rocks, [_x, _y, _r]);
        if (_i mod 5 < 2) { _m.ball(_x, _y, 0.1, _r, _stones[_i mod 3], 8, 5, false, 0.75); _m.ball(_x + _r * 0.45, _y + _r * 0.35, 0.05, _r * 0.6, _stones[(_i + 1) mod 3], 7, 5, false, 0.7); }
        else if (_i mod 5 == 2) _m.tree(_x, _y, 0, _r * 1.9, _greens[_i & 3], false, _i * 40);
        else { _m.ball(_x, _y, _r * 0.35, _r, _greens[_i & 3], 9, 6, false, 0.75); _m.ball(_x - _r * 0.4, _y + _r * 0.4, _r * 0.3, _r * 0.62, _greens[(_i + 1) & 3], 8, 5, false, 0.8); }
        // the cells it stands on, and a little more: chicks are wide too
        var _c1 = max(0, floor((_x - _r - 0.2 + HALF_X) / CELL)), _c2 = min(wide - 1, floor((_x + _r + 0.2 + HALF_X) / CELL)), _d1 = max(0, floor((_y - _r - 0.2 + HALF_Y) / CELL)), _d2 = min(deep - 1, floor((_y + _r + 0.2 + HALF_Y) / CELL));
        for (var _v = _d1; _v <= _d2; _v++) for (var _u = _c1; _u <= _c2; _u++) if (point_distance((_u + 0.5) * CELL - HALF_X, (_v + 0.5) * CELL - HALF_Y, _x, _y) < _r + 0.18) buffer_poke(walls, _v * wide + _u, buffer_u8, 0);
    }
    for (var _i = 0; _i < 260; _i++)
    {
        // flowers
        var _x = (jb_chance(_i, 11) * 2 - 1) * HALF_X, _y = (jb_chance(_i, 12) * 2 - 1) * HALF_Y;
        static _blooms = [ #ffffff, #ff9fc4, #ffe46b];
        _m.ball(_x, _y, 0.07, 0.10, _blooms[_i mod 3], 6, 3);
    }
    array_push(meshes, _m.finish());
    // a bird looks along x
    var _bird = function(_c, _comb)
    {
        var _b = new JbMesh();
        _b.kind = JB_SMOOTH;
        _b.ball(0, 0, 0.30, 0.30, _c, 12, 8, true, 0.92);
        _b.ball(0.17, 0, 0.62, 0.21, _c, 12, 8, true);
        _b.ball(-0.28, 0, 0.42, 0.13, _c, 8, 6, true);
        _b.ball(0, 0.27, 0.32, 0.15, merge_colour(_c, c_white, 0.25), 8, 6, true);
        _b.ball(0, -0.27, 0.32, 0.15, merge_colour(_c, c_white, 0.25), 8, 6, true);
        _b.ball(0.39, 0, 0.59, 0.075, #ff8a1f, 8, 5, true);
        _b.ball(0.31, 0.12, 0.69, 0.042, #2a2230, 6, 5, true);
        _b.ball(0.31, -0.12, 0.69, 0.042, #2a2230, 6, 5, true);
        if (_comb) { _b.ball(0.20, 0, 0.86, 0.09, #e63a35, 8, 5, true); _b.ball(0.09, 0, 0.84, 0.08, #e63a35, 8, 5, true); _b.ball(0.36, 0, 0.48, 0.06, #e63a35, 8, 5, true); }
        return _b;
    };
    chick = model(_bird(#ffd32e, false));
    mother = model(_bird(#fffaf0, true));

    begin_run = function(_jobs)
    {
        px = array_create(count);
        py = array_create(count);
        face = array_create(count);
        for (var _i = 0; _i < count; _i++)
        {
            // anywhere but in a rock
            for (var _k = 0; _k < 40; _k++)
            {
                px[_i] = (jb_chance(_i, 20 + _k) * 2 - 1) * (HALF_X - 0.4);
                py[_i] = (jb_chance(_i, 70 + _k) * 2 - 1) * (HALF_Y - 0.4);
                if (buffer_peek(walls, floor((py[_i] + HALF_Y) / CELL) * wide + floor((px[_i] + HALF_X) / CELL), buffer_u8) == 1) break;
            }
            face[_i] = 360 * jb_chance(_i, 9);
        }
        far = undefined;    // the map in GML: an array
        flow = -1;          // from the jobs: a buffer
        job = 0;
        next = 0;
    };
    end_run = function() { if (job > 0) jobs_destroy(job); if (flow != -1) buffer_delete(flow); flow = -1; job = 0; };
    /// Distances from the hen, cell by cell
    static spread = function(_from)
    {
        var _n = wide * deep, _w = wide, _b = walls, _dist = array_create(_n, -1), _queue = array_create(_n), _head = 0, _tail = 1;
        _dist[_from] = 0;
        _queue[0] = _from;
        while (_head < _tail)
        {
            var _c = _queue[_head++], _x = _c mod _w, _v = _dist[_c] + 1;
            if (_x > 0 && _dist[_c - 1] < 0 && buffer_peek(_b, _c - 1, buffer_u8) > 0) { _dist[_c - 1] = _v; _queue[_tail++] = _c - 1; }
            if (_x < _w - 1 && _dist[_c + 1] < 0 && buffer_peek(_b, _c + 1, buffer_u8) > 0) { _dist[_c + 1] = _v; _queue[_tail++] = _c + 1; }
            if (_c >= _w && _dist[_c - _w] < 0 && buffer_peek(_b, _c - _w, buffer_u8) > 0) { _dist[_c - _w] = _v; _queue[_tail++] = _c - _w; }
            if (_c < _n - _w && _dist[_c + _w] < 0 && buffer_peek(_b, _c + _w, buffer_u8) > 0) { _dist[_c + _w] = _v; _queue[_tail++] = _c + _w; }
        }
        return _dist;
    };
    work = function(_now, _dt, _jobs)
    {
        var _h = hen(_now);
        if (_now >= next && job == 0)
        {
            next = _now + 0.2;
            var _gx = clamp(floor((_h[0] + HALF_X) / CELL), 0, wide - 1), _gy = clamp(floor((_h[1] + HALF_Y) / CELL), 0, deep - 1);
            if (_jobs) job = jobs_grid_flow(jobs_grid_distance(jobs_source(walls), wide, deep, [_gx, _gy], true, 0), wide, deep, function(_job, _status)
            {
                job = 0;
                if (_status != JobsStatus.Done) return;
                if (flow != -1) buffer_delete(flow);
                flow = jobs_result_buffer(_job);
            });
            else far = spread(_gy * wide + _gx);
        }
        // the walk, the same for both. In steps of at most a tenth of a second
        var _left = min(_dt, 0.4), _out = buffer_create(count * 12, buffer_fixed, 4);
        while (_left > 0)
        {
            var _step = min(_left, 0.07);
            _left -= _step;
            // who is near whom
            var _grid = array_create(32 * 36, undefined);
            for (var _i = 0; _i < count; _i++)
            {
                var _c = floor(py[_i] + HALF_Y + 1) * 32 + floor(px[_i] + HALF_X + 1);
                if (_grid[_c] == undefined) _grid[_c] = [_i];
                else array_push(_grid[_c], _i);
            }
            for (var _i = 0; _i < count; _i++)
            {
                var _x = px[_i], _y = py[_i], _u = clamp(floor((_x + HALF_X) / CELL), 1, wide - 2), _v = clamp(floor((_y + HALF_Y) / CELL), 1, deep - 2), _mx = 0, _my = 0, _near = point_distance(_x, _y, _h[0], _h[1]);
                if (_near > 0.9)
                {
                    var _k = 255;
                    if (_jobs) { if (flow != -1) _k = buffer_peek(flow, _v * wide + _u, buffer_u8); }
                    else if (far != undefined)
                    {
                        // the lowest neighbour
                        static _dx = [1, 1, 0, -1, -1, -1, 0, 1];
                        static _dy = [0, -1, -1, -1, 0, 1, 1, 1];
                        var _best = far[_v * wide + _u];
                        for (var _q = 0; _q < 8; _q++) { var _e = far[(_v + _dy[_q]) * wide + _u + _dx[_q]]; if (_e >= 0 && (_best < 0 || _e < _best)) { _best = _e; _k = _q; } }
                    }
                    if (_k < 8) { _mx = dcos(_k * 45); _my = -dsin(_k * 45); }
                }
                // not into each other
                var _sx = 0, _sy = 0, _cx = floor(_x + HALF_X + 1), _cy = floor(_y + HALF_Y + 1);
                for (var _q = -1; _q <= 1; _q++) for (var _r = -1; _r <= 1; _r++)
                {
                    var _list = _grid[clamp(_cy + _q, 0, 35) * 32 + clamp(_cx + _r, 0, 31)];
                    if (_list == undefined) continue;
                    for (var _j = min(12, array_length(_list)) - 1; _j >= 0; _j--)
                    {
                        var _o = _list[_j], _ax = _x - px[_o], _ay = _y - py[_o], _d = _ax * _ax + _ay * _ay;
                        if (_d < 0.36 && _d > 0.0001) { _d = sqrt(_d); _sx += _ax / _d * (0.6 - _d); _sy += _ay / _d * (0.6 - _d); }
                    }
                }
                var _pace = 3.6 + 1.1 * jb_chance(_i, 6), _gox = _mx * _pace + _sx * 7, _goy = _my * _pace + _sy * 7, _l = sqrt(_gox * _gox + _goy * _goy);
                if (_l > 5) { _gox *= 5 / _l; _goy *= 5 / _l; }
                var _nx = clamp(_x + _gox * _step, -HALF_X + 0.3, HALF_X - 0.3), _ny = clamp(_y + _goy * _step, -HALF_Y + 0.3, HALF_Y - 0.3);
                if (buffer_peek(walls, floor((_ny + HALF_Y) / CELL) * wide + floor((_nx + HALF_X) / CELL), buffer_u8) == 1) { px[_i] = _nx; py[_i] = _ny; }
                else if (buffer_peek(walls, _v * wide + floor((_nx + HALF_X) / CELL), buffer_u8) == 1) px[_i] = _nx;
                else if (buffer_peek(walls, floor((_ny + HALF_Y) / CELL) * wide + _u, buffer_u8) == 1) py[_i] = _ny;
                if (_l > 0.6) face[_i] += angle_difference(radtodeg(arctan2(_goy, _gox)), face[_i]) * min(1, _step * 9);
            }
        }
        for (var _i = 0; _i < count; _i++) { buffer_write(_out, buffer_f32, px[_i]); buffer_write(_out, buffer_f32, py[_i]); buffer_write(_out, buffer_f32, face[_i]); }
        return { clock: _now, birds: _out };
    };
    forget = function(_snap) { buffer_delete(_snap.birds); };
    show = function(_snap) { birds = _snap.birds; };
    solid = function()
    {
        meshes[0].draw();
        meshes[1].draw();
        for (var _i = 0; _i < count; _i++) put(chick, buffer_peek(birds, _i * 12, buffer_f32), buffer_peek(birds, _i * 12 + 4, buffer_f32), 0.13 * abs(dsin(clock * 760 + _i * 77)), buffer_peek(birds, _i * 12 + 8, buffer_f32), 0.78 + 0.14 * jb_chance(_i, 8));
        var _h = hen(clock), _q = hen(clock + 0.02);
        put(mother, _h[0], _h[1], 0.12 * abs(dsin(clock * 560)), radtodeg(arctan2(_q[1] - _h[1], _q[0] - _h[0])), 1.9);
    };
    view = function(_t) { var _h = hen(_t - 0.25), _a = 86 + _t * 1.2; return [_h[0] * 0.35 + dcos(_a) * 25, dsin(_a) * 25 + _h[1] * 0.35, 21, _h[0] * 0.45, _h[1] * 0.4, 0]; };
    stage.fov = 37;
    stage.half = 19;
    stage.haze = [60, 300];
    stage.lens_most = 0.006;
    close = function() { buffer_delete(walls); };
}

// ---------------------------------------------------------------------------------------------------------------------
// 3. Leaves in a whirl: one formula for each of them, every frame
// ---------------------------------------------------------------------------------------------------------------------
function JbRaceLeaves() : JbRaceScene("Thousands of leaves", "a loop over the leaves", "jobs_math", 9) constructor
{
    count = os_browser == browser_not_a_browser ? 28000 : 8000;
    static WHIRL = 6.0;     // radius of the ring they fly around
    static HIGH = 4.0;      // its height
    table(#f3dcb8, 0, 260);
    var _m = new JbMesh();
    // the tree
    _m.kind = JB_MATT;
    _m.tube(0, 0, 0, 1.0, 1.0, 0.55, #7a5236, 9, 0, false);
    _m.tube(0, 0, 1.0, 4.6, 0.55, 0.34, #7a5236, 9, 20, false);
    static _crowns = [[0, 0, 6.6, 1.9, #f08a2c], [1.3, 0.5, 5.6, 1.35, #e8662a], [-1.2, 0.7, 5.8, 1.35, #f6b03a], [0.2, -1.3, 5.5, 1.3, #d94e2e], [0.1, 1.3, 5.3, 1.2, #f39a30]];
    for (var _i = 0; _i < 5; _i++) { var _c = _crowns[_i]; _m.ball(_c[0], _c[1], _c[2], _c[3], _c[4], 10, 7); }
    _m.kind = JB_SMOOTH;
    static _stones = [[3.0, 1.5, 0.5], [-2.7, 2.0, 0.65], [2.2, -2.6, 0.55], [-3.1, -1.3, 0.4], [0.5, 3.4, 0.4]];
    for (var _i = 0; _i < 5; _i++) _m.ball(_stones[_i][0], _stones[_i][1], 0.1, _stones[_i][2], #c2b8ae, 9, 6, false, 0.7);
    array_push(meshes, _m.finish());

    // where they start: around the ring, near it more than far from it
    start = buffer_create(count * 12, buffer_fixed, 4);
    for (var _i = 0; _i < count; _i++)
    {
        var _a = floor(jb_chance(_i, 1) * 5) * 72 + 26 * (jb_chance(_i, 9) + jb_chance(_i, 10) - 1), _b = 360 * jb_chance(_i, 2), _r = 0.25 + 2.5 * power(jb_chance(_i, 3), 1.3), _q = WHIRL + dcos(_b) * _r;
        buffer_write(start, buffer_f32, dcos(_a) * _q);
        buffer_write(start, buffer_f32, dsin(_a) * _q);
        buffer_write(start, buffer_f32, HIGH + dsin(_b) * _r);
    }
    // around the tree, and around the ring at the same time. The inner ones are faster
    program = "r = sqrt(x * x + y * y); q = r - p1; h = z - p2; s = q * q + h * h; a = p0 * (1.5 + 3 / (1 + s * 0.35)); c = cos(a); d = sin(a);"
        + " qq = q * c + h * d; hh = h * c - q * d; b = p0 * (0.35 + 2.4 / (1 + s * 0.5)) ; e = cos(b); f = sin(b); g = (p1 + qq) / max(r, 0.001);"
        + " xx = (x * e - y * f) * g; yy = (y * e + x * f) * g; x = xx; y = yy; z = max(0.06, p2 + hh)";
    // the picture of a leaf: a triangle that tumbles. Fields as in the vertex format
    layout = "";
    var _paint = "t = p0 * (3 + random(4, 1)) + random(6.2832, 2); t2 = p0 * (2 + random(3, 3)) + random(6.2832, 4); s = 0.055 + random(0.055, 5); ca = cos(t); sa = sin(t); cb = cos(t2); sb = sin(t2);"
        + " ax = ca * s * 1.7; ay = sa * s * 1.7; bx = 0 - sa * cb * s; by = ca * cb * s; bz = sb * s; k = cb < 0 ? 0 - 1 : 1; nx = sa * sb * k; ny = 0 - ca * sb * k; nz = cb * k;"
        + " m = random(1, 6); red = 200 + m * 55; green = 60 + random(130, 7) * (0.4 + m * 0.6); blue = 24 + random(26, 8); paint = $FF000000 + floor(blue) * 65536 + floor(green) * 256 + floor(red);";
    static _corner = [["+ ax", "+ ay", ""], ["- ax * 0.8 + bx", "- ay * 0.8 + by", "+ bz"], ["- ax * 0.8 - bx", "- ay * 0.8 - by", "- bz"]];
    for (var _i = 0; _i < 3; _i++)
    {
        layout += $"X{_i}:f32 Y{_i}:f32 Z{_i}:f32 A{_i}:f32 B{_i}:f32 C{_i}:f32 P{_i}:u32 S{_i}:f32 K{_i}:f32 F{_i}:f32 G{_i}:f32 H{_i}:f32 E{_i}:f32 ";
        _paint += $" X{_i} = x {_corner[_i][0]}; Y{_i} = y {_corner[_i][1]}; Z{_i} = z {_corner[_i][2]}; A{_i} = nx; B{_i} = ny; C{_i} = nz; P{_i} = paint; S{_i} = 0 - 1; K{_i} = 0; F{_i} = 0; G{_i} = 0; H{_i} = 0; E{_i} = 0;";
    }
    painting = _paint;
    cloud = -1;

    begin_run = function(_jobs)
    {
        state = buffer_create(count * 12, buffer_fixed, 4);
        buffer_copy(start, 0, count * 12, state, 0);
        job = 0;
        waited = 0;
    };
    end_run = function() { if (job > 0) { jobs_wait(job, 2000); jobs_destroy(job); } job = 0; buffer_delete(state); };
    work = function(_now, _dt, _jobs)
    {
        waited += _dt;
        if (_jobs)
        {
            if (job > 0 && jobs_is_finished(job))
            {
                if (jobs_get_status(job) == JobsStatus.Done) jobs_data_to_buffer(job, 0, -1, state, 0);
                else show_debug_message("JB: leaves: " + jobs_get_error(job));
                jobs_destroy(job);
                job = 0;
            }
            if (job <= 0)
            {
                job = jobs_math(jobs_source(state), "x:f32 y:f32 z:f32", program, [waited, WHIRL, HIGH]);
                if (job > 0) jobs_keep(job);
                else show_debug_message("JB: leaves: " + jobs_last_error());
                waited = 0;
            }
        }
        else
        {
            var _b = state, _o = 0, _w = WHIRL, _hi = HIGH, _t = waited;
            waited = 0;
            repeat (count)
            {
                var _x = buffer_peek(_b, _o, buffer_f32), _y = buffer_peek(_b, _o + 4, buffer_f32), _z = buffer_peek(_b, _o + 8, buffer_f32);
                var _r = sqrt(_x * _x + _y * _y), _q = _r - _w, _h = _z - _hi, _s = _q * _q + _h * _h, _a = _t * (1.5 + 3 / (1 + _s * 0.35)), _c = cos(_a), _d = sin(_a);
                var _qq = _q * _c + _h * _d, _hh = _h * _c - _q * _d, _e = _t * (0.35 + 2.4 / (1 + _s * 0.5)), _ec = cos(_e), _es = sin(_e), _g = (_w + _qq) / max(_r, 0.001);
                buffer_poke(_b, _o, buffer_f32, (_x * _ec - _y * _es) * _g);
                buffer_poke(_b, _o + 4, buffer_f32, (_y * _ec + _x * _es) * _g);
                buffer_poke(_b, _o + 8, buffer_f32, max(0.06, _hi + _hh));
                _o += 12;
            }
        }
        var _copy = buffer_create(count * 12, buffer_fixed, 4);
        buffer_copy(state, 0, count * 12, _copy, 0);
        return { clock: _now, leaves: _copy };
    };
    forget = function(_snap) { buffer_delete(_snap.leaves); };
    show = function(_snap)
    {
        // the triangles are made by a job on both sides: only the flight is compared
        var _job = jobs_math_multi([jobs_source(_snap.leaves)], "x:f32 y:f32 z:f32", painting, layout, [clock]);
        if (_job <= 0) { show_debug_message("JB: leaves: " + jobs_last_error()); return; }
        jobs_keep(_job);
        jobs_wait(_job, 5000);
        if (cloud != -1) vertex_delete_buffer(cloud);
        cloud = -1;
        if (jobs_get_status(_job) == JobsStatus.Done)
        {
            var _b = jobs_result_buffer(_job);
            cloud = vertex_create_buffer_from_buffer(_b, meshes[0].__format());
            buffer_delete(_b);
        }
        else show_debug_message("JB: leaves: " + jobs_get_error(_job));
        jobs_destroy(_job);
    };
    solid = function() { meshes[0].draw(); meshes[1].draw(); if (cloud != -1) vertex_submit(cloud, pr_trianglelist, -1); };
    view = function(_t) { var _a = 80 + _t * 4; return [dcos(_a) * 22, dsin(_a) * 22, 17.5 - _t * 0.45, 0, 0, 3.2]; };
    stage.fov = 37;
    stage.half = 13;
    stage.middle = [0, 0, 3];
    stage.sun = [0.5, 0.42, 0.75];
    stage.haze = [60, 300];
    stage.lens_most = 0.007;
    stage.sky_colour = [0.72, 0.76, 0.95];
    stage.soft = 0.35;
    close = function() { buffer_delete(start); if (cloud != -1) vertex_delete_buffer(cloud); };
}

// ---------------------------------------------------------------------------------------------------------------------
// 4. A drive through a world that is read piece by piece from large JSON texts
// ---------------------------------------------------------------------------------------------------------------------
function JbRaceDrive() : JbRaceScene("A world loads while you drive", "json_parse", "jobs_json_parse", 9.5) constructor
{
    static LONG = 11;       // metres of a piece
    static AHEAD = 3;       // pieces that are there before the car
    speed = 8.5;
    var _small = os_browser != browser_not_a_browser || os_type == os_android || os_type == os_ios;
    texts = [];
    bytes = [];
    for (var _p = 0; _p < 4; _p++)
    {
        // things that stand there, and the ground with a number for every hand's breadth: 6 MB of text
        var _things = [], _ground = array_create(20000);
        for (var _i = 0; _i < 28; _i++)
        {
            var _side = _i & 1 ? 1 : -1, _x = _side * (2.4 + 9.5 * jb_chance(_i, _p * 7 + 1)), _y = (_i + jb_chance(_i, _p * 7 + 2)) / 28 * LONG, _roll = jb_chance(_i, _p * 7 + 3), _kind = 0;
            if (_roll > 0.45) _kind = 1;
            if (_roll > 0.80) _kind = 2;
            if (_i mod 11 == 3 && abs(_x) > 4) _kind = 3 + (_i + _p) mod 3;
            array_push(_things, { kind: _kind, x: _x, y: _y, turn: 360 * jb_chance(_i, _p * 7 + 4), size: 0.8 + 0.7 * jb_chance(_i, _p * 7 + 5) });
        }
        for (var _i = 0; _i < array_length(_ground); _i++) _ground[_i] = floor(1000000 * jb_chance(_i, _p));
        var _rows = json_stringify(_ground), _text = "";
        repeat (_small ? 4 : 42) _text += (_text == "" ? "" : ",") + _rows;
        _text = "{\"ground\":[" + _text + "],\"things\":" + json_stringify(_things) + "}";
        var _b = buffer_create(string_byte_length(_text), buffer_fixed, 1);
        buffer_write(_b, buffer_text, _text);
        array_push(texts, _text);
        array_push(bytes, _b);
    }
    table(#6db9e8, -1.2, 400);
    var _m = new JbMesh();
    _m.box(-13, 0, -1.2, 13, LONG, 0, #93d35a, 0, #b98a55);
    _m.kind = JB_SMOOTH;
    _m.box(-1.75, 0, -0.1, 1.75, LONG, 0.05, #5c6476, 0);
    _m.kind = JB_MATT;
    for (var _i = 0; _i < 5; _i++) _m.box(-0.09, (_i + 0.25) * LONG / 5, 0.04, 0.09, (_i + 0.75) * LONG / 5, 0.065, #f7f3e6, 0);
    for (var _s = -1; _s <= 1; _s += 2) _m.box(_s * 1.62 - 0.05, 0, 0.04, _s * 1.62 + 0.05, LONG, 0.065, #f7f3e6, 0);
    slab = model(_m);
    things = [];
    _m = new JbMesh(); _m.tree(0, 0, 0, 1.5, #4fa84a, false, 30); array_push(things, model(_m));
    _m = new JbMesh(); _m.tree(0, 0, 0, 1.6, #2f8a58, true, 10); array_push(things, model(_m));
    _m = new JbMesh(); _m.ball(0, 0, 0.1, 0.6, #b4aca3, 8, 5, false, 0.75); _m.ball(0.45, 0.3, 0.05, 0.36, #a39b92, 7, 5, false, 0.7); array_push(things, model(_m));
    static _roofs = [ #dd5a42, #4d86b8, #e59a3c];
    for (var _i = 0; _i < 3; _i++) { _m = new JbMesh(); _m.house(0, 0, 0, 1.3, 0.95, 1.5, _i == 1 ? #f7dcc2 : #f7ecd9, _roofs[_i], 0); array_push(things, model(_m)); }
    // the car looks along -y
    _m = new JbMesh();
    _m.kind = JB_SMOOTH;
    _m.box(-0.58, -1.15, 0.24, 0.58, 1.15, 0.68, #f0452f, 0.12);
    _m.box(-0.50, -0.42, 0.66, 0.50, 0.82, 1.12, #bfe6f5, 0.16);
    _m.box(-0.46, -0.30, 1.08, 0.46, 0.70, 1.17, #f0452f, 0.05);
    _m.box(-0.60, -1.20, 0.22, 0.60, -1.08, 0.38, #e9edf2, 0.03);
    _m.box(-0.60, 1.08, 0.22, 0.60, 1.20, 0.38, #e9edf2, 0.03);
    _m.box(-0.16, -1.16, 0.60, 0.16, 1.16, 0.70, c_white, 0);
    for (var _s = -1; _s <= 1; _s += 2) for (var _i = -1; _i <= 1; _i += 2) _m.ball(_s * 0.54, _i * 0.70, 0.26, 0.27, #23283a, 12, 7, true);
    _m.kind = JB_LAMP;
    _m.glow = 0.25;
    for (var _s = -1; _s <= 1; _s += 2) _m.box(_s * 0.38 - 0.13, 1.15, 0.44, _s * 0.38 + 0.13, 1.18, 0.56, #ff3a2a, 0);
    car = model(_m);

    begin_run = function(_jobs)
    {
        pieces = [];
        now = 0;
        // the first ones are there already
        for (var _i = -1; _i < AHEAD; _i++) array_push(pieces, { at: _i, since: -9, list: json_parse(texts[(_i + 4) mod 4]).things });
        asked = AHEAD;
    };
    work = function(_now, _dt, _jobs)
    {
        now = _now;
        if (_now * speed > (asked - AHEAD + 0.55) * LONG)
        {
            var _p = asked mod 4;
            var _me = self;
            if (_jobs) jobs_json_parse(jobs_source(bytes[_p]), method({ me: _me, at: asked }, function(_job, _status)
            {
                // only the part that is needed becomes structs
                if (_status == JobsStatus.Done) array_push(me.pieces, { at: at, since: me.now, list: jobs_json_to_struct(_job, jobs_json_find(_job, 0, "things")) });
            }));
            else array_push(pieces, { at: asked, since: _now, list: json_parse(texts[_p]).things });
            asked++;
        }
        return { clock: _now, pieces: array_filter(pieces, function(_e) { return (_e.at + 1.5) * LONG > now * speed; }) };
    };
    show = function(_snap) { shown = _snap.pieces; };
    static grown = function(_age)
    {
        if (_age <= 0) return 0;
        if (_age >= 0.6) return 1;
        var _b = _age / 0.6 - 1;
        return 1 + 2.6 * _b * _b * _b + 1.6 * _b * _b;
    };
    solid = function()
    {
        meshes[0].draw();
        for (var _i = 0; _i < array_length(shown); _i++)
        {
            var _p = shown[_i], _y0 = -(_p.at + 1) * LONG, _age = clock - _p.since, _g = grown(_age);
            if (_g <= 0) continue;
            put(slab, 0, _y0, (1 - _g) * -2.5, 0, 1);
            for (var _k = 0; _k < array_length(_p.list); _k++)
            {
                var _t = _p.list[_k], _s = grown(_age - 0.12 - _k * 0.012);
                if (_s > 0) put(things[_t.kind], _t.x, _y0 + LONG - _t.y, 0, _t.kind > 2 ? round(_t.turn / 90) * 90 : _t.turn, _t.size * (_t.kind > 2 ? 0.9 : 1) * _s);
            }
        }
        put(car, 0.8, -clock * speed, 0.05 + 0.015 * dsin(clock * 900), 0);
    };
    view = function(_t) { var _y = -_t * speed; return [3.2 * dsin(_t * 14 - 20) + 0.6, _y + 10.5, 7.6, 0.2, _y - 7.5, 0]; };
    paint = function(_target, _w, _h)
    {
        var _v = view(clock);
        stage.middle = [0, -clock * speed - 13, 0];
        stage.field = [0, -clock * speed, 30, 30];
        stage.draw(_target, _w, _h, clock, [_v[0], _v[1], _v[2]], [_v[3], _v[4], _v[5]], solid, lamps);
    };
    stage.fov = 46;
    stage.half = 27;
    stage.focus = 13;
    stage.haze = [34, 130];
    stage.lens_most = 0.005;
    close = function() { for (var _i = 0; _i < 4; _i++) buffer_delete(bytes[_i]); };
}

// ---------------------------------------------------------------------------------------------------------------------
// 5. A photo of the game, saved as a PNG file
// ---------------------------------------------------------------------------------------------------------------------
function JbRacePhoto() : JbRaceScene("Photos while you play", "surface_save", "jobs_image_encode_png + jobs_file_write", 9.5) constructor
{
    static PHOTO_W = 1600;
    static PHOTO_H = 1800;
    static FLASH = [1.2, 4.0, 6.8];
    table(#efd3c4, 0, 260);
    var _m = new JbMesh();
    _m.kind = JB_SMOOTH;
    _m.tube(0, 0, 0, 0.35, 5.6, 5.5, #f5efe6, 40);
    _m.tube(0, 0, 0.35, 0.5, 5.2, 5.2, #e4614c, 40);
    array_push(meshes, _m.finish());
    // what turns: roof, poles, horses' floor
    _m = new JbMesh();
    _m.kind = JB_SMOOTH;
    _m.tube(0, 0, 0.5, 5.4, 0.75, 0.75, #fff3df, 16, 0, false);
    static _bands = [ #e4523f, #fff4e2];
    for (var _i = 0; _i < 20; _i++)
    {
        var _a = _i * 18, _b = _a + 18, _c = _bands[_i & 1];
        _m.tri(dcos(_a) * 5.6, dsin(_a) * 5.6, 5.5, dcos(_b) * 5.6, dsin(_b) * 5.6, 5.5, 0, 0, 8.0, _c, 0, 0, 5);
        _m.quad(dcos(_a) * 5.6, dsin(_a) * 5.6, 4.95, dcos(_b) * 5.6, dsin(_b) * 5.6, 4.95, dcos(_b) * 5.6, dsin(_b) * 5.6, 5.5, dcos(_a) * 5.6, dsin(_a) * 5.6, 5.5, dcos(_a + 9), dsin(_a + 9), 0, _bands[1 - (_i & 1)]);
        _m.ball(dcos(_a) * 5.62, dsin(_a) * 5.62, 4.92, 0.17, _i & 1 ? #ffd257 : #4fa3e0, 8, 6, true);
    }
    _m.ball(0, 0, 8.2, 0.42, #ffd257, 12, 8, true);
    for (var _i = 0; _i < 8; _i++) _m.tube(dcos(_i * 45) * 3.9, dsin(_i * 45) * 3.9, 0.5, 5.4, 0.065, 0.065, #ffd257, 8, 0, false);
    _m.kind = JB_LAMP;
    _m.glow = 0.22;
    for (var _i = 0; _i < 20; _i++) _m.ball(dcos(_i * 18 + 9) * 5.66, dsin(_i * 18 + 9) * 5.66, 5.24, 0.09, #ffe9b0, 6, 5, true);
    top = model(_m);
    horses = [];
    static _coats = [ #ffffff, #8fc7f0, #f7b8c8, #c79a6b, #b6e0a8, #f4d06f, #c9b3ee, #f59a72];
    for (var _k = 0; _k < 8; _k++)
    {
        // it looks along y
        var _c = _coats[_k], _dark = merge_colour(_c, #5a3a40, 0.55);
        _m = new JbMesh();
        _m.kind = JB_SMOOTH;
        _m.box(-0.30, -0.75, 0, 0.30, 0.70, 0.62, _c, 0.16);
        _m.box(-0.20, 0.45, 0.40, 0.20, 0.85, 1.35, _c, 0.10);
        _m.box(-0.19, 0.60, 1.10, 0.19, 1.28, 1.48, _c, 0.10);
        _m.box(-0.07, 0.36, 0.60, 0.07, 0.58, 1.56, _dark, 0.03);
        _m.box(-0.08, -1.05, 0.05, 0.08, -0.72, 0.58, _dark, 0.04);
        for (var _s = -1; _s <= 1; _s += 2) { _m.box(_s * 0.19 - 0.09, -0.68, -0.62, _s * 0.19 + 0.09, -0.46, 0.05, _c, 0); _m.box(_s * 0.19 - 0.09, 0.40, -0.55, _s * 0.19 + 0.09, 0.62, 0.05, _c, 0); _m.ball(_s * 0.19, 1.0, 1.32, 0.05, #2a2230, 6, 5, true); }
        _m.box(-0.33, -0.25, 0.30, 0.33, 0.25, 0.70, _coats[(_k + 3) mod 8], 0.06);
        array_push(horses, model(_m));
    }
    _m = new JbMesh();
    static _greens = [ #59ad58, #7cc05c, #3f9a63, #96cc62];
    for (var _i = 0; _i < 26; _i++) { var _a = _i * 360 / 26 + 6 * jb_chance(_i), _r = 9.5 + 5 * jb_chance(_i, 1); if (dsin(_a) < 0.55) _m.tree(dcos(_a) * _r, dsin(_a) * _r, 0, 1.9 + 1.2 * jb_chance(_i, 2), _greens[_i & 3], _i mod 3 == 0, _i * 60); }
    static _balloons = [ #e4523f, #ffd257, #4fa3e0, #7cc05c, #f28fb0];
    for (var _i = 0; _i < 10; _i++) { var _a = _i * 36 + 10; if (dsin(_a) > 0.7) continue; var _x = dcos(_a) * 7.4, _y = dsin(_a) * 7.4; _m.tube(_x, _y, 0, 2.6, 0.02, 0.02, c_white, 5, 0, false); _m.kind = JB_SMOOTH; _m.ball(_x, _y, 3.1, 0.55, _balloons[_i mod 5], 14, 9, true, 1.15); _m.kind = JB_MATT; }
    array_push(meshes, _m.finish());
    photo = -1;     // what the camera saw
    card = -1;
    card_of = -1;

    begin_run = function(_jobs) { taken = 0; now = 0; saved = [-9, -9, -9]; };
    // `live` is the picture on the screen
    work = function(_now, _dt, _jobs)
    {
        now = _now;
        if (taken < 3 && _now >= FLASH[taken] && surface_exists(live))
        {
            var _k = taken++, _me = self;
            if (!surface_exists(photo)) photo = surface_create(PHOTO_W, PHOTO_H);
            surface_set_target(photo);
            gpu_set_blendenable(false);
            draw_surface_stretched(live, 0, 0, PHOTO_W, PHOTO_H);
            gpu_set_blendenable(true);
            surface_reset_target();
            if (_jobs)
            {
                jobs_file_write("race_jobs.png", jobs_image_encode_png(jobs_source_surface(photo), PHOTO_W, PHOTO_H, 6), method({ me: _me, k: _k }, function(_job, _status) { if (_status == JobsStatus.Done) me.saved[k] = me.now; }));
            }
            else { surface_save(photo, "race_gml.png"); saved[_k] = _now; }
        }
        return { clock: _now, taken: taken, saved: [saved[0], saved[1], saved[2]] };
    };
    show = function(_snap)
    {
        snap = _snap;
        // the last photo that is ready, painted again from its moment
        var _k = -1;
        for (var _i = 0; _i < 3; _i++) if (_snap.saved[_i] >= 0) _k = _i;
        if (_k >= 0 && (_k != card_of || !surface_exists(card)))
        {
            if (!surface_exists(card)) card = surface_create(480, 540);
            var _now = clock;
            clock = FLASH[_k];
            paint(card, 480, 540);
            clock = _now;
        }
        card_of = _k;
    };
    solid = function()
    {
        meshes[0].draw();
        meshes[1].draw();
        meshes[2].draw();
        var _turn = clock * 38;
        put(top, 0, 0, 0, _turn);
        for (var _i = 0; _i < 8; _i++) put(horses[_i], dcos(_i * 45 + _turn) * 3.9, dsin(_i * 45 + _turn) * 3.9, 1.65 + 0.42 * dsin(clock * 150 + _i * 135), _i * 45 + _turn, 1.08);
    };
    over = function(_w, _h)
    {
        for (var _i = 0; _i < snap.taken; _i++)
        {
            // the flash
            var _a = 1 - (clock - FLASH[_i]) / 0.35;
            if (_a > 0) { draw_set_alpha(0.85 * min(1, _a)); draw_set_colour(c_white); draw_rectangle(0, 0, _w, _h, false); draw_set_alpha(1); }
        }
        if (card_of < 0 || !surface_exists(card)) return;
        var _age = clock - snap.saved[card_of], _in = jb_ease(_age / 0.45), _s = _w / 960 * 0.60, _out = jb_ease((_age - 2.1) / 0.4);
        var _x = lerp(_w * 1.45, _w * 0.77, _in) + _out * _w * 0.8, _y = _h * 0.79, _turn = lerp(-40, -7, _in), _cw = 480 * _s, _ch = 540 * _s, _e = 22 * _s;
        // a white card with a soft shadow
        gpu_set_texfilter(true);
        for (var _i = 0; _i < 8; _i++)
        {
            draw_set_alpha(0.055);
            draw_set_colour(#3a2030);
            __turned(_x + 10 * _s, _y + 16 * _s, _cw + _e * 2 + _i * 7 * _s, _ch + _e * 5 + _i * 7 * _s, _turn);
        }
        draw_set_alpha(1);
        draw_set_colour(#fffdf8);
        __turned(_x, _y, _cw + _e * 2, _ch + _e * 5, _turn);
        var _dx = -_cw / 2, _dy = -_ch / 2 - _e * 1.5;
        draw_surface_ext(card, _x + _dx * dcos(_turn) + _dy * dsin(_turn), _y - _dx * dsin(_turn) + _dy * dcos(_turn), _s, _s, _turn, c_white, 1);
        gpu_set_texfilter(false);
    };
    static __turned = function(_x, _y, _w, _h, _turn)
    {
        var _ax = lengthdir_x(_w / 2, _turn), _ay = lengthdir_y(_w / 2, _turn), _bx = lengthdir_x(_h / 2, _turn - 90), _by = lengthdir_y(_h / 2, _turn - 90);
        draw_primitive_begin(pr_trianglestrip);
        draw_vertex(_x - _ax - _bx, _y - _ay - _by);
        draw_vertex(_x + _ax - _bx, _y + _ay - _by);
        draw_vertex(_x - _ax + _bx, _y - _ay + _by);
        draw_vertex(_x + _ax + _bx, _y + _ay + _by);
        draw_primitive_end();
    };
    live = -1;
    view = function(_t) { return [2.2 * dsin(_t * 20), 21, 7.6 - _t * 0.12, 0, 0, 3.0]; };
    stage.fov = 38;
    stage.half = 17;
    stage.haze = [50, 260];
    stage.lens_most = 0.007;
    stage.low = [1.02, 0.84, 0.74];
    stage.high = [0.50, 0.68, 0.94];
    close = function()
    {
        if (surface_exists(photo)) surface_free(photo);
        if (surface_exists(card)) surface_free(card);
        if (file_exists("race_gml.png")) file_delete("race_gml.png");
        if (file_exists("race_jobs.png")) file_delete("race_jobs.png");
    };
}

// ---------------------------------------------------------------------------------------------------------------------
// 6. Sheets of paper around moving shapes: the distance to the nearest shape for every cell, every frame
// ---------------------------------------------------------------------------------------------------------------------
function JbRaceSheets() : JbRaceScene("Distances for every cell", "a loop over the cells", "jobs_grid_distance_field", 9) constructor
{
    wide = os_browser == browser_not_a_browser ? 288 : 144;
    high = wide * 9 div 8;
    mask = -1;
    sheet = -1;
    cells = buffer_create(wide * high * 4, buffer_fixed, 1); // the picture of the shapes: 4 bytes per cell
    field = buffer_create(wide * high * 4, buffer_fixed, 4);
    /// A job for one byte per cell, and one for the distances
    measure = function() { return jobs_grid_distance_field(jobs_math_multi([jobs_source(cells)], "c:u32", "v = c mod 256", "v:u8"), wide, high, 128); };
    /// The shapes at a moment
    shapes = function(_t)
    {
        if (!surface_exists(mask)) mask = surface_create(wide, high);
        surface_set_target(mask);
        draw_clear_alpha(c_black, 1);
        draw_set_colour(c_white);
        var _u = wide / 288, _cx = wide / 2, _cy = high / 2;
        for (var _i = 0; _i < 7; _i++)
        {
            var _a = _i * 360 / 7 + _t * 34, _r = (78 + 38 * dsin(_t * 62 + _i * 103)) * _u;
            draw_circle(_cx + dcos(_a) * _r, _cy + dsin(_a) * _r * 1.12, (13 + 5 * dsin(_t * 90 + _i * 70)) * _u, false);
        }
        // a flower in the middle
        for (var _i = 0; _i < 90; _i++)
        {
            var _a = _i * 4, _b = _a + 4, _ra = (30 + 10 * dcos(_a * 5 + _t * 60)) * _u, _rb = (30 + 10 * dcos(_b * 5 + _t * 60)) * _u, _w = _t * -28;
            draw_triangle(_cx, _cy, _cx + dcos(_a + _w) * _ra, _cy + dsin(_a + _w) * _ra, _cx + dcos(_b + _w) * _rb, _cy + dsin(_b + _w) * _rb, false);
        }
        surface_reset_target();
        buffer_get_surface(cells, mask, 0);
    };
    /// In GML: two passes with steps of 1 and 1.414, for the outside and the inside
    static spread = function()
    {
        var _w = wide, _h = high, _n = _w * _h, _b = cells, _out = field, _d = array_create(_n, 0);
        for (var _side = 0; _side < 2; _side++)
        {
            for (var _i = 0; _i < _n; _i++) _d[_i] = (buffer_peek(_b, _i * 4, buffer_u8) > 127) == (_side == 0) ? 0 : 9999;
            for (var _y = 1; _y < _h; _y++) for (var _x = 1; _x < _w - 1; _x++)
            {
                var _i = _y * _w + _x, _v = _d[_i];
                if (_v == 0) continue;
                _d[_i] = min(_v, _d[_i - 1] + 1, _d[_i - _w] + 1, _d[_i - _w - 1] + 1.414, _d[_i - _w + 1] + 1.414);
            }
            for (var _y = _h - 2; _y >= 0; _y--) for (var _x = _w - 2; _x > 0; _x--)
            {
                var _i = _y * _w + _x, _v = _d[_i];
                if (_v == 0) continue;
                _d[_i] = min(_v, _d[_i + 1] + 1, _d[_i + _w] + 1, _d[_i + _w + 1] + 1.414, _d[_i + _w - 1] + 1.414);
            }
            for (var _i = 0; _i < _n; _i++) if (_d[_i] > 0) buffer_poke(_out, _i * 4, buffer_f32, _side == 0 ? _d[_i] : -_d[_i]);
        }
    };
    begin_run = function(_jobs) { job = 0; made = 0; ready = 0; };
    end_run = function() { if (job > 0) { jobs_wait(job, 2000); jobs_destroy(job); } job = 0; };
    work = function(_now, _dt, _jobs)
    {
        if (_jobs)
        {
            if (job > 0 && jobs_is_finished(job)) { jobs_data_to_buffer(job, 0, -1, field, 0); jobs_destroy(job); job = 0; ready = made; }
            if (job <= 0) { shapes(_now); made = _now; job = measure(); jobs_keep(job); }
        }
        else { shapes(_now); spread(); ready = _now; }
        return { clock: ready };
    };
    show = function(_snap)
    {
        // the field of that moment once more, for both sides by a job
        shapes(_snap.clock);
        var _job = measure();
        jobs_keep(_job);
        jobs_wait(_job, 5000);
        var _b = jobs_result_buffer(_job);
        jobs_destroy(_job);
        if (!surface_exists(sheet)) sheet = surface_create(wide, high, surface_r32float);
        buffer_set_surface(_b, sheet, 0);
        buffer_delete(_b);
    };
    paint = function(_target, _w, _h)
    {
        surface_set_target(_target);
        gpu_set_blendenable(false);
        gpu_set_texfilter(false);
        shader_set(shd_jb_layers);
        shader_set_uniform_f(shader_get_uniform(shd_jb_layers, "u_size"), wide, high, clock, 11 * wide / 288);
        draw_surface_stretched(sheet, 0, 0, _w, _h);
        shader_reset();
        gpu_set_blendenable(true);
        surface_reset_target();
    };
    close = function()
    {
        buffer_delete(cells);
        buffer_delete(field);
        if (surface_exists(mask)) surface_free(mask);
        if (surface_exists(sheet)) surface_free(sheet);
    };
}

// ---------------------------------------------------------------------------------------------------------------------
// The page
// ---------------------------------------------------------------------------------------------------------------------
function DemoRace() constructor
{
    title = "";
    help = "";
    auto = false;
    done = false;      // the self-test has seen every scene
    kinds = [JbRaceSave, JbRaceChicks, JbRaceLeaves, JbRaceDrive, JbRacePhoto, JbRaceSheets];
    which = 0;
    scene = undefined;
    runs = [];
    phase = 0;          // 0 the game without jobs, 1 with jobs, 2 both recordings side by side
    warm = 0;
    began = 0;
    last = 0;
    clock = 0;
    sides = [-1, -1];
    shown = [-1, -1];
    picture = -1;
    wide = 1280;
    high = 720;
    fine = 1;
    shots = 0;
    shot = 0;
    apart = 1;
    at_most = 0;        // seconds; 0: as long as the scene is
    good = new JbStage().good;

    // a film: GMJOBS_FILM="scene;first second;pictures;pictures apart;wide;high;dots", pictures go to the folder race
    film = os_browser == browser_not_a_browser ? environment_get_variable("GMJOBS_FILM") : "";
    if (film != "")
    {
        var _p = string_split(film, ";");
        which = real(_p[0]);
        clock = real(_p[1]);
        shots = real(_p[2]);
        apart = real(_p[3]);
        wide = real(_p[4]);
        high = real(_p[5]);
        fine = real(_p[6]);
    }

    static forget = function()
    {
        for (var _i = 0; _i < array_length(runs); _i++) for (var _k = 0; _k < array_length(runs[_i].snaps); _k++) scene.forget(runs[_i].snaps[_k]);
        runs = [];
    };
    static open = function(_k)
    {
        if (scene != undefined) { if (phase < 2 && warm > 0) scene.end_run(); forget(); scene.clean(); }
        which = (_k + array_length(kinds)) mod array_length(kinds);
        var _make = kinds[which];
        scene = new _make();
        phase = 0;
        warm = 0;
        shown = [-1, -1];
    };
    static canvas = function(_s, _w, _h)
    {
        if (surface_exists(_s) && surface_get_width(_s) != _w) surface_free(_s);
        return surface_exists(_s) ? _s : surface_create(_w, _h);
    };

    static step = function()
    {
        if (!good) return;
        if (scene == undefined) open(which);
        if (film == "" && !auto)
        {
            var _x = device_mouse_x_to_gui(0), _press = mouse_check_button_pressed(mb_left) && device_mouse_y_to_gui(0) > DEMO_H - 60;
            if (keyboard_check_pressed(vk_left) || (_press && _x < 200)) { open(which - 1); return; }
            if (keyboard_check_pressed(vk_right) || (_press && _x > DEMO_W - 200)) { open(which + 1); return; }
        }
        if (auto) at_most = 0.4;
        if (phase == 2)
        {
            if (auto && clock > 0.3) { if (which + 1 < array_length(kinds)) open(which + 1); else done = true; return; }
            if (film == "") { clock += min(delta_time / 1000000, 0.05); if (clock > runs[0].length && !auto) clock = 0; }
            return;
        }
        if (warm < 20) { warm++; if (warm == 1) scene.begin_run(phase == 1); return; } // everything is loaded and drawn once first
        if (warm == 20)
        {
            warm++;
            began = get_timer();
            last = 0;
            array_push(runs, { times: [], snaps: [], busy: [], length: 0 });
        }
        var _r = runs[phase], _now = (get_timer() - began) / 1000000, _t0 = get_timer();
        array_push(_r.times, _now);
        array_push(_r.snaps, scene.work(_now, _now - last, phase == 1));
        array_push(_r.busy, (get_timer() - _t0) / 1000);
        last = _now;
        if (_now < (at_most > 0 ? at_most : scene.seconds)) return;
        _r.length = _now;
        scene.end_run();
        array_push(_r.times, _now + 1 / 60);
        report(_r, phase == 1);
        phase++;
        warm = 0;
        if (film == "") clock = 0;
    };
    /// The times of a run in one line
    static report = function(_r, _jobs)
    {
        var _n = array_length(_r.times) - 1, _all = [], _late = 0;
        for (var _i = 1; _i < _n; _i++) { var _d = (_r.times[_i] - _r.times[_i - 1]) * 1000; array_push(_all, _d); if (_d > 25) _late++; }
        array_sort(_all, true);
        var _busy = [];
        array_copy(_busy, 0, _r.busy, 0, array_length(_r.busy));
        array_sort(_busy, true);
        var _m = array_length(_all);
        _r.fact = _m == 0 ? "" : $"{_n} frames, {string_format(_n / _r.length, 1, 1)} per second, middle {string_format(_all[_m div 2], 1, 1)} ms, longest {string_format(_all[_m - 1], 1, 1)} ms, {_late} over 25 ms; the work: middle {string_format(_busy[array_length(_busy) div 2], 1, 2)} ms, longest {string_format(_busy[array_length(_busy) - 1], 1, 2)} ms";
        show_debug_message($"JB RACE film: {scene.title}, {_jobs ? "jobs" : "GML"}: {_r.fact}");
    };
    /// The frame that was on the screen at a moment: a frame appears when the next one begins
    static pick = function(_r, _t)
    {
        var _n = array_length(_r.snaps), _best = 0;
        for (var _i = 0; _i < _n; _i++) { if (_r.times[_i + 1] > _t) break; _best = _i; }
        return _best;
    };

    static draw = function()
    {
        if (!good) { demo_text(40, 120, "This page needs a graphics card with floating point pictures."); return; }
        if (scene == undefined) return;
        var _w = wide div 2, _h = high;
        // a game that is measured draws smaller pictures, so that the graphics card is not what it waits for
        if (phase < 2) { _w = 640; _h = 720; }
        scene.stage.fine = phase == 2 ? fine : 1;
        for (var _i = 0; _i < 2; _i++) sides[_i] = canvas(sides[_i], _w, _h);
        if (phase < 2)
        {
            var _r = array_length(runs) > phase ? runs[phase] : undefined, _n = _r == undefined ? 0 : array_length(_r.snaps);
            if (_n > 0) scene.draw(sides[phase], _w, _h, _r.snaps[_n - 1]);
            else if (warm > 0)
            {
                var _first = scene.work(0, 0, phase == 1); // also loads what the work needs
                scene.draw(sides[phase], _w, _h, _first);
                scene.forget(_first);
                scene.end_run();
                scene.begin_run(phase == 1);
            }
            if (variable_struct_exists(scene, "live")) scene.live = sides[phase];
            shown = [-1, -1];
        }
        else for (var _i = 0; _i < 2; _i++)
        {
            var _k = pick(runs[_i], clock);
            if (_k == shown[_i]) continue;
            shown[_i] = _k;
            scene.draw(sides[_i], _w, _h, runs[_i].snaps[_k]);
        }
        if (!surface_exists(picture)) picture = surface_create(wide, high);
        surface_set_target(picture);
        draw_clear_alpha(#fffdf6, 1);
        gpu_set_blendenable(false);
        if (phase < 2) draw_surface_stretched(sides[phase], wide div 4, 0, wide div 2, high);
        else { draw_surface(sides[0], 0, 0); draw_surface(sides[1], _w, 0); }
        gpu_set_blendenable(true);
        if (phase == 2) { draw_set_colour(#fffdf6); draw_rectangle(_w - 2, 0, _w + 1, high, false); }
        surface_reset_target();
        gpu_set_texfilter(true);
        gpu_set_blendenable(false);
        draw_surface_stretched(picture, 0, 44, DEMO_W, DEMO_H - 44);
        gpu_set_blendenable(true);
        gpu_set_texfilter(false);
        if (film != "")
        {
            if (phase < 2) return;
            surface_save(picture, "race/" + string_replace_all(string_format(shot, 4, 0), " ", "0") + ".png");
            clock += apart / 60;
            if (++shot >= shots) game_end();
            return;
        }
        // words
        draw_set_alpha(0.55);
        draw_set_colour(c_black);
        draw_rectangle(0, 44, DEMO_W, 118, false);
        draw_rectangle(0, DEMO_H - 44, DEMO_W, DEMO_H, false);
        draw_set_alpha(1);
        demo_text(24, 52, scene.title, c_white, 1.4);
        demo_text(24, DEMO_H - 32, "< Before", #f2cc8f);
        demo_text(DEMO_W - 90, DEMO_H - 32, "Next >", #f2cc8f);
        if (phase < 2) demo_text(24, 84, (phase == 0 ? "Played without jobs: " + scene.slow : "Played with jobs: " + scene.quick) + "   ...then both side by side", #9fb3c8);
        else
        {
            demo_text(24, 84, "GML: " + scene.slow, #e07a5f);
            demo_text(664, 84, "Jobs: " + scene.quick, #81b29a);
            demo_text(140, DEMO_H - 32, words(runs[0]), #e07a5f, 0.9);
            demo_text(664, DEMO_H - 32, words(runs[1]), #81b29a, 0.9);
        }
    };
    static words = function(_r) { var _p = string_pos(";", _r.fact); return _p > 0 ? string_copy(_r.fact, 1, _p - 1) : _r.fact; };

    static clean = function()
    {
        if (scene != undefined) { if (phase < 2 && warm > 0) scene.end_run(); forget(); scene.clean(); }
        for (var _i = 0; _i < 2; _i++) if (surface_exists(sides[_i])) surface_free(sides[_i]);
        if (surface_exists(picture)) surface_free(picture);
    };
}
