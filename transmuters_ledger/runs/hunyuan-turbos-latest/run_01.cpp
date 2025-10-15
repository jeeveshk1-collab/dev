#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

typedef long long ll;

ll compute_min(ll A, ll B, ll C, ll Lab, ll Lbc, ll Lca) {
    ll min_bridges = LLONG_MAX;

    // Case 1: All Alpha
    {
        ll b = B, c = C;
        ll bridges = 0;

        // Option 1: Use BC bridges first
        ll use_bc = min(b, c, Lbc);
        bridges += use_bc;
        b -= use_bc;
        c -= use_bc;
        if (b == 0 && c == 0) {
            if (bridges < min_bridges) min_bridges = bridges;
        } else {
            // Handle remaining b or c
            if (b == 0) {
                ll use_ca = c;
                if (use_ca <= Lca) {
                    bridges += use_ca;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
            if (c == 0) {
                ll use_ab = b;
                if (use_ab <= Lab) {
                    bridges += use_ab;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
        }

        // Option 2: Use AB bridges first
        bridges = 0;
        ll use_ab = min(B, A, Lab);
        bridges += use_ab;
        ll new_b = B - use_ab;
        ll new_c = C + use_ab; // because AB bridge converts B and A to C
        ll new_A = A - use_ab;
        if (new_b == 0 && new_c == 0) {
            if (bridges < min_bridges) min_bridges = bridges;
        } else {
            ll use_bc = min(new_b, new_c, Lbc);
            bridges += use_bc;
            new_b -= use_bc;
            new_c -= use_bc;
            if (new_b == 0 && new_c == 0) {
                if (bridges < min_bridges) min_bridges = bridges;
            } else {
                if (new_b == 0) {
                    ll use_ca = new_c;
                    if (use_ca <= Lca) {
                        bridges += use_ca;
                        if (bridges < min_bridges) min_bridges = bridges;
                    }
                }
                if (new_c == 0) {
                    ll use_ab2 = new_b;
                    if (use_ab2 <= Lab) {
                        bridges += use_ab2;
                        if (bridges < min_bridges) min_bridges = bridges;
                    }
                }
            }
        }

        // Option 3: Use AC bridges first
        bridges = 0;
        ll use_ac = min(C, A, Lca);
        bridges += use_ac;
        ll new_b2 = B + use_ac; // AC bridge converts C and A to B
        ll new_c2 = C - use_ac;
        if (new_b2 == 0 && new_c2 == 0) {
            if (bridges < min_bridges) min_bridges = bridges;
        } else {
            ll use_bc = min(new_b2, new_c2, Lbc);
            bridges += use_bc;
            new_b2 -= use_bc;
            new_c2 -= use_bc;
            if (new_b2 == 0 && new_c2 == 0) {
                if (bridges < min_bridges) min_bridges = bridges;
            } else {
                if (new_b2 == 0) {
                    ll use_ca = new_c2;
                    if (use_ca <= Lca) {
                        bridges += use_ca;
                        if (bridges < min_bridges) min_bridges = bridges;
                    }
                }
                if (new_c2 == 0) {
                    ll use_ab2 = new_b2;
                    if (use_ab2 <= Lab) {
                        bridges += use_ab2;
                        if (bridges < min_bridges) min_bridges = bridges;
                    }
                }
            }
        }
    }

    // Case 2: All Beta
    {
        ll a = A, c = C;
        ll bridges = 0;

        // Option 1: Use AC bridges first
        ll use_ac = min(a, c, Lca);
        bridges += use_ac;
        a -= use_ac;
        c -= use_ac;
        if (a == 0 && c == 0) {
            if (bridges < min_bridges) min_bridges = bridges;
        } else {
            if (a == 0) {
                ll use_bc = c;
                if (use_bc <= Lbc) {
                    bridges += use_bc;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
            if (c == 0) {
                ll use_ab = a;
                if (use_ab <= Lab) {
                    bridges += use_ab;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
        }

        // Option 2: Use AB bridges first
        bridges = 0;
        ll use_ab = min(A, B, Lab);
        bridges += use_ab;
        // Not directly applicable, need to think differently
        // Similar to case 1, but target is beta
    }

    // Case 3: All Gamma
    {
        ll a = A, b = B;
        ll bridges = 0;

        // Option 1: Use AB bridges first
        ll use_ab = min(a, b, Lab);
        bridges += use_ab;
        a -= use_ab;
        b -= use_ab;
        if (a == 0 && b == 0) {
            if (bridges < min_bridges) min_bridges = bridges;
        } else {
            if (a == 0) {
                ll use_bc = b;
                if (use_bc <= Lbc) {
                    bridges += use_bc;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
            if (b == 0) {
                ll use_ac = a;
                if (use_ac <= Lca) {
                    bridges += use_ac;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
        }

        // Option 2: Use AC bridges first
        bridges = 0;
        ll use_ac = min(A, C, Lca);
        bridges += use_ac;
        a -= use_ac;
        c = C - use_ac;
        if (a == 0 && c == 0) {
            if (bridges < min_bridges) min_bridges = bridges;
        } else {
            if (a == 0) {
                ll use_bc = c;
                if (use_bc <= Lbc) {
                    bridges += use_bc;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
            if (c == 0) {
                ll use_ab = a;
                if (use_ab <= Lab) {
                    bridges += use_ab;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
        }

        // Option 3: Use BC bridges first
        bridges = 0;
        ll use_bc = min(B, C, Lbc);
        bridges += use_bc;
        b -= use_bc;
        c -= use_bc;
        if (b == 0 && c == 0) {
            if (bridges < min_bridges) min_bridges = bridges;
        } else {
            if (b == 0) {
                ll use_ac = c;
                if (use_ac <= Lca) {
                    bridges += use_ac;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
            if (c == 0) {
                ll use_ab = b;
                if (use_ab <= Lab) {
                    bridges += use_ab;
                    if (bridges < min_bridges) min_bridges = bridges;
                }
            }
        }
    }

    if (min_bridges != LLONG_MAX) {
        return min_bridges;
    } else {
        return -1;
    }
}

int main() {
    ll A, B, C;
    ll Lab, Lbc, Lca;
    cin >> A >> B >> C;
    cin >> Lab >> Lbc >> Lca;

    ll res = LLONG_MAX;

    // Check all three target cases
    // Target Alpha
    {
        ll b = B, c = C;
        ll bridges = 0;

        // Option 1: BC first
        ll use_bc = min(b, c, Lbc);
        bridges += use_bc;
        b -= use_bc;
        c -= use_bc;
        if (b == 0 && c == 0) {
            if (bridges < res) res = bridges;
        } else {
            if (b == 0) {
                ll use_ca = c;
                if (use_ca <= Lca) {
                    bridges += use_ca;
                    if (bridges < res) res = bridges;
                }
            }
            if (c == 0) {
                ll use_ab = b;
                if (use_ab <= Lab) {
                    bridges += use_ab;
                    if (bridges < res) res = bridges;
                }
            }
        }

        // Option 2: AB first
        bridges = 0;
        ll use_ab = min(B, A, Lab);
        bridges += use_ab;
        ll new_b = B - use_ab;
        ll new_c = C + use_ab;
        if (new_b == 0 && new_c == 0) {
            if (bridges < res) res = bridges;
        } else {
            ll use_bc = min(new_b, new_c, Lbc);
            bridges += use_bc;
            new_b -= use_bc;
            new_c -= use_bc;
            if (new_b == 0 && new_c == 0) {
                if (bridges < res) res = bridges;
            } else {
                if (new_b == 0) {
                    ll use_ca = new_c;
                    if (use_ca <= Lca) {
                        bridges += use_ca;
                        if (bridges < res) res = bridges;
                    }
                }
                if (new_c == 0) {
                    ll use_ab2 = new_b;
                    if (use_ab2 <= Lab) {
                        bridges += use_ab2;
                        if (bridges < res) res = bridges;
                    }
                }
            }
        }

        // Option 3: AC first
        bridges = 0;
        ll use_ac = min(C, A, Lca);
        bridges += use_ac;
        ll new_b2 = B + use_ac;
        ll new_c2 = C - use_ac;
        if (new_b2 == 0 && new_c2 == 0) {
            if (bridges < res) res = bridges;
        } else {
            ll use_bc = min(new_b2, new_c2, Lbc);
            bridges += use_bc;
            new_b2 -= use_bc;
            new_c2 -= use_bc;
            if (new_b2 == 0 && new_c2 == 0) {
                if (bridges < res) res = bridges;
            } else {
                if (new_b2 == 0) {
                    ll use_ca = new_c2;
                    if (use_ca <= Lca) {
                        bridges += use_ca;
                        if (bridges < res) res = bridges;
                    }
                }
                if (new_c2 == 0) {
                    ll use_ab2 = new_b2;
                    if (use_ab2 <= Lab) {
                        bridges += use_ab2;
                        if (bridges < res) res = bridges;
                    }
                }
            }
        }
    }

    // Target Beta
    {
        ll a = A, c = C;
        ll bridges = 0;

        // Option 1: AC first
        ll use_ac = min(a, c, Lca);
        bridges += use_ac;
        a -= use_ac;
        c -= use_ac;
        if (a == 0 && c == 0) {
            if (bridges < res) res = bridges;
        } else {
            if (a == 0) {
                ll use_bc = c;
                if (use_bc <= Lbc) {
                    bridges += use_bc;
                    if (bridges < res) res = bridges;
                }
            }
            if (c == 0) {
                ll use_ab = a;
                if (use_ab <= Lab) {
                    bridges += use_ab;
                    if (bridges < res) res = bridges;
                }
            }
        }

        // Option 2: AB first
        bridges = 0;
        ll use_ab = min(A, B, Lab);
        bridges += use_ab;
        ll new_a = A - use_ab;
        ll new_c2 = C + use_ab;
        if (new_a == 0 && new_c2 == 0) {
            if (bridges < res) res = bridges;
        } else {
            ll use_bc = min(new_a, new_c2, Lbc);
            bridges += use_bc;
            new_a -= use_bc;
            new_c2 -= use_bc;
            if (new_a == 0 && new_c2 == 0) {
                if (bridges < res) res = bridges;
            } else {
                if (new_a == 0) {
                    ll use_bc2 = new_c2;
                    if (use_bc2 <= Lbc) {
                        bridges += use_bc2;
                        if (bridges < res) res = bridges;
                    }
                }
                if (new_c2 == 0) {
                    ll use_ab2 = new_a;
                    if (use_ab2 <= Lab) {
                        bridges += use_ab2;
                        if (bridges < res) res = bridges;
                    }
                }
            }
        }
    }

    // Target Gamma
    {
        ll a = A, b = B;
        ll bridges = 0;

        // Option 1: AB first
        ll use_ab = min(a, b, Lab);
        bridges += use_ab;
        a -= use_ab;
        b -= use_ab;
        if (a == 0 && b == 0) {
            if (bridges < res) res = bridges;
        } else {
            if (a == 0) {
                ll use_bc = b;
                if (use_bc <= Lbc) {
                    bridges += use_bc;
                    if (bridges < res) res = bridges;
                }
            }
            if (b == 0) {
                ll use_ac = a;
                if (use_ac <= Lca) {
                    bridges += use_ac;
                    if (bridges < res) res = bridges;
                }
            }
        }

        // Option 2: BC first
        bridges = 0;
        ll use_bc = min(B, C, Lbc);
        bridges += use_bc;
        b -= use_bc;
        c = C - use_bc;
        if (b == 0 && c == 0) {
            if (bridges < res) res = bridges;
        } else {
            if (b == 0) {
                ll use_ac = c;
                if (use_ac <= Lca) {
                    bridges += use_ac;
                    if (bridges < res) res = bridges;
                }
            }
            if (c == 0) {
                ll use_ab = b;
                if (use_ab <= Lab) {
                    bridges += use_ab;
                    if (bridges < res) res = bridges;
                }
            }
        }
    }

    if (res != LLONG_MAX) {
        cout << res << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}