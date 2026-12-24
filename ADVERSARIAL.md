# Adversarial review notes (#829)

- **Convention risk:** ordered vs unordered, positive vs nonnegative cubes.
  README fixes unordered positive as primary and gives exact conversions;
  maximum formal-convention count 6 derived from the list (no diagonal
  three-representation entry, no entry a cube — both checked from data).
- **Novelty risk:** OEIS A001235 b-file has 30,000 terms, so counts of
  $\ge2$-representation values below the 30,000th term are implicit there.
  Our headline is the census to $10^{12}$ (40,426 values), beyond the b-file,
  plus exact $ho_+=3$ count 236 and the full represented list. Checkpoints
  reproduce previously reported 4,724 ($10^{10}$) and 13,966/78 ($10^{11}$),
  which also validates the enumeration.
- **Completeness risk:** chunk-boundary or $a$-range bugs in one C program.
  Mitigated by a second program with different chunk width and a hash-table
  counter producing identical tables; Python recomputation to $10^9$ and
  direct verification of all 40,426 listed entries.
- **Overclaim risk:** none taken — max $ho_+=3$ up to $10^{12}$ is already
  implied by Ta(4) > 10^12 and is not presented as new.
