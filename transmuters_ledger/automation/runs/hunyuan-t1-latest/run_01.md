To solve this problem, we need to determine whether it's possible to reduce a collection of alpha, beta, and gamma shards to a uniform rack (all shards of a single kind) by performing bridge operations without exceeding given budgets for each type of bridge. If possible, we also need to find the minimum number of bridges required.

### Approach
1. **Problem Analysis**: The problem involves transforming the counts of three types of shards (alpha, beta, gamma) through bridge operations. Each bridge operation between two different shard types consumes one shard of each type and produces one shard of the third type. The goal is to end with all shards of a single type, adhering to constraints on the number of each type of bridge operation allowed.

2. **Key Insights**:
   - **Final State Conditions**: To end with all alpha, beta, or gamma shards, specific conditions must be met regarding the initial counts and the operations performed.
   - **Operations and Constraints**: Each operation (ab, bc, ca) has a budget constraint. The solution must ensure that the operations used do not exceed these budgets and that intermediate states do not result in negative shard counts.

3. **Algorithm Selection**:
   - **Candidate Solutions for Each Final State**: For each possible final state (all alpha, all beta, or all gamma), compute the minimum number of operations required if feasible.
   - **Feasibility Check**: For each candidate solution, check:
     - **Parity Conditions**: Ensure the initial counts meet parity requirements for the target state.
     - **Budget Constraints**: Ensure the operations used do not exceed the given budgets.
     - **Non-Negative Intermediate States**: Ensure the operations can be performed without causing negative shard counts at any step (implicitly handled by the derived conditions).

4. **Complexity Analysis**: The solution involves constant-time checks for each candidate state, making the overall time complexity O(1). The space complexity is also O(1) as no additional data structures are used.

### Solution Code
```cpp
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
```

### Explanation
1. **Initial Setup**: Read the initial counts of alpha, beta, and gamma shards (A, B, C) and the budgets for each bridge operation (Lab, Lbc, Lca).
2. **Candidate for Alpha**: Check if ending with all alpha shards is feasible by verifying parity conditions and budget constraints. Compute the minimum operations if feasible.
3. **Candidate for Beta**: Similarly, check feasibility for ending with all beta shards, ensuring parity and budget constraints are met.
4. **Candidate for Gamma**: Check if ending with all gamma shards is possible by verifying if the initial counts of alpha and beta are equal and if there exists a valid number of operations within budgets.
5. **Result Calculation**: The minimum number of operations across all feasible candidates is the answer. If no candidate is feasible, return -1.

This approach efficiently checks each possible final state, ensuring constraints are met while minimizing the number of operations, leveraging mathematical insights to avoid unnecessary computations.
