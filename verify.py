#!/usr/bin/env python3
"""Independent stdlib verifier for the Erdős #829 census package.

Checks, without trusting the C search code:
 1. counts.csv internal identities (distinct/pairs decomposition) at every
    threshold, and the exact pair count by a direct formula per threshold.
 2. Every entry of data/list_ge2.txt: n strictly increasing, representations
    1<=a<=b, a^3+b^3=n, distinct a values; number of entries and of
    2-/3-representation entries match counts.csv at 10^12.
 3. Full independent recomputation in pure Python up to 10^9, compared
    against counts.csv at 10^6..10^9 and against list_ge2.txt up to 10^9.
Completeness up to 10^12 itself rests on the two C programs (radix-sort and
hash-table), whose logs agree; this verifier does not re-enumerate 10^12.
"""
import csv, sys
from pathlib import Path
from collections import Counter

root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path('.')
def fail(msg):
    print('FAIL:', msg); sys.exit(1)

rows = list(csv.DictReader(open(root/'data/counts.csv')))
for r in rows:
    for k in r: r[k] = int(r[k])
if [r['threshold'] for r in rows] != [10**e for e in range(6,13)]:
    fail('thresholds')
for r in rows:
    if r['distinct'] != r['exactly1']+r['exactly2']+r['exactly3']+r['at_least4']:
        fail(f"distinct identity at {r['threshold']}")
    if r['at_least4'] == 0:
        if r['pairs'] != r['exactly1']+2*r['exactly2']+3*r['exactly3']:
            fail(f"pairs identity at {r['threshold']}")
    # exact pair count by direct formula
    T = r['threshold']; pairs = 0
    b = 1
    while b**3 + 1 <= T:
        # a in [1,b], a^3 <= T-b^3
        rem = T - b**3
        a = round(rem ** (1/3))
        while (a+1)**3 <= rem: a += 1
        while a**3 > rem: a -= 1
        pairs += min(b, a)
        b += 1
    if pairs != r['pairs']:
        fail(f"pair formula at {T}: {pairs} != {r['pairs']}")
print('counts.csv identities + pair formula: OK')

entries = []
prev = 0
for line in open(root/'data/list_ge2.txt'):
    v = list(map(int, line.split()))
    n, reps = v[0], [(v[i], v[i+1]) for i in range(1, len(v), 2)]
    if len(v) % 2 != 1 or len(reps) < 2: fail(f'bad line {line!r}')
    if n <= prev: fail('list not strictly increasing')
    prev = n
    if len({a for a, b in reps}) != len(reps): fail(f'duplicate a at {n}')
    for a, b in reps:
        if not (1 <= a <= b) or a**3 + b**3 != n: fail(f'bad representation {n} {a} {b}')
    entries.append((n, reps))
top = rows[-1]
if len(entries) != top['exactly2'] + top['exactly3'] + top['at_least4']:
    fail('list length vs counts at 1e12')
if sum(1 for _, r in entries if len(r) == 2) != top['exactly2']: fail('exactly2 list count')
if sum(1 for _, r in entries if len(r) == 3) != top['exactly3']: fail('exactly3 list count')
if entries[-1][0] > 10**12: fail('entry above 1e12')
print(f'list_ge2.txt: {len(entries)} entries verified directly')

# independent recomputation up to 1e9
cnt = Counter()
b = 1
while b**3 + 1 <= 10**9:
    for a in range(1, b+1):
        s = a**3 + b**3
        if s > 10**9: break
        cnt[s] += 1
    b += 1
for r in rows:
    T = r['threshold']
    if T > 10**9: break
    vals = [c for n, c in cnt.items() if n <= T]
    got = (sum(vals), len(vals), vals.count(1), vals.count(2), vals.count(3),
           sum(1 for c in vals if c >= 4), max(vals))
    want = (r['pairs'], r['distinct'], r['exactly1'], r['exactly2'],
            r['exactly3'], r['at_least4'], r['max_reps'])
    if got != want: fail(f'python recomputation at {T}: {got} != {want}')
ge2_py = sorted(n for n, c in cnt.items() if c >= 2)
ge2_list = [n for n, _ in entries if n <= 10**9]
if ge2_py != ge2_list: fail('ge2 list up to 1e9 mismatch')
print('pure-Python recomputation up to 1e9: OK')
print('PASS')
