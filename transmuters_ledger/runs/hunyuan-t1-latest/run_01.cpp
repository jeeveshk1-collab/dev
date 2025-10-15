#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

typedef long long ll;

const ll INF = LLONG_MAX;

int main() {
    ll A, B, C;
    ll Lab, Lbc, Lca;
    cin >> A >> B >> C;
    cin >> Lab >> Lbc >> Lca;

    ll candidate_alpha = INF;
    ll candidate_beta = INF;
    ll candidate_gamma = INF;

    if ((B + C) % 2 == 0) {
        ll x0 = max(0LL, (B - C) / 2);
        ll term = (B - C) / 2;
        if (x0 <= (A + B) / 2 && x0 <= Lab && x0 <= (Lca + term)) {
            candidate_alpha = 2 * x0 + C;
        }
    }

    if (B >= A && (A + C) % 2 == 0) {
        ll x0 = max(0LL, (A - C) / 2);
        ll z_val = (A + C) / 2;
        ll y_val = x0 + (C - A) / 2;
        if (x0 <= Lab && z_val <= Lca && y_val <= Lbc) {
            candidate_beta = 2 * x0 + C;
        }
    }

    if (A == B) {
        ll low_z = max(0LL, A - Lab);
        ll high_z = min(Lca, (A + C) / 2);
        if (low_z <= high_z) {
            candidate_gamma = A;
        }
    }

    ll ans = min({candidate_alpha, candidate_beta, candidate_gamma});
    if (ans == INF) {
        cout << -1 << endl;
    } else {
        cout << ans << endl;
    }

    return 0;
}