/*
 * Rounding Error — Fixes
 * ======================
 *
 * Same problem: compute v(1.0) = cos(1) ≈ 0.5403 numerically.
 *
 * Three fixes demonstrated:
 *
 * FIX 1: Central difference — [f(t+h) - f(t-h)] / (2h)
 *        Error is O(h²) instead of O(h), so we need less aggressive h
 *        and hit the "sweet spot" before cancellation kicks in.
 *
 * FIX 2: Optimal step size — don't blindly shrink h.
 *        For forward difference:  h_opt ≈ sqrt(ε) ≈ 1.5e-8  (double)
 *        For central difference:  h_opt ≈ cbrt(ε) ≈ 6.1e-6  (double)
 *        where ε = machine epsilon ≈ 2.2e-16 for double.
 *
 * FIX 3: Richardson extrapolation — combine two estimates at h and h/2
 *        to cancel the leading error term, achieving O(h⁴) accuracy.
 */

#include <stdio.h>
#include <math.h>
#include <float.h>

/* Forward difference: [f(t+h) - f(t)] / h  — O(h) */
static double forward_diff(double t, double h)
{
    return (sin(t + h) - sin(t)) / h;
}

/* Central difference: [f(t+h) - f(t-h)] / (2h)  — O(h²) */
static double central_diff(double t, double h)
{
    return (sin(t + h) - sin(t - h)) / (2.0 * h);
}

/* Richardson extrapolation on central difference — O(h⁴) */
static double richardson(double t, double h)
{
    double d1 = central_diff(t, h);
    double d2 = central_diff(t, h / 2.0);
    return (4.0 * d2 - d1) / 3.0;
}

static void print_comparison(double t, double exact, int i)
{
    double h = pow(10.0, -i);
    double vf = forward_diff(t, h);
    double vc = central_diff(t, h);
    double vr = richardson(t, h);

    double ef = fabs(vf - exact) / fabs(exact);
    double ec = fabs(vc - exact) / fabs(exact);
    double er = fabs(vr - exact) / fabs(exact);

    printf("h=1e-%-2d  fwd=%.3e  central=%.3e  richardson=%.3e\n",
           i, ef, ec, er);
}

int main(void)
{
    double t = 1.0;
    double exact = cos(t);

    printf("Exact velocity v(1.0) = cos(1) = %.15f\n\n", exact);

    /* --- Compare all three methods across step sizes --- */
    printf("=== RELATIVE ERRORS: forward vs central vs richardson ===\n\n");
    printf("%-9s  %-13s  %-13s  %-13s\n",
           "Step h", "Forward O(h)", "Central O(h²)", "Richardson O(h⁴)");
    printf("%-9s  %-13s  %-13s  %-13s\n",
           "------", "------------", "-------------", "----------------");

    for (int i = 1; i <= 16; i++)
        print_comparison(t, exact, i);

    /* --- Optimal step sizes --- */
    printf("\n=== OPTIMAL STEP SIZE ===\n\n");

    double h_fwd_opt = sqrt(DBL_EPSILON);
    double h_cen_opt = cbrt(DBL_EPSILON);

    double v_fwd = forward_diff(t, h_fwd_opt);
    double v_cen = central_diff(t, h_cen_opt);
    double v_rich = richardson(t, h_cen_opt);

    printf("Machine epsilon (double)  = %.3e\n", DBL_EPSILON);
    printf("\n");
    printf("Forward  h_opt = sqrt(eps)  = %.3e  =>  v = %.15f  err = %.3e\n",
           h_fwd_opt, v_fwd, fabs(v_fwd - exact) / fabs(exact));
    printf("Central  h_opt = cbrt(eps)  = %.3e  =>  v = %.15f  err = %.3e\n",
           h_cen_opt, v_cen, fabs(v_cen - exact) / fabs(exact));
    printf("Richardson (at h_opt)                   =>  v = %.15f  err = %.3e\n",
           v_rich, fabs(v_rich - exact) / fabs(exact));

    printf("\nCONCLUSION:\n");
    printf("  1. Central difference: O(h²) — stays accurate across wider range of h\n");
    printf("  2. Optimal h: don't go smaller than sqrt(eps) or cbrt(eps)\n");
    printf("  3. Richardson extrapolation: O(h⁴) — near machine precision\n");
    printf("  These techniques let the numerical method confirm the hypothesis.\n");

    return 0;
}
