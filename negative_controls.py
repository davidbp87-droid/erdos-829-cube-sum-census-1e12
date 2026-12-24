#!/usr/bin/env python3
"""Negative controls: mutated data must FAIL verify.py; unmutated must PASS."""
import shutil, subprocess, sys, tempfile
from pathlib import Path
HERE = Path(__file__).resolve().parent

def mut_count(root):
    p = root/'data/counts.csv'; lines = p.read_text().splitlines()
    f = lines[-1].split(','); f[4] = str(int(f[4])+1); lines[-1] = ','.join(f)
    p.write_text('\n'.join(lines)+'\n')
def mut_rep(root):
    p = root/'data/list_ge2.txt'; lines = p.read_text().splitlines()
    f = lines[10].split(); f[1] = str(int(f[1])+1); lines[10] = ' '.join(f)
    p.write_text('\n'.join(lines)+'\n')
def mut_delete(root):
    p = root/'data/list_ge2.txt'; lines = p.read_text().splitlines()
    del lines[100]; p.write_text('\n'.join(lines)+'\n')
MUTATIONS = [('count incremented', mut_count), ('representation altered', mut_rep),
             ('list entry deleted', mut_delete)]

def run_case(name, mutate):
    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        shutil.copytree(HERE/'data', root/'data')
        if mutate: mutate(root)
        r = subprocess.run([sys.executable, str(HERE/'verify.py'), str(root)],
                           capture_output=True, text=True)
        ok = (r.returncode == 0) if mutate is None else (r.returncode != 0)
        print(f"{name}: verify exit={r.returncode} -> {'OK' if ok else 'UNEXPECTED'}")
        if not ok:
            print(r.stdout[-2000:], r.stderr[-2000:]); sys.exit(1)

for name, fn in MUTATIONS:
    run_case(name, fn)
run_case('unmutated', None)
print('NEGATIVE CONTROLS PASS')
