#include <stdio.h>
#include <math.h>

// CGE Parameters: Cobb-Douglas preference & endowments
double alpha = 0.4, e1 = 10.0, e2 = 20.0;

// Excess demand for good 1 (good 2 price = 1 numeraire)
double Z(double p) { return alpha * (p*e1 + e2)/p - e1; }
// Derivative for Newton-Raphson
double dZ(double p) { return -alpha * e2 / (p*p); }

int main() {
    double p = 1.0; // initial price guess
    for (int i = 0; i < 50; i++) {
        double f = Z(p);
        if (fabs(f) < 1e-9) break; // market cleared
        p -= f / dZ(p);            // Newton step
        if (p <= 0) p = 1e-6;      // price positivity guard
    }
    printf("GE Equilibrium Price (p1/p2) = %.4f\n", p);
    return 0;
}