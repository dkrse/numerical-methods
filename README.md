# Numerical Methods: Catastrophic Cancellation in Finite Differences

**Author:** krse

## The Scenario

We have a complete chain from physics to computation:

1. **Hypothesis**: A particle moves along a known path
2. **Physical model**: Position is `x(t) = sin(t)`
3. **Mathematical model**: Velocity is `v(t) = dx/dt = cos(t)`
4. **Numerical method**: Approximate the derivative using finite differences

The exact answer is `v(1.0) = cos(1) = 0.540302305868140...`

We approximate it numerically:

```
v ≈ [sin(t + h) - sin(t)] / h
```

The natural expectation is: **smaller h → better accuracy**. This is wrong.

## The Problem

### What Happens

As `h` decreases, accuracy initially improves — but then **reverses** and the
result degrades into complete nonsense:

| Step size `h` | Numerical result | Relative error | Status |
|---------------|-----------------|----------------|--------|
| `1e-5`        | `0.540298...`   | `7.8e-6`       | Good   |
| `1e-8`        | `0.540302302...`| `5.5e-9`       | Best   |
| `1e-12`       | `0.540345...`   | `8.0e-5`       | Worse than 1e-5! |
| `1e-15`       | `0.555111...`   | `2.7e-2`       | Garbage |
| `1e-16`       | `0.000000...`   | `1.0e+0`       | Total failure |

In single precision (`float`), the breakdown is even more dramatic — at
`h = 1e-7` the result jumps to `1.192` (a 120% error), then collapses to `0.0`.

### Why It Happens: Catastrophic Cancellation

The root cause is the **subtraction of nearly equal numbers**.

IEEE 754 floating-point numbers have finite precision:

- `float` (32-bit): ~7 decimal digits of precision
- `double` (64-bit): ~15–16 decimal digits of precision

When `h` is very small, `sin(t + h)` and `sin(t)` agree in almost all their
significant digits. For example, with `h = 1e-15`:

```
sin(1.000000000000001) = 0.84147098480789[????]
sin(1.000000000000000) = 0.84147098480789[????]
                                          ^^^^
                              only noise remains after subtraction
```

The subtraction cancels all the meaningful digits, leaving only **rounding
noise** in the result. Dividing this noise by the tiny `h` then **amplifies**
it enormously.

This is not a bug in the code. It is a fundamental property of finite-precision
arithmetic. The physics is right, the math is right, the code is right — but
the numbers are wrong.

### The Two Competing Errors

There are two sources of error fighting each other:

1. **Truncation error** — the mathematical approximation error from using a
   finite `h` instead of the true limit. This decreases as `h → 0`.

2. **Rounding error** — the floating-point arithmetic error from subtracting
   nearly equal numbers. This increases as `h → 0`.

The total error is their sum. There is a **sweet spot** where `h` is small
enough for a good approximation but large enough to avoid catastrophic
cancellation.

For the forward difference with `double` precision:

```
h_optimal ≈ sqrt(machine_epsilon) ≈ sqrt(2.2e-16) ≈ 1.5e-8
```

This matches exactly what the output shows — best accuracy at `h ≈ 1e-8`.

## The Fixes

### Fix 1: Central Difference

Instead of the forward difference `[f(t+h) - f(t)] / h`, use:

```
v ≈ [f(t+h) - f(t-h)] / (2h)
```

This is **O(h²)** accurate instead of **O(h)**, meaning it converges much
faster. At `h = 1e-5`:

| Method  | Relative error |
|---------|---------------|
| Forward | `7.8e-6`      |
| Central | `2.1e-11`     |

Five orders of magnitude better at the same step size. Because it converges
faster, it reaches high accuracy at larger `h` values — well before rounding
errors become a problem.

The optimal step size for central difference is:

```
h_optimal ≈ cbrt(machine_epsilon) ≈ cbrt(2.2e-16) ≈ 6.1e-6
```

This yields a relative error of ~`9.3e-12`.

### Fix 2: Optimal Step Size Selection

Never blindly shrink `h`. Choose it based on the method's error order and
machine epsilon `ε`:

| Method              | Error order | Optimal `h`  | Achievable error |
|---------------------|-------------|-------------|------------------|
| Forward difference  | O(h)        | `sqrt(ε)` ≈ `1.5e-8`  | ~`1.3e-8`   |
| Central difference  | O(h²)       | `cbrt(ε)` ≈ `6.1e-6`  | ~`9.3e-12`  |

The general rule: for an O(hⁿ) method, the optimal step size is
`h ≈ ε^(1/(n+1))`.

### Fix 3: Richardson Extrapolation

Compute the central difference at two step sizes, `h` and `h/2`, and combine
them to cancel the leading error term:

```
v ≈ [4 · D(h/2) - D(h)] / 3
```

where `D(h)` is the central difference estimate at step size `h`.

This produces an **O(h⁴)** method. At `h = 1e-3`:

| Method       | Relative error |
|--------------|---------------|
| Forward      | `7.8e-4`      |
| Central      | `1.7e-7`      |
| Richardson   | `6.6e-14`     |

That is **near machine precision** — from a step size of just `1e-3`.

## Building and Running

Requirements: `gcc` and `ghc`

```sh
make            # build both C and Haskell
make -C c       # build C only
make -C haskell # build Haskell only
make clean      # remove build artifacts
```

Run the demos:

```sh
./c/build/rounding_demo         # the problem (C)
./c/build/rounding_fix          # the fixes (C)
./haskell/build/RoundingDemo    # the problem (Haskell)
./haskell/build/RoundingFix     # the fixes (Haskell)
```

## Project Structure

```
numerical-methods/
├── Makefile                 # top-level, delegates to subdirs
├── README.md
├── c/
│   ├── Makefile
│   └── src/
│       ├── rounding_demo.c  # demonstrates the problem
│       └── rounding_fix.c   # demonstrates the fixes
└── haskell/
    ├── Makefile
    └── src/
        ├── RoundingDemo.hs  # demonstrates the problem
        └── RoundingFix.hs   # demonstrates the fixes
```

## Key Takeaways

1. **Smaller `h` is not always better.** There is an optimal step size
   determined by the balance between truncation and rounding errors.

2. **Subtracting nearly equal floating-point numbers is dangerous.** It
   cancels significant digits and amplifies noise.

3. **Higher-order methods help.** Central differences (O(h²)) and Richardson
   extrapolation (O(h⁴)) reach high accuracy at larger step sizes, staying
   safely above the cancellation threshold.

4. **A correct hypothesis can appear wrong** if the numerical method is naive.
   Understanding floating-point arithmetic is essential before trusting — or
   rejecting — computational results.

5. **The language doesn't matter.** C and Haskell produce identical results
   because they both use IEEE 754 floating-point arithmetic underneath.
