#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

typedef long long ll;

int main() {
    ll A, B, C;
    cin >> A >> B >> C;
    ll Lab, Lbc, Lca;
    cin >> Lab >> Lbc >> Lca;

    vector<ll> candidates;

    if ((B + C) % 2 == 0) {
        ll y0 = (B + C) / 2;
        if (y0 <= Lbc) {
            ll d1 = (B - C) / 2;
            ll x_min = max(0LL, d1);
            ll term1 = Lab;
            ll term2 = Lca + d1;
            ll term3 = (A + B - 1) / 2;

            if (x_min <= term1 && x_min <= term2 && x_min <= term3) {
                ll x_max = min({term1, term2, term3});
                if (x_min <= x_max) {
                    ll bridges = C + 2 * x_min;
                    candidates.push_back(bridges);
                }
            }
        }
    }

    if ((A + C) % 2 == 0) {
        ll z0 = (A + C) / 2;
        if (z0 <= Lca) {
            ll x_min = max(0LL, (A - C) / 2);
            ll term1 = Lab;
            ll term2 = Lbc + (A - C) / 2;
            ll term3 = (A + B - 1) / 2;

            ll x_max = min({term1, term2, term3});
            if (x_min <= x_max) {
                ll bridges = C + 2 * x_min;
                candidates.push_back(bridges);
            }
        }
    }

    if ((A + B) % 2 == 0) {
        ll x0 = (A + B) / 2;
        if (x0 <= Lab) {
            ll z_min = max(0LL, (A - B) / 2);
            ll term1 = Lca;
            ll term2 = Lbc + (A - B) / 2;
            ll term3 = (A + C - 1) / 2;

            ll z_max = min({term1, term2, term3});
            if (z_min <= z_max) {
                ll bridges = B + 2 * z_min;
                candidates.push_back(bridges);
            }
        }
    }

    if (candidates.empty()) {
        cout << -1 << endl;
    } else {
        ll ans = *min_element(candidates.begin(), candidates.end());
        cout << ans << endl;
    }

    return 0;
}