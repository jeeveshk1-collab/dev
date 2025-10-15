#include <iostream>
#include <algorithm>
#include <climits>
#include <cctype>
using namespace std;

int main() {
    long long A, B, C;
    long long Lab, Lbc, Lca;
    cin >> A >> B >> C;
    cin >> Lab >> Lbc >> Lca;

    long long ans = LLONG_MAX;

    if ((B + C) % 2 == 0) {
        long long y = (B + C) / 2;
        if (y <= Lbc) {
            long long z_low = max(0LL, (C - B) / 2);
            long long term2 = Lab - (B - C) / 2;
            long long term3 = (A + C) / 2;
            long long z_high = min({Lca, term2, term3});
            if (z_low <= z_high) {
                long long bridges = 2 * z_low + B;
                if (bridges < ans) {
                    ans = bridges;
                }
            }
        }
    }

    if ((A + C) % 2 == 0) {
        long long z = (A + C) / 2;
        if (z <= Lca) {
            if ((C - A) >= 0) {
                long long y_val = (C - A) / 2;
                if (y_val <= Lbc) {
                    long long bridges = C;
                    if (bridges < ans) {
                        ans = bridges;
                    }
                }
            }
        }
    }

    if ((A + B) % 2 == 0) {
        long long x = (A + B) / 2;
        if (x <= Lab) {
            if ((B - A) >= 0) {
                long long y_val = (B - A) / 2;
                if (y_val <= Lbc) {
                    long long bridges = B;
                    if (bridges < ans) {
                        ans = bridges;
                    }
                }
            }
        }
    }

    if (ans == LLONG_MAX) {
        cout << -1 << endl;
    } else {
        cout << ans << endl;
    }

    return 0;
}