#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    long long A, B, C;
    long long Lab, Lbc, Lca;
    cin >> A >> B >> C;
    cin >> Lab >> Lbc >> Lca;

    long long candidate = LLONG_MAX;

    if ((B + C) % 2 == 0) {
        long long y = (B + C) / 2;
        if (y <= Lbc) {
            long long x_low = max(0LL, (B - C) / 2);
            long long term = (C - B) / 2;
            long long x_high = min(Lab, Lca - term);
            if (x_low <= x_high && 2 * x_low <= A + B) {
                long long k_candidate = 2 * x_low + C;
                if (k_candidate < candidate) {
                    candidate = k_candidate;
                }
            }
        }
    }

    if ((A + C) % 2 == 0) {
        long long z = (A + C) / 2;
        if (z <= Lca) {
            long long x_low = max(0LL, (A - C) / 2);
            long long term = (C - A) / 2;
            long long x_high = min(Lab, Lbc - term);
            if (x_low <= x_high && 2 * x_low <= A + B) {
                long long k_candidate = 2 * x_low + C;
                if (k_candidate < candidate) {
                    candidate = k_candidate;
                }
            }
        }
    }

    if ((A + B) % 2 == 0) {
        long long x_val = (A + B) / 2;
        if (x_val <= Lab) {
            long long z_low = max(0LL, (A - B) / 2);
            long long term1 = (B - A) / 2;
            long long z_high = min(min(Lca, Lbc - term1), (A + C) / 2);
            if (z_low <= z_high) {
                long long k_candidate = B + 2 * z_low;
                if (k_candidate < candidate) {
                    candidate = k_candidate;
                }
            }
        }
    }

    if (candidate == LLONG_MAX) {
        cout << -1 << endl;
    } else {
        cout << candidate << endl;
    }

    return 0;
}