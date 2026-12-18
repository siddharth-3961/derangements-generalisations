# Generalisations of the Problem of Derangements

A solo combinatorics research project that won 2nd prize in the Polygon Mathematical Research Competition (University of Szeged, 2025), together with the C++ computational tools written to generate data and conjecture the results.

## Overview

The project starts from Pierre Rémond de Montmort's classic problem of derangements: counting permutations of $`n`$ elements with no fixed points. I asked what happens if we forbid not just $`1`$-cycles but all cycles shorter than $`k`$. This gives a general recurrence for $`D_{n,k}`$, the number of permutations of $`n`$ elements whose shortest cycle has length at least $`k`$. Using exponential generating functions, it also gives the limit $`D_{n,k}/n! \to e^{-H_{k-1}}`$, where $`H_{k-1} = 1 + \tfrac{1}{2} + \dots + \tfrac{1}{k-1}`$ is a harmonic number.

I then dropped the requirement that the function be a bijection and looked at all $`n^n`$ endofunctions $`f:\{1,\dots,n\}\to\{1,\dots,n\}`$ under repeated iteration. I proved a closed form for the number of endofunctions whose iterated range collapses to size $`k`$, combined it with the permutation results to count endofunctions by shortest cycle length, and used inclusion-exclusion to show that the ratio of endofunctions with shortest cycle at least $`3`$ to those with no fixed points tends to $`e^{-1/2}`$.

The full 10-page paper is in [`paper/paper.pdf`](paper/paper.pdf), with the LaTeX source in [`paper/main.tex`](paper/main.tex).

## Summary of Main Results

| Result | Statement | Method |
| :--- | :--- | :--- |
| Theorem 2.2 | $`D_{n,k} = (n-1)D_{n-1,k} + (n-1)_{k-1}D_{n-k,k}`$ | Combinatorial case split on whether $`f^{k-1}(1) = 1`$ |
| Theorem 2.8 | The EGF for $`D_{n,k}`$ is $`F_k(x) = \exp\!\left(\sum_{n\ge k}\frac{x^n}{n}\right)`$ | Composition Principle for EGFs |
| Theorem 2.9 | $`\lim_{n\to\infty} \frac{D_{n,k}}{n!} = e^{-H_{k-1}}`$ | Dominant singularity analysis at $`x = 1`$ |
| Section 3.1 | $`T_{n,k} = (n)_k \cdot k \cdot n^{n-k-1}`$ | Bijection to rooted labelled forests (Riordan–Rényi), plus a permutation on the roots |
| Theorem 3.3 | $`L_{n,k} = \sum_{i=k}^n \frac{1}{i!} T_{n,i} E_{i,k}`$, and the same with $`D_{i,k}`$ in place of $`E_{i,k}`$ for $`M_{n,k}`$ | Decomposition by eventual range size $`i`$ |
| Theorem 3.4 | $`\lim_{n\to\infty} \frac{(n-1)^n}{n^n} = e^{-1}`$ | Direct limit |
| Theorem 3.5 | $`\lim_{n\to\infty} \frac{M_{n,3}}{M_{n,2}} = e^{-1/2}`$ | Inclusion-exclusion and the Leibniz alternating series bound |

*Small erratum in the submitted PDF: in Section 3.4, equation (3.4) writes $`(n)_i/(n-1)^i`$ where it should read $`(n)_{2i}/(n-1)^{2i}`$, to match the $`i=3`$ case immediately above it.*

## Repository Contents

- `paper/`: the submitted PDF (`paper.pdf`), the LaTeX source (`main.tex`) and the bibliography (`Siddharths.bib`).
- `src/cycle_types.cpp`: enumerates all $`N!`$ permutations for $`N \le 12`$, counts them by cycle type using a base-$`(N+1)`$ 64-bit encoding, writes the histogram to CSV, and prints $`E_{N,k}`$ and $`D_{N,k}`$.
- `src/endofunctions.cpp`: enumerates all $`n^n`$ endofunctions for $`n \le 8`$ and computes $`T_{n,k}`$, $`L_{n,k}`$ and $`M_{n,k}`$ directly from their functional graphs.
- `explorations/`: code from an earlier direction I abandoned for the same competition (maximising edges in a $`C_4`$-free graph using OR-Tools CP-SAT).

## Usage

You need a C++17 compiler (e.g. `g++` or `clang++`).

### 1. Permutation cycle types (`src/cycle_types.cpp`)

```bash
g++ -O3 -std=c++17 src/cycle_types.cpp -o cycle_types
./cycle_types 6 output.csv
```

Sample results for $`N = 6`$ (11 distinct cycle types, matching Tables 1 and 4 of the paper):

| $`k`$ | $`E_{6,k}`$ (min cycle $`= k`$) | $`D_{6,k}`$ (min cycle $`\ge k`$) |
| ---: | ---: | ---: |
| 1 | 455 | 720 |
| 2 | 105 | 265 |
| 3 | 40 | 160 |
| 4 | 0 | 120 |
| 5 | 0 | 120 |
| 6 | 120 | 120 |

To reproduce the full $`N = 12`$ case ($`12! = 479{,}001{,}600`$ permutations, 77 cycle types), run:

```bash
./cycle_types 12 output.csv
```

### 2. Endofunction tables (`src/endofunctions.cpp`)

```bash
g++ -O3 -std=c++17 src/endofunctions.cpp -o endofunctions
./endofunctions 6
```

Sample results for $`n = 6`$ ($`6^6 = 46{,}656`$ endofunctions, matching Tables 2, 3 and 5 of the paper):

| $`k`$ | $`T_{6,k}`$ | $`L_{6,k}`$ | $`M_{6,k}`$ |
| ---: | ---: | ---: | ---: |
| 1 | 7776 | 31031 | 46656 |
| 2 | 12960 | 8265 | 15625 |
| 3 | 12960 | 4360 | 7360 |
| 4 | 8640 | 2160 | 3000 |
| 5 | 3600 | 720 | 840 |
| 6 | 720 | 120 | 120 |

## Future Work

- Prove or disprove that $`\lim_{n\to\infty} M_{n,k}/M_{n,k-1} = e^{-1/(k-1)}`$ for all $`k \ge 4`$, which would extend Theorem 3.5 beyond $`2`$-cycles.
- Extend the iterated-function questions from finite endofunctions to continuous functions.
- Compute exact values of $`M_{n,k}`$ for much larger $`n`$ using arbitrary-precision arithmetic and the sum in Theorem 3.3, instead of brute-force enumeration.
