
# Transmuter's Ledger - Output Checker Module

from typing import Tuple, Optional
import os

def _is_digit_string(s: str) -> bool:
    # Accept optional leading '+' or '-' followed by at least one digit; no other chars
    if not s:
        return False
    if s[0] in '+-':
        return s[1:].isdigit() and len(s[1:]) > 0
    return s.isdigit()

def _strip_single_trailing_newline(s: str) -> Tuple[str, bool]:
    # Allow at most a single trailing newline at EOF, support both \n and \r\n
    if s.endswith("\r\n"):
        return s[:-2], True
    if s.endswith("\n"):
        return s[:-1], True
    return s, False

def _has_any_whitespace(s: str) -> bool:
    # Any whitespace is forbidden in the output token (strict format)
    return any(c.isspace() for c in s)

def _parse_input(input_text: str) -> Tuple[int, int, int, int, int, int]:
    # Parse at least six integers (A, B, C, L_ab, L_bc, L_ca) from input.
    # The official input format is two lines with 3 integers each; we accept any whitespace.
    toks = input_text.split()
    if len(toks) < 6:
        raise ValueError(f"Input parse error: expected at least 6 integers, got {len(toks)}")
    try:
        A = int(toks[0]); B = int(toks[1]); C = int(toks[2])
        Lab = int(toks[3]); Lbc = int(toks[4]); Lca = int(toks[5])
    except Exception as e:
        raise ValueError("Input parse error: non-integer token encountered") from e
    return A, B, C, Lab, Lbc, Lca

def _count_positive(*vals: int) -> int:
    return sum(1 for v in vals if v > 0)

def _strict_single_int_output(output_text: str) -> Tuple[bool, Optional[int], str]:
    # Enforce: exactly one integer token, optionally followed by a single trailing newline (CRLF or LF)
    if output_text is None:
        return False, None, "Output is missing"
    # Allow a single trailing newline at EOF
    body, _ = _strip_single_trailing_newline(output_text)
    # Now, body must not contain any newline or carriage return
    if "\n" in body or "\r" in body:
        return False, None, "Expected a single line with one integer; found multiple lines"
    if body == "":
        return False, None, "Empty output"
    # No extra whitespace anywhere
    if _has_any_whitespace(body):
        return False, None, "Unexpected whitespace around or inside the number; expected a single integer token"
    if not _is_digit_string(body):
        return False, None, f"Expected an integer, got '{body}'"
    try:
        val = int(body)
    except Exception:
        return False, None, f"Could not parse integer '{body}'"
    return True, val, "OK"

def check(input_text: str, output_text: str) -> Tuple[bool, str]:
    # Parse input
    try:
        A, B, C, Lab, Lbc, Lca = _parse_input(input_text)
    except ValueError as e:
        # If input is malformed, we cannot judge output; fail loudly
        return (False, str(e))
    case_prefix = "Case 1: "
    # Parse output strictly
    ok, val, msg = _strict_single_int_output(output_text)
    if not ok:
        return (False, case_prefix + msg)
    assert val is not None
    # Basic invariants
    total = A + B + C
    total_budget = Lab + Lbc + Lca
    pos_types = _count_positive(A, B, C)
    already_uniform = (pos_types == 1)

    # Trivial, strictly checkable cases:
    # 1) Already uniform => minimal bridges = 0; any other answer is invalid.
    if already_uniform:
        if val != 0:
            return (False, f"{case_prefix}already uniform (A={A}, B={B}, C={C}); expected 0, got {val}")
        return (True, "OK")

    # 2) No bridges allowed and not already uniform => impossible; only -1 is acceptable.
    if total_budget == 0:
        if val != -1:
            return (False, f"{case_prefix}no bridges allowed (all budgets 0) and rack not uniform; expected -1, got {val}")
        return (True, "OK")

    # 3) Exactly two shards present
    if total == 2:
        # Possibilities: (2,0,0) handled by already_uniform above; here we must have one of each of two types.
        # Only one bridge is possible, and it must be the pair of the two present types.
        if A == 1 and B == 1 and C == 0:
            required = 1
            if val == -1:
                if Lab >= 1:
                    return (False, f"{case_prefix}one AB bridge is possible (Lab≥1); expected 1, got -1")
                else:
                    # If Lab == 0, -1 is valid and minimal; this holds even if other budgets > 0.
                    return (True, "OK")
            if val != required:
                return (False, f"{case_prefix}with counts (1,1,0), exactly one AB bridge is needed; expected {required}, got {val}")
            if Lab < 1:
                return (False, f"{case_prefix}AB budget insufficient (Lab=0) for required single bridge; got {val}")
            return (True, "OK")
        if B == 1 and C == 1 and A == 0:
            required = 1
            if val == -1:
                if Lbc >= 1:
                    return (False, f"{case_prefix}one BC bridge is possible (Lbc≥1); expected 1, got -1")
                else:
                    return (True, "OK")
            if val != required:
                return (False, f"{case_prefix}with counts (0,1,1), exactly one BC bridge is needed; expected {required}, got {val}")
            if Lbc < 1:
                return (False, f"{case_prefix}BC budget insufficient (Lbc=0) for required single bridge; got {val}")
            return (True, "OK")
        if C == 1 and A == 1 and B == 0:
            required = 1
            if val == -1:
                if Lca >= 1:
                    return (False, f"{case_prefix}one CA bridge is possible (Lca≥1); expected 1, got -1")
                else:
                    return (True, "OK")
            if val != required:
                return (False, f"{case_prefix}with counts (1,0,1), exactly one CA bridge is needed; expected {required}, got {val}")
            if Lca < 1:
                return (False, f"{case_prefix}CA budget insufficient (Lca=0) for required single bridge; got {val}")
            return (True, "OK")
        # Any other arrangement with total=2 is already uniform, handled earlier.

    # General necessary conditions for any non-negative k (we cannot verify optimality or feasibility fully):
    if val == -1:
        # Cannot further validate feasibility without solving. Accept.
        return (True, "OK")
    # k must be non-negative and cannot exceed total-1 (must leave at least 1 shard)
    if val < 0:
        return (False, f"{case_prefix}expected -1 or a non-negative integer, got {val}")
    if total <= 0:
        # Per constraints, this should not occur; but if it does, any non-negative k is invalid.
        return (False, f"{case_prefix}invalid input total A+B+C={total} (must be >0)")
    max_possible_by_count = total - 1
    if val > max_possible_by_count:
        return (False, f"{case_prefix}number of bridges {val} exceeds maximum possible {max_possible_by_count} (must leave at least one shard)")
    # Cannot use more bridges than total budget across pairs
    if val > total_budget:
        return (False, f"{case_prefix}number of bridges {val} exceeds total budget {total_budget}")
    # k=0 implies initial uniformity, which we've already excluded
    if val == 0:
        return (False, f"{case_prefix}cannot reach a uniform rack in 0 bridges; initial rack has multiple types")
    # Otherwise, we cannot further check feasibility without solving. Accept.
    return (True, "OK")


if __name__ == "__main__":
    # Optional CLI: read inputs from environment-provided paths and print True/False
    in_path = os.environ.get("INPUT_PATH")
    out_path = os.environ.get("OUTPUT_PATH")
    if in_path is not None and out_path is not None:
        try:
            with open(in_path, "r", encoding="utf-8") as f_in:
                input_text = f_in.read()
            with open(out_path, "r", encoding="utf-8") as f_out:
                output_text = f_out.read()
            ok, _ = check(input_text, output_text)
            print("True" if ok else "False")
        except Exception:
            # If reading files fails, be conservative
            print("False")
