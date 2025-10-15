
To solve this problem, we need to determine whether it's possible to reduce a given number of alpha, beta, and gamma shards to a uniform rack (all shards of a single kind) by performing bridging operations without exceeding the specified budgets for each type of operation. If possible, we also need to find the minimum number of operations required.

### Approach
1. **Problem Analysis**: The problem involves transforming the counts of three types of shards (alpha, beta, gamma) through bridging operations. Each operation consumes two shards of different types and produces one shard of the third type. The goal is to end up with all shards of a single type, adhering to constraints on the number of each type of operation allowed.

2. **Key Insight**: The solution hinges on checking three possible scenarios where the final rack consists entirely of alpha, beta, or gamma shards. For each scenario, we derive mathematical conditions based on the initial counts and operation constraints to determine feasibility and compute the minimal operations required.

3. **Mathematical Formulation**:
   - **Case 1 (Alpha Only)**: The final state is (A_final > 0, B_final = 0, C_final = 0). We derive conditions involving the initial counts and operation limits to check feasibility and compute the minimal operations.
   - **Case 2 (Beta Only)**: The final state is (A_final = 0, B_final > 0, C_final = 0). Similar to Case 1, we derive conditions and compute minimal operations.
   - **Case 3 (Gamma Only)**: The final state is (A_final = 0, B_final = 0, C_final > 0). Again, we derive conditions and compute minimal operations.

4. **Algorithm Selection**: For each case, we check parity conditions and constraints on operations. We then compute the minimal operations by solving derived equations and inequalities, ensuring all intermediate states remain non-negative.

5. **Complexity Analysis**: The solution involves constant-time checks and arithmetic operations for each case, making the overall complexity O(1), which is efficient given the constraints.

### Solution Code
```cpp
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
```

### Explanation
1. **Case 1 (Alpha Only)**: Checks if the sum of beta and gamma shards is even. If so, it calculates the required number of operations (v) and checks if it's within the allowed budget (L_bc). It then computes the minimal operations (u) needed to achieve the final state of all alpha shards, ensuring all constraints are met.
2. **Case 2 (Beta Only)**: Similar to Case 1 but for beta shards. It checks the sum of alpha and gamma shards for evenness, computes required operations (w), and checks constraints to find minimal operations (u) for the final state of all beta shards.
3. **Case 3 (Gamma Only)**: Checks if the sum of alpha and beta shards is even. It computes required operations (u) and checks constraints to find minimal operations (w) for the final state of all gamma shards.
4. **Result Calculation**: The solution compares the minimal operations from all feasible cases and outputs the smallest one. If no case is feasible, it outputs -1, indicating it's impossible to achieve a uniform rack under the given constraints.
