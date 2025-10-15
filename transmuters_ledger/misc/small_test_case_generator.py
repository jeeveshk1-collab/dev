
# Generates 12 small test cases for "Transmuter’s Ledger"

print("**Test Cases: **")

# 1) Already uniform, zero budgets
print("Input 1:")
print("5 0 0")
print("0 0 0")
print()

# 2) Two different shards, exactly one move allowed (tight budget)
print("Input 2:")
print("1 1 0")
print("1 0 0")
print()

# 3) Two shards same type, budgets nonzero but no moves needed
print("Input 3:")
print("2 0 0")
print("1 1 1")
print()

# 4) Parity allows only C-target, but fixed AB budget insufficient -> impossible
print("Input 4:")
print("3 1 2")
print("1 5 5")
print()

# 5) All equal counts; A-target feasible exactly on fixed-pair budget; others irrelevant
print("Input 5:")
print("2 2 2")
print("0 2 0")
print()

# 6) End with all B (only parity-feasible option); tight budgets
print("Input 6:")
print("3 2 1")
print("1 0 2")
print()

# 7) End with all C; fixed AB requirement met; free var z tight
print("Input 7:")
print("3 1 2")
print("2 0 1")
print()

# 8) Not uniform and all budgets zero -> impossible
print("Input 8:")
print("1 1 0")
print("0 0 0")
print()

# 9) A-target with singleton feasible x (LB = UB), and y exactly at budget
print("Input 9:")
print("4 3 1")
print("1 2 0")
print()

# 10) B-target with fixed z exactly at budget; negative (A-C)/2 case
print("Input 10:")
print("1 4 3")
print("0 1 2")
print()

# 11) A-target where A' = 1 at the minimum (final positivity binds)
print("Input 11:")
print("1 2 0")
print("1 1 0")
print()

# 12) Exactly one positive budget but not the parity-feasible fixed pair -> impossible
print("Input 12:")
print("1 2 1")
print("0 2 0")
