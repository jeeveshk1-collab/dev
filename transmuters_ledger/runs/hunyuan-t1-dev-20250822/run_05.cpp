#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

typedef long long LL;

int main() {
    LL A, B, C;
    cin >> A >> B >> C;
    LL Lab, Lbc, Lca;
    cin >> Lab >> Lbc >> Lca;

    LL ans = LLONG_MAX;

    if ((B + C) % 2 == 0) {
        LL v = (B + C) / 2;
        if (v >= 0 && v <= Lbc) {
            LL u_low = max(0LL, (B - C) / 2);
            LL term = (C - B) / 2;
            LL half = A + B - 1;
            if (half < 0) {
                half = -1;
            } else {
                half = half / 2;
            }
            LL u_high = min(Lab, min(Lca - term, half));
            if (u_low <= u_high) {
                ans = min(ans, 2 * u_low + C);
            }
        }
    }

    if ((A + C) % 2 == 0) {
        LL w = (A + C) / 2;
        if (w >= 0 && w <= Lca) {
            LL u_low = max(0LL, (A - C) / 2);
            LL term = (C - A) / 2;
            LL half = A + B - 1;
            if (half < 0) {
                half = -1;
            } else {
                half = half / 2;
            }
            LL u_high = min(Lab, min(Lbc - term, half));
            if (u_low <= u_high) {
                ans = min(ans, 2 * u_low + C);
            }
        }
    }

    if ((A + B) % 2 == 0) {
        LL u = (A + B) / 2;
        if (u >= 0 && u <= Lab) {
            LL w_low = max(0LL, (A - B) / 2);
            LL term = (B - A) / 2;
            LL half = A + C - 1;
            if (half < 0) {
                half = -1;
            } else {
                half = half / 2;
            }
            LL w_high = min(Lca, min(Lbc - term, half));
            if (w_low <= w_high) {
                ans = min(ans, B + 2 * w_low);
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