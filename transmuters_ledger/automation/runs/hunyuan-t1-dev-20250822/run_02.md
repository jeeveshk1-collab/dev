To solve this problem, we need to determine whether it's possible to reduce a given set of alpha, beta, and gamma shards into a uniform rack (all shards of the same kind) by performing bridge operations without exceeding the specified budgets for each type of bridge. If possible, we also need to find the minimum number of bridges required.

### Approach
1. **Problem Analysis**: The problem involves transforming the counts of three types of shards (alpha, beta, gamma) through bridge operations. Each bridge operation between two different shard types consumes one shard of each type and produces one shard of the third type. The goal is to end up with all shards of a single type while respecting the budget constraints on the number of each type of bridge operation.

2. **Key Insight**: The final state (all shards of one type) can be derived by solving a system of linear equations based on the initial counts and the number of each type of bridge operation performed. There are three possible final states: all alpha, all beta, or all gamma. For each state, we derive conditions based on the parity of the initial counts and the feasibility of the operations within the budgets.

3. **Algorithm Selection**:
   - **Case 1 (All Alpha)**: Check if the sum of beta and gamma shards is even. If so, compute the required number of each bridge operation (ab, bc, ca) to achieve all alpha shards. Verify if these operations are within the budgets and compute the total bridges needed.
   - **Case 2 (All Beta)**: Similarly, check if the sum of alpha and gamma shards is even. Compute the required operations and check budgets.
   - **Case 3 (All Gamma)**: Check if the sum of alpha and beta shards is even. Compute the required operations and check budgets.
   - The solution involves checking all three cases and selecting the one with the minimum number of bridges if feasible.

4. **Complexity Analysis**: The solution involves a constant number of arithmetic operations and checks for each of the three cases, making the time complexity O(1). The space complexity is also O(1) as we only use a few variables.

### Solution Code
```cpp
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
```

### Explanation
1. **Initialization**: Read the initial counts of alpha, beta, and gamma shards (A, B, C) and the budgets for each bridge type (Lab, Lbc, Lca).
2. **Case Handling**:
   - **All Alpha**: Check if (B + C) is even. If true, compute the required operations (x_min, y, z) to convert all shards to alpha. Verify if these operations are within budgets and compute the total bridges (k) needed.
   - **All Beta**: Similarly, check if (A + C) is even. Compute operations and check budgets to convert all shards to beta.
   - **All Gamma**: Check if (A + B) is even. Compute operations and check budgets to convert all shards to gamma.
3. **Result Determination**: The solution checks all three cases and selects the minimum number of bridges required from the feasible cases. If no case is feasible, it outputs -1.

This approach efficiently checks all possible final states (uniform racks) by leveraging linear equations derived from the problem constraints, ensuring optimal performance even for large input sizes.
