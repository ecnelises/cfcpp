"""Run generated self-checking test rows. Each program returns the first bad row, starting at one."""
from itertools import product
import json
import subprocess

from conformance.runner.snapshot import snapshot_tools


def freeze(args, directory):
    binary, artifacts = snapshot_tools(args.compiler.parent, directory, driver=args.compiler)
    args.compiler = binary / 'cfcpp'
    return artifacts


def run_batch(args, path, source, start, rows, stats, steps=16000000):
    path.write_text(source, encoding='ascii')
    for level, engine in product(('0', '2'), ('vm', 'native') if args.native else ('vm',)):
        cmd = [args.compiler, f'-std=c++{args.standard}', '-O' + level]
        exe = path.with_suffix('')
        if engine == 'vm':
            cmd.extend(['--run', '--json', f'--steps={steps}'])
        else:
            cmd.extend(['-o', exe])
        p = subprocess.run([*cmd, path], capture_output=True, timeout=args.timeout)
        if p.returncode or p.stderr:
            raise SystemExit(f'{engine} -O{level} batch {start} failed: '
                             f'{p.returncode} {p.stderr[:1200]!r} {p.stdout[:200]!r}')
        if engine == 'vm':
            report = json.loads(p.stdout)
            if report['stdout'] or report['stderr'] or report['standard'] != 'c++' + args.standard:
                raise SystemExit(f'unexpected VM output {report!r}')
            index = report['result']
        else:
            p = subprocess.run([exe], capture_output=True, timeout=args.timeout)
            if p.stdout or p.stderr:
                raise SystemExit(f'unexpected native output {p.stdout!r} {p.stderr!r}')
            index = p.returncode
        if not isinstance(index, int) or isinstance(index, bool):
            raise SystemExit(f'{engine} -O{level} malformed exit index: {index!r}')
        if index:
            bad = rows[index - 1] if 0 < index <= len(rows) else 'unexpected exit'
            raise SystemExit(f'{engine} -O{level} case {start + index - 1} ({index}) {bad}')
        stats[engine + '-O' + level] += len(rows)
