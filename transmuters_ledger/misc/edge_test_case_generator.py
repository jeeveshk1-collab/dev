
# Generate 10 edge test cases for "Transmuter’s Ledger"

def main():
    M = 2**31  # 2147483648

    cases = [
        # 1) Already uniform; zero budgets
        ((1, 0, 0), (0, 0, 0)),

        # 2) Not uniform; all budgets zero => impossible
        ((1, 1, 0), (0, 0, 0)),

        # 3) Only two types present; fixed half-sum equals budget; tight z bound
        ((4, 2, 0), (3, 0, 1)),

        # 4) Parity gates to only one target; its fixed-pair budget insufficient => impossible
        ((2, 2, 3), (1, 10, 10)),

        # 5) All equal counts; only fixed-pair budgets can enable; one insufficient => impossible
        ((7, 7, 7), (0, 6, 0)),

        # 6) A-only feasible with B < C; negative difference forcing x_min = 0; tight budgets
        ((10, 3, 7), (0, 5, 2)),

        # 7) Final-positivity upper bound binds exactly (A' = 1); budgets non-restrictive otherwise
        ((1, 6, 0), (100, 3, 100)),

        # 8) Very large values at 2^31; check overflow handling; single fixed-pair budget large enough
        ((M, M, M), (0, M, 0)),

        # 9) Large skewed distribution; only B-only parity feasible; fixed-pair budgets exact
        ((1000000000, 999999999, 0), (500000000, 0, 500000000)),

        # 10) Feasible interval width zero due to z ≤ L_ca = 0 and x ≥ (B−C)/2; all tight
        ((10, 8, 2), (3, 5, 0)),
    ]

    print("**Test Cases: **")
    for i, (abc, lim) in enumerate(cases, 1):
        print(f"Input {i}:")
        print(f"{abc[0]} {abc[1]} {abc[2]}")
        print(f"{lim[0]} {lim[1]} {lim[2]}")
        if i != len(cases):
            print()

if __name__ == "__main__":
    main()
