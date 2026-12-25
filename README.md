# Erdős Problem #829 — exact census of sums of two positive cubes up to 10^12

**Correction (2026-12-25):** OEIS A018787 already tabulates the
236 three-representation values, so that count/list is **not new**.
The new content claimed here is only the two-representation values
beyond 5.2×10^11 (complete list to 10^12) and the decade census.

**Outcome: partial finite result. The problem remains open; no prize claim.**

## Problem

Let $A$ be the set of perfect cubes. Is $(1_A * 1_A)(n) \ll (\log n)^{O(1)}$,
i.e. is the number of representations of $n$ as a sum of two cubes bounded by
a fixed power of $\log n$? (erdosproblems.com/829, listed open when checked
2026-12-24.) The Formal Conjectures formalisation takes cubes in $\mathbb N$
including $0$ and ordered representations; the December 2026 Zenodo claim
below uses ordered positive cubes. This package counts **unordered
representations with positive cubes**, $\rho_+(n)=\#\{(a,b):1\le a\le b,\
a^3+b^3=n\}$, and gives the conversion: ordered positive count
$r_+(n)=2\rho_+(n)-\#\{a:2a^3=n\}$, and the formal-convention count is
$R(n)=r_+(n)+2\mathbf 1_{\{n\text{ a positive cube}\}}$.

## Result (exact, computed 2026-12-24)

| threshold $T$ | pairs $a\le b$, $a^3+b^3\le T$ | distinct sums | $\rho_+=1$ | $\rho_+=2$ | $\rho_+=3$ | $\rho_+\ge4$ | max $\rho_+$ |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 10^6 | 4,397 | 4,354 | 4,311 | 43 | 0 | 0 | 2 |
| 10^7 | 20,480 | 20,330 | 20,180 | 150 | 0 | 0 | 2 |
| 10^8 | 95,111 | 94,625 | 94,140 | 484 | 1 | 0 | 3 |
| 10^9 | 441,521 | 439,959 | 438,405 | 1,546 | 8 | 0 | 3 |
| 10^10 | 2,049,798 | 2,045,048 | 2,040,324 | 4,698 | 26 | 0 | 3 |
| 10^11 | 9,514,790 | 9,500,746 | 9,486,780 | 13,888 | 78 | 0 | 3 |
| 10^12 | 44,164,746 | 44,124,084 | 44,083,658 | 40,190 | 236 | 0 | 3 |

So up to $10^{12}$ there are exactly **40,426** integers with at least two
unordered positive-cube representations, exactly **236** with three, and none
with four or more (the last also follows from $\mathrm{Ta}(4)=6\,963\,472\,309\,248>10^{12}$,
and the 236 three-representation values are already tabulated in
OEIS A018787 (correction, 2026-12-25), so the new content claimed
is only the two-representation values beyond 5.2×10^11 in the
complete list to 10^12, and the decade census — not the maximum
and not the three-way count).
The complete list with all representations is `data/list_ge2.txt`
(largest entry $999\,960\,000\,832$; largest three-representation entry
$984\,981\,749\,661 = 2109^3+9918^3 = 6821^3+8740^3 = 7752^3+8037^3$).
No three-representation entry has a diagonal representation $a=b$, and no
entry is itself a cube, so the maximum formal-convention count $R(n)$ for
$n\le10^{12}$ is $6$, attained exactly at the 236 three-representation values.

## Prior state checked 2026-12-24

- erdosproblems.com/829: open. Known lower-bound frontier: Stewart's
  $(\log n)^{11/13}$ infinitely often; no polylog upper bound known.
- December 2026 claims: Zenodo 24804890 (2026-12-04) constructs a square-free
  family with bounded counts — it does not close the problem and contains no
  census to $10^{12}$. A December 2026 claim on primitive divisors/twists
  likewise leaves the uniform bound open.
- OEIS A018787 already tabulates the 236 three-representation
  values (correction, 2026-12-25): that part is not new. OEIS
  A001235 (sums of 2 positive cubes in more than one way) has a
  b-file with 30,000 terms; the novelty claimed here is only the
  two-representation values beyond 5.2×10^11, in the complete list
  of 40,426 values $\le10^{12}$, plus the decade census, which
  A001235/A011541/A003325/A018787 do not contain as far as we found. Our checkpoints reproduce the previously
  reported values: 8 three-representation values $\le10^9$; 4,724 values with
  $\ge2$ representations $\le10^{10}$; 13,966 with $\ge2$ and 78 with 3
  $\le10^{11}$.

## Method and verification

- `src/census829.c`: sum-range chunks of width $10^{10}$, radix sort of
  encoded keys $n\cdot10001+a$, multiplicity count. Log: `logs/census829.log`.
- `src/census829_hash.c`: independent second method, chunks of width $10^9$
  with an open-addressing hash table; identical threshold table and
  FNV-1a hash `be52efae85c00c81` over $(n,\rho_+(n))$ for $\rho_+\ge2$.
  Log: `logs/census829_hash.log`.
- `verify.py` (Python stdlib only): checks table identities and the exact
  pair-count formula at every threshold, verifies every listed
  representation directly, and recomputes the full census in pure Python up
  to $10^9$. Completeness up to $10^{12}$ rests on the two agreeing C
  programs; the Python verifier does not re-enumerate to $10^{12}$.
- `negative_controls.py`: three mutated-data controls must fail; unmutated
  must pass. See `logs/negative_controls.log`.
- Reproduce: `gcc -O3 -o census829 src/census829.c && ./census829`
  (writes `data/counts.csv`, `data/list_ge2.txt`), similarly for the hash
  program; then `python3 verify.py && python3 negative_controls.py`.

## Caveats

Finite census only: it neither proves nor disproves the polylog bound and
says nothing about $n>10^{12}$ beyond the listed values. Not peer reviewed.
AI disclosure and authorship: see `SUBMISSION.md`.
