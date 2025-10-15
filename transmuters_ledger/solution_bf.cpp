#include <iostream>
#include <algorithm>
#include <limits>
#include <vector>
#include <queue>
#include <set>
#include <map>

using namespace std;

// Safe floor division for integers (b > 0)
long long floorDiv(long long a, long long b) {
    if (b <= 0) return 0; // not expected in this problem
    if (a >= 0) return a / b;
    // For negative a, ensure flooring behavior
    return -(((-a) + b - 1) / b);
}

// Brute force BFS approach - will be very slow for large inputs
struct State {
    long long a, b, c;
    long long lAb, lBc, lCa;
    long long steps;
    
    State(long long _a, long long _b, long long _c, 
          long long _lAb, long long _lBc, long long _lCa, long long _steps) 
        : a(_a), b(_b), c(_c), lAb(_lAb), lBc(_lBc), lCa(_lCa), steps(_steps) {}
    
    bool isUniform() const {
        return (a > 0 && b == 0 && c == 0) || 
               (a == 0 && b > 0 && c == 0) || 
               (a == 0 && b == 0 && c > 0);
    }
    
    bool operator<(const State& other) const {
        if (a != other.a) return a < other.a;
        if (b != other.b) return b < other.b;
        if (c != other.c) return c < other.c;
        if (lAb != other.lAb) return lAb < other.lAb;
        if (lBc != other.lBc) return lBc < other.lBc;
        return lCa < other.lCa;
    }
};

// Compute minimal bridges to end with all A using brute force BFS
long long solveEndA(long long A, long long B, long long C,
                    long long lAb, long long lBc, long long lCa) {
    const long long INF = (1LL << 62);
    
    // Use BFS to find minimum steps
    queue<State> q;
    set<State> visited;
    
    State initial(A, B, C, lAb, lBc, lCa, 0);
    q.push(initial);
    visited.insert(initial);
    
    while (!q.empty()) {
        State current = q.front();
        q.pop();
        
        if (current.isUniform() && current.a > 0) {
            return current.steps;
        }
        
        // Try all possible operations
        // AB operation: a--, b--, c++
        if (current.a > 0 && current.b > 0 && current.lAb > 0) {
            State next(current.a - 1, current.b - 1, current.c + 1,
                      current.lAb - 1, current.lBc, current.lCa, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
        
        // BC operation: b--, c--, a++
        if (current.b > 0 && current.c > 0 && current.lBc > 0) {
            State next(current.a + 1, current.b - 1, current.c - 1,
                      current.lAb, current.lBc - 1, current.lCa, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
        
        // CA operation: c--, a--, b++
        if (current.c > 0 && current.a > 0 && current.lCa > 0) {
            State next(current.a - 1, current.b + 1, current.c - 1,
                      current.lAb, current.lBc, current.lCa - 1, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
    }
    
    return INF;
}

// Compute minimal bridges to end with all B using brute force BFS
long long solveEndB(long long A, long long B, long long C,
                    long long lAb, long long lBc, long long lCa) {
    const long long INF = (1LL << 62);
    
    // Use BFS to find minimum steps
    queue<State> q;
    set<State> visited;
    
    State initial(A, B, C, lAb, lBc, lCa, 0);
    q.push(initial);
    visited.insert(initial);
    
    while (!q.empty()) {
        State current = q.front();
        q.pop();
        
        if (current.isUniform() && current.b > 0) {
            return current.steps;
        }
        
        // Try all possible operations
        // AB operation: a--, b--, c++
        if (current.a > 0 && current.b > 0 && current.lAb > 0) {
            State next(current.a - 1, current.b - 1, current.c + 1,
                      current.lAb - 1, current.lBc, current.lCa, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
        
        // BC operation: b--, c--, a++
        if (current.b > 0 && current.c > 0 && current.lBc > 0) {
            State next(current.a + 1, current.b - 1, current.c - 1,
                      current.lAb, current.lBc - 1, current.lCa, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
        
        // CA operation: c--, a--, b++
        if (current.c > 0 && current.a > 0 && current.lCa > 0) {
            State next(current.a - 1, current.b + 1, current.c - 1,
                      current.lAb, current.lBc, current.lCa - 1, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
    }
    
    return INF;
}

// Compute minimal bridges to end with all C using brute force BFS
long long solveEndC(long long A, long long B, long long C,
                    long long lAb, long long lBc, long long lCa) {
    const long long INF = (1LL << 62);
    
    // Use BFS to find minimum steps
    queue<State> q;
    set<State> visited;
    
    State initial(A, B, C, lAb, lBc, lCa, 0);
    q.push(initial);
    visited.insert(initial);
    
    while (!q.empty()) {
        State current = q.front();
        q.pop();
        
        if (current.isUniform() && current.c > 0) {
            return current.steps;
        }
        
        // Try all possible operations
        // AB operation: a--, b--, c++
        if (current.a > 0 && current.b > 0 && current.lAb > 0) {
            State next(current.a - 1, current.b - 1, current.c + 1,
                      current.lAb - 1, current.lBc, current.lCa, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
        
        // BC operation: b--, c--, a++
        if (current.b > 0 && current.c > 0 && current.lBc > 0) {
            State next(current.a + 1, current.b - 1, current.c - 1,
                      current.lAb, current.lBc - 1, current.lCa, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
        
        // CA operation: c--, a--, b++
        if (current.c > 0 && current.a > 0 && current.lCa > 0) {
            State next(current.a - 1, current.b + 1, current.c - 1,
                      current.lAb, current.lBc, current.lCa - 1, current.steps + 1);
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
    }
    
    return INF;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long A, B, C;
    long long lAb, lBc, lCa;
    if (!(cin >> A >> B >> C)) {
        return 0;
    }
    if (!(cin >> lAb >> lBc >> lCa)) {
        return 0;
    }

    const long long INF = (1LL << 62);

    long long ansA = solveEndA(A, B, C, lAb, lBc, lCa);
    long long ansB = solveEndB(A, B, C, lAb, lBc, lCa);
    long long ansC = solveEndC(A, B, C, lAb, lBc, lCa);

    long long ans = min(ansA, min(ansB, ansC));
    if (ans >= INF) {
        cout << -1 << "\n";
    } else {
        cout << ans << "\n";
    }

    return 0;
}