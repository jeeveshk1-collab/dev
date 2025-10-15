
# Generates 10 large test cases for "Transmuter’s Ledger"

def print_case(idx, abc, labs):
    print(f"Input {idx}:")
    print(f"{abc[0]} {abc[1]} {abc[2]}")
    print(f"{labs[0]} {labs[1]} {labs[2]}\n")

print("**Test Cases: **")

# 1) Already uniform (large), zero budgets
print_case(1, (2147483648, 0, 0), (0, 0, 0))

# 2) Zero budgets, not uniform (large)
print_case(2, (2147483648, 2147483648, 2147483648), (0, 0, 0))

# 3) All equal large, budgets exactly sufficient for each fixed half-sum
print_case(3, (1000000000, 1000000000, 1000000000), (1000000000, 1000000000, 1000000000))

# 4) Only A-target parity-feasible; fixed BC budget just insufficient (large)
print_case(4, (1500000000, 1500000001, 1500000001), (2147483648, 1500000000, 2147483648))

# 5) Two types present (large), only AB bridges allowed, budget exactly at fixed half-sum
print_case(5, (2000000000, 2000000000, 0), (2000000000, 0, 0))

# 6) Maximal counts and budgets (stress/overflow)
print_case(6, (2147483648, 2147483648, 2147483648), (2147483648, 2147483648, 2147483648))

# 7) Skewed distribution; only A-target parity-feasible but BC budget = 0 (large, infeasible)
print_case(7, (2147483648, 1, 1), (2147483648, 0, 2147483648))

# 8) Exactly one budget positive (BC) and equals required half-sum (large)
print_case(8, (2147483648, 2000000001, 2000000001), (0, 2000000001, 0))

# 9) A-target with singleton feasible x (narrow interval), large values
print_case(9, (1000000000, 2000000000, 1000000000), (500000000, 1500000000, 0))

# 10) C-target: fixed AB half-sum budget tight; negative (A-B)/2 giving z_min = 0; y tight (large)
print_case(10, (1000000000, 2000000000, 2000000000), (1500000000, 500000000, 0))
