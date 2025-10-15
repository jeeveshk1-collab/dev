
import sys
import re

def validate():
    data = sys.stdin.read()
    if data is None:
        return False

    # Split into lines, do not allow empty lines
    lines = data.splitlines()
    if len(lines) == 0:
        return False

    # Must be an even number of lines: 2 lines per test case
    if len(lines) % 2 != 0:
        return False

    # Strict format: each line must have exactly "d+ space d+ space d+"
    line_pattern = re.compile(r'^\d+ \d+ \d+$')
    LIMIT = 2**31  # inclusive upper bound

    for i in range(0, len(lines), 2):
        line1 = lines[i]
        line2 = lines[i + 1]

        # No leading/trailing spaces and exact single-space separation
        if not line_pattern.match(line1):
            return False
        if not line_pattern.match(line2):
            return False

        # Parse integers
        try:
            A_str, B_str, C_str = line1.split(' ')
            Lab_str, Lbc_str, Lca_str = line2.split(' ')
            A = int(A_str)
            B = int(B_str)
            C = int(C_str)
            Lab = int(Lab_str)
            Lbc = int(Lbc_str)
            Lca = int(Lca_str)
        except Exception:
            return False

        # Range checks
        for v in (A, B, C, Lab, Lbc, Lca):
            if v < 0 or v > LIMIT:
                return False

        # Structural property: A + B + C > 0
        # Use Python int to avoid overflow concerns.
        if A + B + C <= 0:
            return False

    return True

if __name__ == "__main__":
    print("True" if validate() else "False")
