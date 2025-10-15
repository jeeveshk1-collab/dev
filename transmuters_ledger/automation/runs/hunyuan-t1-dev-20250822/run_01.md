To solve this problem, we need to determine whether it's possible to reduce a given set of alpha, beta, and gamma shards into a uniform rack (all shards of a single kind) by performing bridge operations without exceeding the specified budgets for each type of bridge. If possible, we also need to find the minimum number of bridges required.

### Approach
1. **Problem Analysis**: The problem involves transforming the counts of three types of shards (alpha, beta, gamma) into a state where all shards are of one type. Each bridge operation between two different shard types consumes one shard of each type and produces one shard of the third type, reducing the total number of shards by one. The operations are constrained by budgets on the number of each type of bridge that can be performed.

2. **Key Insight**: The solution hinges on checking three possible final states: all alpha, all beta, or all gamma. For each state, we derive conditions based on the initial counts and budgets to determine feasibility and compute the minimum bridges required.

3. **Mathematical Formulation**:
   - **All Alpha**: Requires that the number of beta and gamma shards can be reduced to zero using alpha-beta (AB) and beta-gamma (BC) bridges. The conditions involve checking parity and budget constraints for these bridges.
   - **All Beta**: Similar to all alpha but involves alpha-gamma (CA) and beta-gamma (BC) bridges.
   - **All Gamma**: Involves alpha-beta (AB) and alpha-gamma (CA) bridges, with conditions on their counts and budgets.

4. **Algorithm Selection**: For each of the three final states, we:
   - Check parity conditions to ensure feasibility.
   - Verify budget constraints for the involved bridges.
   - Compute the minimum bridges required if feasible by solving the derived equations for the bridge counts.

5. **Complexity Analysis**: The solution involves a constant number of checks and arithmetic operations for each of the three cases, making the time complexity O(1). The space complexity is also O(1) as we only use a few variables.

### Solution Code
```cpp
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
```

### Explanation
1. **Reading Input**: The initial counts of alpha, beta, and gamma shards (A, B, C) and the budgets for each bridge type (Lab, Lbc, Lca) are read.
2. **Checking Feasibility for All Alpha**: 
   - Checks if the sum of beta and gamma shards is even.
   - Computes the required number of BC bridges (y) and checks against the budget.
   - Determines the valid range for AB bridges (x) and checks if a solution exists within budget constraints.
   - Computes the minimum bridges (k_candidate) if feasible.
3. **Checking Feasibility for All Beta**: Similar to all alpha but involves CA and BC bridges.
4. **Checking Feasibility for All Gamma**: Involves AB and CA bridges, checking parity and budget constraints.
5. **Output Result**: If any case yields a feasible solution, the minimum bridges required is printed; otherwise, -1 is printed indicating impossibility.

This approach efficiently checks all possible uniform states, leveraging mathematical insights to minimize the number of operations while adhering to budget constraints.
