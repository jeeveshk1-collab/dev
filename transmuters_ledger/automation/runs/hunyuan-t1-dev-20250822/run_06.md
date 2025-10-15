To solve this problem, we need to determine whether it's possible to reduce a given set of alpha, beta, and gamma shards into a uniform rack (all shards of a single kind) by performing bridge operations without exceeding the specified budgets for each type of bridge. If possible, we also need to find the minimum number of bridges required.

### Approach
1. **Problem Analysis**: The problem involves three types of shards (alpha, beta, gamma) and three types of bridges (alpha-beta, beta-gamma, gamma-alpha). Each bridge operation consumes two shards of different kinds and produces one shard of the third kind, reducing the total number of shards by one. The goal is to end with all shards of a single kind, adhering to the constraints on the number of each type of bridge operation.

2. **Key Insight**: The final uniform rack can be one of three possibilities: all alpha, all beta, or all gamma. For each possibility, we derive conditions based on the initial counts of shards and the bridge budgets:
   - **Case 1 (All Alpha)**: The sum of beta and gamma shards must be even. The number of beta-gamma bridges (y) is set to half the sum of beta and gamma shards. The number of gamma-alpha bridges (z) must be within derived bounds to ensure non-negative counts and adherence to budgets.
   - **Case 2 (All Beta)**: The sum of alpha and gamma shards must be even. The number of gamma-alpha bridges (z) is set to half the sum of alpha and gamma shards. The number of alpha-beta bridges (x) is derived to ensure non-negative counts and adherence to budgets.
   - **Case 3 (All Gamma)**: The sum of alpha and beta shards must be even. The number of alpha-beta bridges (x) is set to half the sum of alpha and beta shards. The number of beta-gamma bridges (y) is derived to ensure non-negative counts and adherence to budgets.

3. **Algorithm Selection**: For each case, we check the feasibility by verifying parity conditions and budget constraints. We compute the minimal number of bridges required for each feasible case and select the minimum among them.

4. **Complexity Analysis**: The solution involves a constant number of arithmetic operations and checks for each case, making the time complexity O(1). The space complexity is also O(1) as we only use a few variables.

### Solution Code
```cpp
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
```

### Explanation
1. **Case 1 (All Alpha)**: Checks if the sum of beta and gamma shards is even. If so, calculates the minimal number of bridges by determining the lower and upper bounds for gamma-alpha bridges (z) ensuring non-negative counts and budget adherence. The total bridges required are derived from these bounds.
2. **Case 2 (All Beta)**: Checks if the sum of alpha and gamma shards is even. If so, verifies if setting alpha-beta bridges (x) to zero is feasible given the constraints, then calculates the required bridges.
3. **Case 3 (All Gamma)**: Checks if the sum of alpha and beta shards is even. If so, verifies if setting gamma-alpha bridges (z) to zero is feasible given the constraints, then calculates the required bridges.
4. **Result Selection**: The minimal number of bridges from all feasible cases is selected. If no case is feasible, returns -1 indicating it's impossible to achieve a uniform rack. 

This approach efficiently checks all possible uniform outcomes, leveraging mathematical insights to minimize computational steps while ensuring constraints are met.
