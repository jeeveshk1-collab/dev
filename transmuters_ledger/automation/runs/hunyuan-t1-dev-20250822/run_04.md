To solve this problem, we need to determine whether it's possible to reduce a given set of alpha, beta, and gamma shards into a uniform rack (all shards of a single kind) by performing bridge operations without exceeding the specified budgets for each type of bridge. If possible, we also need to find the minimum number of bridges required.

### Approach
1. **Problem Analysis**: The problem involves transforming three types of shards (alpha, beta, gamma) into a single type using bridge operations. Each bridge operation between two different shard types consumes one shard of each type and produces one shard of the third type. The operations are constrained by budgets on the number of each type of bridge that can be performed.

2. **Key Insight**: The solution hinges on checking three possible goals: ending with all alpha, all beta, or all gamma shards. For each goal, we derive mathematical conditions based on the initial counts of shards and the bridge budgets to determine feasibility and compute the minimal bridges required.

3. **Mathematical Formulation**:
   - **Goal 1 (All Alpha)**: We derive conditions involving the counts of beta and gamma shards and their respective bridge budgets. The solution involves solving equations to find feasible values for the number of each bridge operation.
   - **Goal 2 (All Beta)**: Similar to Goal 1, but focused on alpha and gamma shards.
   - **Goal 3 (All Gamma)**: Focused on alpha and beta shards.

4. **Algorithm Selection**: For each goal, we check:
   - Parity conditions to ensure integer solutions.
   - Budget constraints to ensure operations do not exceed limits.
   - Feasibility of achieving the goal with minimal bridges by solving derived equations and inequalities.

5. **Complexity Analysis**: The solution involves constant-time checks and arithmetic operations for each goal, making the overall complexity O(1) per test case, which is efficient given the constraints.

### Solution Code
```cpp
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
```

### Explanation
1. **Goal 1 (All Alpha)**: Checks if the sum of beta and gamma shards is even. If so, it calculates the required number of beta-gamma bridges and checks if it fits within the budget. It then determines the minimal alpha-beta bridges needed to achieve the goal, ensuring all constraints are met.
2. **Goal 2 (All Beta)**: Similar to Goal 1 but focuses on alpha and gamma shards. It checks the parity of their sum and computes feasible alpha-beta and gamma-alpha bridges to achieve all beta shards.
3. **Goal 3 (All Gamma)**: Focuses on alpha and beta shards. It checks if their sum is even and computes feasible alpha-beta bridges and beta-gamma bridges to achieve all gamma shards.
4. **Result Compilation**: For each feasible goal, the minimal number of bridges required is computed and stored. The smallest value among these is the answer. If no goal is feasible, -1 is returned.

This approach efficiently checks all possible uniform outcomes, leveraging mathematical insights to minimize computational steps, ensuring optimal performance even for large input sizes.
