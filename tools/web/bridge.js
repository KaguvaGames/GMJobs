/* GMJobs for HTML5: the C++ of the native platforms compiled to WebAssembly, plus this glue.
 * Made by tools/web/make_web.py: edit tools/web/bridge.js or the C++ sources, not GMJobs.js.
 *
 * Big jobs run in Web Workers, each with its own copy of the module: data is copied to them and back, so no special server
 * headers are needed (WebAssembly threads would need them). Small jobs, and all jobs where workers are not allowed, run in
 * slices of a few milliseconds per frame on the game's thread.
 *
 * GameMaker's functions pass numbers, strings, and ArrayBuffers (buffer_get_address). Numbers go straight in. Arguments
 * packed by extgen are copied into WebAssembly's memory, results out of it. For the game's own buffers the C++ says which
 * bytes it reads and writes (gmj_reading, gmj_written).
 *
 * Contains miniz 3.0.2, Copyright 2013-2014 RAD Game Tools and Valve Software, Copyright 2010-2014 Rich Geldreich and Tenacious
 * Software LLC, MIT License (the full text is in the extension's LICENSE).
 */
var GMJobs_wasm = (function () {
    'use strict';
    var RET = 1024; // bytes copied back for a returned struct: more than the largest one
    var E = null, u8 = null, dv = null, error = '';
    var events = 0, eventsSize = 0;
    var args = 0, argsSize = 0, ret = 0, texts = [];
    var pool = [], queued = 0; // [address, capacity, ArrayBuffer, size] for each buffer of the coming call
    var enc = new TextEncoder(), dec = new TextDecoder('utf-8');
    var compiled = null; // the module, for the workers

    function mem() {
        if (u8 === null || u8.buffer !== E.memory.buffer) { u8 = new Uint8Array(E.memory.buffer); dv = new DataView(E.memory.buffer); }
        return u8;
    }
    function find(p) {
        for (var i = 0; i < queued; i++) { var r = pool[i]; if (p >= r[0] && p <= r[0] + r[3]) return r; }
        return null;
    }
    function string(p) {
        var m = mem(), e = p;
        while (m[e] !== 0) e++;
        return e === p ? '' : dec.decode(m.subarray(p, e));
    }
    // What the module needs from JavaScript. Workers get this function as text: it may not use anything from outside
    function runtime(memory, hooks) {
        var dec = new TextDecoder('utf-8');
        function clock() { return typeof performance !== 'undefined' ? performance.now() : Date.now(); }
        var known = {
            emscripten_get_now: clock,
            clock_time_get: function (id, precision, out) { new DataView(memory()).setBigUint64(out, BigInt(Math.round(clock() * 1e6)), true); return 0; },
            fd_write: function (fd, iov, n, out) {
                var m = memory(), dv = new DataView(m), s = '', total = 0;
                for (var i = 0; i < n; i++) { var p = dv.getUint32(iov + i * 8, true), l = dv.getUint32(iov + i * 8 + 4, true); s += dec.decode(new Uint8Array(m, p, l)); total += l; }
                dv.setUint32(out, total, true); if (s.trim() !== '') console.log('GMJobs: ' + s); return 0;
            },
            proc_exit: function (c) { throw new Error('GMJobs: the WebAssembly module stopped with code ' + c); }
        };
        for (var k in hooks) known[k] = hooks[k];
        // Everything else the C library names (files, environment...) is never used: 52 is "not supported"
        return function (module) {
            var o = {};
            WebAssembly.Module.imports(module).forEach(function (i) {
                if (!o[i.module]) o[i.module] = {};
                if (i.kind === 'function') o[i.module][i.name] = known[i.name] || function () { return 52; };
            });
            return o;
        };
    }
    // The whole program of a worker, also as text
    function workerMain(runtime) {
        'use strict';
        var E = null;
        onmessage = function (event) {
            var d = event.data;
            if (d.module) {
                E = new WebAssembly.Instance(d.module, runtime(function () { return E.memory.buffer; }, {})(d.module)).exports;
                if (E._initialize) E._initialize();
                postMessage({ ready: true });
                return;
            }
            try {
                var p = E.malloc(d.buffer.byteLength);
                if (!p) throw new Error('not enough memory');
                new Uint8Array(E.memory.buffer).set(new Uint8Array(d.buffer), p);
                E.gmj_worker_begin(p);
                E.free(p);
                while (!E.gmj_worker_step(50)) postMessage({ attempt: d.attempt, progress: E.gmj_worker_progress() });
                var r = new Uint32Array(E.memory.buffer, E.gmj_worker_result(), 4), all = new Uint8Array(r[1] + r[3]);
                all.set(new Uint8Array(E.memory.buffer, r[0], r[1]), 0);
                all.set(new Uint8Array(E.memory.buffer, r[2], r[3]), r[1]);
                E.gmj_worker_free();
                postMessage({ attempt: d.attempt, buffer: all.buffer }, [all.buffer]);
            } catch (e) { postMessage({ attempt: d.attempt, broken: String(e) }); }
        };
    }

    // --- workers, on the game's side
    var workers = [], slots = 0, impossible = false, url = null; // a worker: { w, attempt (0 = idle), ready }
    function cores() { return typeof navigator !== 'undefined' && navigator.hardwareConcurrency || 2; }
    function drop(x) {
        var i = workers.indexOf(x);
        if (i >= 0) workers.splice(i, 1);
        x.w.onmessage = x.w.onerror = null;
        x.w.terminate();
    }
    function setSlots(want) {
        if (impossible || compiled === null || typeof Worker === 'undefined' || typeof Blob === 'undefined' || typeof URL === 'undefined' || !URL.createObjectURL) return 0;
        slots = want < 0 ? Math.max(1, Math.min(4, cores() - 1)) : Math.min(want, 16);
        workers.filter(function (x) { return !x.attempt; }).slice(slots).forEach(drop);
        return slots;
    }
    function give(ptr, n, f) { // calls f(address) with the bytes of an ArrayBuffer in WebAssembly's memory
        var p = E.malloc(n || 1);
        if (!p) { f(0, 0); return; }
        mem().set(new Uint8Array(ptr, 0, n), p);
        f(p, n);
        E.free(p);
    }
    function noWorkers(why) {
        if (!impossible) console.warn('GMJobs: no Web Workers here (' + why + '): jobs run in slices on the game\'s thread');
        impossible = true; slots = 0;
        E.gmj_no_workers();
        workers.slice().forEach(function (x) { var a = x.attempt; drop(x); if (a) E.gmj_remote_done(a, 0, 0); });
    }
    function newWorker() {
        if (url === null) url = URL.createObjectURL(new Blob(['(' + workerMain + ')(' + runtime + ');'], { type: 'text/javascript' }));
        var x = { w: new Worker(url), attempt: 0, ready: false };
        x.w.onmessage = function (event) {
            var d = event.data;
            if (d.ready) { x.ready = true; return; }
            if (d.attempt !== x.attempt) return;
            if (d.progress !== undefined) { E.gmj_remote_progress(d.attempt, d.progress); return; }
            x.attempt = 0;
            if (d.broken) { console.warn('GMJobs: a Web Worker failed (' + d.broken + '): its job starts again on the game\'s thread'); drop(x); E.gmj_remote_done(d.attempt, 0, 0); return; }
            give(d.buffer, d.buffer.byteLength, function (p, n) { E.gmj_remote_done(d.attempt, p, n); });
            if (workers.length > slots && !x.attempt) drop(x);
        };
        x.w.onerror = function (event) {
            if (event.preventDefault) event.preventDefault();
            if (!x.ready) { noWorkers(event.message || 'blocked'); return; }
            var a = x.attempt; drop(x); if (a) E.gmj_remote_done(a, 0, 0);
        };
        x.w.postMessage({ module: compiled });
        workers.push(x);
        return x;
    }
    function remoteStart(attempt, head, headBytes, parts, count) {
        try {
            var x = workers.filter(function (y) { return !y.attempt; })[0] || newWorker();
            var m = mem(), size = headBytes, i, at;
            for (i = 0; i < count; i++) size += dv.getUint32(parts + i * 8 + 4, true);
            var all = new Uint8Array(size);
            all.set(m.subarray(head, head + headBytes), 0);
            for (i = 0, at = headBytes; i < count; i++) {
                var p = dv.getUint32(parts + i * 8, true), n = dv.getUint32(parts + i * 8 + 4, true);
                all.set(m.subarray(p, p + n), at); at += n;
            }
            x.attempt = attempt;
            x.w.postMessage({ attempt: attempt, buffer: all.buffer }, [all.buffer]);
        } catch (e) {
            // not from inside this call: the C++ is in the middle of starting the job
            setTimeout(function () { noWorkers(String(e)); E.gmj_remote_done(attempt, 0, 0); }, 0);
        }
    }
    function fetchFile(attempt, name) {
        var path = string(name), gone = function (code) { E.gmj_file_done(attempt, 0, 0, code); };
        // included files are in html5game/; addresses stay as they are
        if (!/^([a-z][a-z0-9+.-]*:|\/|html5game\/)/i.test(path)) path = 'html5game/' + path.split('/').map(encodeURIComponent).join('/');
        fetch(path).then(function (r) {
            if (!r.ok) { gone(r.status === 404 || r.status === 403 ? -6 : -7); return; }
            return r.arrayBuffer().then(function (b) {
                give(b, b.byteLength, function (p, n) { if (p) E.gmj_file_done(attempt, p, n, 0); else gone(-3); });
            });
        }).catch(function () { gone(-7); });
    }

    var imports = runtime(function () { return E.memory.buffer; }, {
        gmj_reading: function (p, n) { var r = find(p); if (r) mem().set(new Uint8Array(r[2], p - r[0], n), p); },
        gmj_written: function (p, n) { var r = find(p); if (r) new Uint8Array(r[2], p - r[0], n).set(mem().subarray(p, p + n)); },
        emscripten_notify_memory_growth: function () { u8 = null; },
        gmj_slots: setSlots,
        gmj_cores: cores,
        gmj_remote_start: remoteStart,
        gmj_remote_cancel: function (attempt) { workers.filter(function (x) { return x.attempt === attempt; }).forEach(drop); },
        gmj_fetch: fetchFile
    });
    function start(instance) {
        E = instance.exports;
        if (E._initialize) E._initialize();
        ret = E.malloc(8192);
    }
    function bytes(b64) {
        var s = atob(b64), b = new Uint8Array(s.length);
        for (var i = 0; i < s.length; i++) b[i] = s.charCodeAt(i);
        return b;
    }
    // Raw deflate (RFC 1951). The browser's own DecompressionStream can't be waited for, and the game starts right away
    function inflate(src, size) {
        var out = new Uint8Array(size), o = 0, i = 0, hold = 0, have = 0;
        function bits(n) {
            while (have < n) { hold |= src[i++] << have; have += 8; }
            var v = hold & ((1 << n) - 1);
            hold >>>= n; have -= n;
            return v;
        }
        function tree(lengths) {
            var count = new Uint16Array(16), next = new Uint16Array(16), symbols = new Uint16Array(lengths.length), k;
            for (k = 0; k < lengths.length; k++) count[lengths[k]]++;
            count[0] = 0;
            for (k = 1; k < 16; k++) next[k] = next[k - 1] + count[k - 1];
            for (k = 0; k < lengths.length; k++) if (lengths[k]) symbols[next[lengths[k]]++] = k;
            return { count: count, symbols: symbols };
        }
        function symbol(t) {
            var code = 0, first = 0, index = 0;
            for (var n = 1; n < 16; n++) {
                if (have === 0) { hold = src[i++]; have = 8; }
                code |= hold & 1; hold >>>= 1; have--;
                var c = t.count[n];
                if (code - c < first) return t.symbols[index + code - first];
                index += c; first = (first + c) << 1; code <<= 1;
            }
            throw new Error('damaged data');
        }
        var lenBase = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258];
        var lenBits = [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0];
        var order = [16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15];
        var last, type, lit, dist, k;
        do {
            last = bits(1); type = bits(2);
            if (type === 0) {
                hold = have = 0;
                var n = src[i] | src[i + 1] << 8; i += 4;
                out.set(src.subarray(i, i + n), o); o += n; i += n;
                continue;
            }
            if (type === 1) {
                var f = new Uint8Array(288);
                f.fill(8, 0, 144); f.fill(9, 144, 256); f.fill(7, 256, 280); f.fill(8, 280, 288);
                lit = tree(f); dist = tree(new Uint8Array(30).fill(5));
            } else {
                var nl = bits(5) + 257, nd = bits(5) + 1, nc = bits(4) + 4, cl = new Uint8Array(19), all = new Uint8Array(nl + nd);
                for (k = 0; k < nc; k++) cl[order[k]] = bits(3);
                var ct = tree(cl);
                for (k = 0; k < nl + nd;) {
                    var s = symbol(ct);
                    if (s < 16) all[k++] = s;
                    else { var v = s === 16 ? all[k - 1] : 0, r = s === 16 ? 3 + bits(2) : s === 17 ? 3 + bits(3) : 11 + bits(7); while (r--) all[k++] = v; }
                }
                lit = tree(all.subarray(0, nl)); dist = tree(all.subarray(nl));
            }
            for (;;) {
                var y = symbol(lit);
                if (y < 256) { out[o++] = y; continue; }
                if (y === 256) break;
                var len = lenBase[y - 257] + bits(lenBits[y - 257]), d = symbol(dist);
                var eb = d < 4 ? 0 : (d >> 1) - 1, back = d < 4 ? d + 1 : ((2 + (d & 1)) << eb) + 1 + bits(eb);
                while (len--) { out[o] = out[o - back]; o++; }
            }
        } while (!last);
        if (o !== size) throw new Error('damaged data');
        return out;
    }
    function failed(e) { error = String(e); console.error('GMJobs: WebAssembly did not start (' + error + '). It needs a browser of 2023 or later.'); }
    function load(b64, size) {
        if (typeof WebAssembly === 'undefined') { failed('no WebAssembly'); return; }
        var code;
        try { code = inflate(bytes(b64), size); } catch (e) { failed(e); return; }
        try {
            var m = new WebAssembly.Module(code);
            compiled = m;
            start(new WebAssembly.Instance(m, imports(m)));
        } catch (e) {
            // Some browsers refuse to compile on the main thread: jobs_is_ready() turns true a moment later
            WebAssembly.compile(code).then(function (m) { compiled = m; return WebAssembly.instantiate(m, imports(m)).then(start); }).catch(failed);
        }
    }

    return {
        load: load,
        // GameMaker's numbers; an instance id or another reference is an object here: { type, value }
        num: function (v) { return typeof v === 'number' ? v : v !== null && typeof v === 'object' && typeof v.value === 'number' ? v.value : Number(v); },
        ready: function () { return E !== null; },
        exports: function () { return E; },
        queue: function (ab, size) {
            if (E === null) return 0;
            size = Math.min(size, ab.byteLength);
            var r = pool[queued];
            if (!r) r = pool[queued] = [0, 0, null, 0];
            if (r[1] < size || r[0] === 0) {
                if (r[0]) E.free(r[0]);
                r[1] = Math.max(size + (size >> 1), 4096);
                r[0] = E.malloc(r[1]);
            }
            r[2] = ab; r[3] = size;
            queued++;
            E.__EXT_NATIVE__GMJobs_queue_buffer(r[0], size);
            return 1;
        },
        // f(args, length[, result, length]): a packed call
        packed: function (f, ab, n, rab, rn) {
            if (argsSize < n || args === 0) { if (args) E.free(args); argsSize = Math.max(n * 2, 4096); args = E.malloc(argsSize); }
            mem().set(new Uint8Array(ab, 0, n), args);
            try {
                var v = rab ? f(args, n, ret, rn) : f(args, n);
                if (rab) this.result(rab, rn);
                return v;
            } finally {
                while (queued > 0) pool[--queued][2] = null;
            }
        },
        // the callbacks that wait: n bytes, or less than 0 when they need a larger buffer
        events: function (ab, size) {
            if (E === null) return 0;
            if (size > eventsSize) { if (events) E.free(events); eventsSize = size; events = E.malloc(size); }
            var n = E.__EXT_NATIVE__GMJobs_invocation_handler(events, size);
            if (n > 0) new Uint8Array(ab, 0, n).set(mem().subarray(events, events + n));
            return n;
        },
        ret: function () { return ret; },
        result: function (ab, n) { n = Math.min(n, RET, ab.byteLength); new Uint8Array(ab, 0, n).set(mem().subarray(ret, ret + n)); },
        string: string,
        // k: which argument it is. Each has memory of its own, so one call can take several texts
        text: function (s, k) {
            var b = enc.encode(s === undefined || s === null ? '' : String(s)), x = texts[k] || (texts[k] = { p: 0, size: 0 });
            if (x.size <= b.length) { if (x.p) E.free(x.p); x.size = b.length * 2 + 64; x.p = E.malloc(x.size); }
            var m = mem(); m.set(b, x.p); m[x.p + b.length] = 0;
            return x.p;
        }
    };
})();

