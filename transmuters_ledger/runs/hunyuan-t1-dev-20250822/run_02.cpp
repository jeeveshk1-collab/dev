#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

typedef long long ll;

int main() {
    ll A, B, C;
    cin >> A >> B >> C;
    ll Lab, Lbc, Lca;
    cin >> Lab >> Lbc >> Lca;

    ll ans = 1LL << 62;

    if ((B + C) % 2 == 0) {
        ll y = (B + C) / 2;
        ll x_min = max(0LL, (B - C) / 2);
        ll z = (C - B) / 2 + x_min;

        if (y <= Lbc && z <= Lca && x_min <= Lab) {
            ll k = 2 * x_min + C;
            if (k < ans) {
                ans = k;
            }
        }
    }

    if ((A + C) % 2 == 0) {
        ll z = (A + C) / 2;
        ll x_min = max(0LL, (A - C) / 2);
        ll y = x_min + (C - A) / 2;

        if (z <= Lca && y <= Lbc && x_min <= Lab) {
            ll k = 2 * x_min + C;
            if (k < ans) {
                ans = k;
            }
        }
    }

    if ((A + B) % 2 == 0) {
        ll x = (A + B) / 2;
        ll z_min = max(0LL, (A - B) / 2);
        ll y = z_min + (B - A) / 2;

        if (x <= Lab && y <= Lbc && z_min <= Lca) {
            ll k = B + 2 * z_min;
            if (k < ans) {
                ans = k;
            }
        }
    }

    if (ans == (1LL << 62)) {
        cout << -1 << endl;
    } else {
        cout << ans << endl;
    }

    return 0;
}