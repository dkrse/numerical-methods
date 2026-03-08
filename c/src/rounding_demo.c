/*
 * Rounding Error Demonstration
 * ============================
 *
 * HYPOTHESIS: A particle moves along a path x(t) = sin(t).
 * PHYSICAL MODEL: Its velocity is v(t) = dx/dt.
 * MATHEMATICAL MODEL: v(t) = cos(t), so v(1.0) = cos(1) ≈ 0.54030230586814
 *
 * NUMERICAL METHOD: approximate the derivative using finite differences:
 *
 *     v ≈ [x(t+h) - x(t)] / h = [sin(t+h) - sin(t)] / h
 *
 * EXPECTATION: as h → 0, the approximation should get better and better,
 * converging to the exact value cos(1) ≈ 0.5403.
 *
 * REALITY: below a certain h, catastrophic cancellation in the numerator
 * (subtracting two nearly equal floats) destroys all significant digits,
 * and we get complete garbage — "hausnumera".
 */

#include <stdio.h>
#include <math.h>

int main(void)
{
    double t = 1.0;
    double exact = cos(t);

    printf("Exact velocity v(1.0) = cos(1) = %.15f\n\n", exact);
    printf("%-22s  %-22s  %-15s\n", "Step size h", "Numerical v(t)", "Relative error");
    printf("%-22s  %-22s  %-15s\n", "----------", "--------------", "--------------");

    /* --- double precision --- */
    printf("\n=== DOUBLE PRECISION (64-bit) ===\n\n");
    for (int i = 1; i <= 20; i++) {
        double h = pow(10.0, -i);
        double v = (sin(t + h) - sin(t)) / h;
        double rel_err = fabs(v - exact) / fabs(exact);
        printf("h = 1e-%-2d  v = %22.15f  rel_err = %.3e %s\n",
               i, v, rel_err,
               rel_err > 0.01 ? " <-- GARBAGE!" : "");
    }

    /* --- single precision: much worse --- */
    printf("\n=== SINGLE PRECISION (32-bit) ===\n\n");
    for (int i = 1; i <= 12; i++) {
        float hf = powf(10.0f, -i);
        float tf = 1.0f;
        float vf = (sinf(tf + hf) - sinf(tf)) / hf;
        float exact_f = cosf(1.0f);
        float rel_err = fabsf(vf - exact_f) / fabsf(exact_f);
        printf("h = 1e-%-2d  v = %15.8f         rel_err = %.3e %s\n",
               i, vf, rel_err,
               rel_err > 0.01 ? " <-- GARBAGE!" : "");
    }

    printf("\n");
    printf("CONCLUSION:\n");
    printf("  The physical model is correct. The math is correct.\n");
    printf("  But finite precision arithmetic introduces rounding errors.\n");
    printf("  When h is too small, sin(t+h) ≈ sin(t), and their difference\n");
    printf("  loses all significant digits (catastrophic cancellation).\n");
    printf("  Dividing this noise by tiny h amplifies it into nonsense.\n");
    printf("\n");
    printf("  In float:  breaks around h = 1e-4  (only ~7 decimal digits)\n");
    printf("  In double: breaks around h = 1e-8  (only ~15 decimal digits)\n");

    return 0;
}
