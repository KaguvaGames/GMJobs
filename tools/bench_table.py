"""Makes docs/BENCHMARK.md from autotest logs: python tools/bench_table.py "Mac mini M1=log.txt" "Windows=log2.txt" ..."""
import pathlib, re, sys

out = ['''# Benchmark: when is a job worth it?

Made by page 6 of the demo (`scr_jb_bench`), in the VM. YYC was not measured: its loops are faster, so its crossovers lie higher.
Each cell has three medians in milliseconds:

1. **GML**: how long the game stands still for the GML loop or the built-in function.
2. **blocks**: how long the game stands still for a job: copying the data in, starting, and copying the result out.
3. **ready**: from the start until the result is copied out, for a game that only waits (`jobs_wait`).

The first crossover is the size from which a job keeps the frame shorter (blocks < GML); the second, from which it is faster even if the
game waits for it at once (ready < GML). Both lie between two measured sizes. All machines had other work to do at the same time, so trust the
sizes to a factor of two or three, not the digits.
''']
for arg in sys.argv[1:]:
    name, path = arg.split('=', 1)
    text = pathlib.Path(path).read_text(encoding='utf-8', errors='replace')
    out.append(f'\n## {name}\n\n| Work | Frame shorter from | Faster from |\n|---|---|---|')
    for t, a, b in re.findall(r'BENCH (.*?): blocks less from (.*?), ready sooner from (.*?);', text):
        out.append(f'| {t} | {a} | {b} |')
    rows = {}
    for r in re.findall(r'ROW (.*?) \| (\d+) \| (.*?) \| (.*?) \| (.*)', text):
        rows.setdefault(r[0], []).append([c.replace(' ms', '').strip() for c in r[1:]])
    for t, rr in rows.items():
        out.append(f'\n{t}\n\n| Size | GML | blocks | ready |\n|---|---|---|---|')
        out += [f'| {int(n):,} | {a} | {b} | {c} |' for n, a, b, c in rr]
p = pathlib.Path(__file__).resolve().parents[1] / 'docs/BENCHMARK.md'
p.write_text('\n'.join(out) + '\n', encoding='utf-8', newline='\n')
