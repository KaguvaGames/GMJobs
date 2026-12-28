"""Writes the demo's .yy files and GMJobs.yyp by hand (never gm-cli resourcetool): python tools/gen_demo_yy.py"""
import os, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
G = os.path.join(ROOT, 'source', 'GMJobs_gml')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from demo_templates import *

# event file -> (number, type)
EV = {"Create_0": (0, 0), "Step_0": (0, 3), "Draw_64": (64, 8), "Draw_75": (75, 8)}
d = os.path.join(G, 'objects', 'obj_jb_app')
write(os.path.join(d, 'obj_jb_app.yy'), object_yy('obj_jb_app', [EV[f[:-4]] for f in sorted(os.listdir(d)) if f.endswith('.gml')], None))
SCRIPTS = ["scr_jb_demo", "scr_jb_million", "scr_jb_tests", "scr_jb_bench"]
for s in SCRIPTS:
    write(os.path.join(G, 'scripts', s, s + '.yy'), script_yy(s))
write(os.path.join(G, 'rooms', 'rm_jb_demo', 'rm_jb_demo.yy'), room_yy('rm_jb_demo', ['obj_jb_app']))

res = [("ExtensionCore", "extensions/ExtensionCore/ExtensionCore.yy"), ("GMJobs", "extensions/GMJobs/GMJobs.yy")]
res += [(s, f"scripts/{s}/{s}.yy") for s in ["ExtensionCore_api", "ExtensionCore_exports", "GMJobs_API", "GMJobs_Tools"] + SCRIPTS]
res += [("obj_jb_app", "objects/obj_jb_app/obj_jb_app.yy"), ("rm_jb_demo", "rooms/rm_jb_demo/rm_jb_demo.yy")]
res += [(s, f"shaders/{s}/{s}.yy") for s in ("shd_jb_blur", "shd_jb_light")] # their files are written by hand
write(os.path.join(G, 'GMJobs.yyp'), project_yy('GMJobs', res, ['rm_jb_demo'], ['gmjobs_test.json']))
print('ok', len(res), 'resources')
