#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    long long A, B, C;
    cin >> A >> B >> C;
    long long Lab, Lbc, Lca;
    cin >> Lab >> Lbc >> Lca;

    const long long INF = 1LL << 62;
    long long candidate = INF;

    if ((B + C) % 2 == 0) {
        long long y = (B + C) / 2;
        if (y <= Lbc) {
            long long d = (C - B) / 2;
            long long x_low = max(0LL, -d);
            if (x_low <= Lab && x_low <= Lca - d) {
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
            long long d = (C - A) / 2;
            long long x_low = max(0LL, -d);
            if (x_low <= Lab && x_low <= Lbc - d) {
                long long k_candidate = 2 * x_low + C;
                if (k_candidate < candidate) {
                    candidate = k_candidate;
                }
            }
        }
    }

    if ((A + B) % 2 == 0) {
        long long x = (A + B) / 2;
        if (x <= Lab) {
            long long d = (B - A) / 2;
            long long z_low = max(0LL, -d);
            if (z_low <= Lca && z_low <= Lbc - d) {
                long long k_candidate = B + 2 * z_low;
                if (k_candidate < candidate) {
                    candidate = k_candidate;
                }
            }
        }
    }

    if (candidate == INF) {
        cout << -1 << endl;
    } else {
        cout << candidate << endl;
    }

    return 0;
}