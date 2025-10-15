# Overall Test Report for transmuters_ledger

**Error Code Legend:**

- **WA**: Wrong Answer
- **TLE**: Time Limit Exceeded
- **NZEC**: Non-Zero Exit Code
- **SIGSEGV**: Segmentation Fault
- **SIGABRT**: Abort Signal
- **SIGFPE**: Floating-Point Exception
- **RTE**: Other Runtime Error
- **CE**: Compilation Error

## Detailed Model Performance

### Model: `hunyuan-t1-dev-20250822`

| Run File | Status | Score | Avg Time (s) | Max Time (s) | Avg Mem (MB) | Max Mem (MB) | Errors (WA/TLE/RTE/CE) |
|---|---|---|---|---|---|---|---|
| `hunyuan-t1-dev-20250822/run_01.cpp` | ✅ PASS | 32/32/32 | 0.0169 | 0.0600 | 3.23 | 3.38 | 0/0/0/0 |
| `hunyuan-t1-dev-20250822/run_02.cpp` | ✅ PASS | 32/32/32 | 0.0128 | 0.0300 | 3.21 | 3.38 | 0/0/0/0 |
| `hunyuan-t1-dev-20250822/run_03.cpp` | ✅ PASS | 32/32/32 | 0.0156 | 0.0500 | 3.21 | 3.38 | 0/0/0/0 |
| `hunyuan-t1-dev-20250822/run_04.cpp` | ✅ PASS | 32/32/32 | 0.0088 | 0.0200 | 3.25 | 3.38 | 0/0/0/0 |
| `hunyuan-t1-dev-20250822/run_05.cpp` | ✅ PASS | 32/32/32 | 0.0138 | 0.0300 | 3.21 | 3.38 | 0/0/0/0 |
| `hunyuan-t1-dev-20250822/run_06.cpp` | ❌ FAIL | 28/32/32 | 0.0114 | 0.0200 | 3.21 | 3.38 | 4/0/0/0 |

### Model: `hunyuan-t1-latest`

| Run File | Status | Score | Avg Time (s) | Max Time (s) | Avg Mem (MB) | Max Mem (MB) | Errors (WA/TLE/RTE/CE) |
|---|---|---|---|---|---|---|---|
| `hunyuan-t1-latest/run_01.cpp` | ❌ FAIL | 23/32/32 | 0.0130 | 0.0200 | 3.18 | 3.25 | 9/0/0/0 |

### Model: `hunyuan-turbos-latest`

| Run File | Status | Score | Avg Time (s) | Max Time (s) | Avg Mem (MB) | Max Mem (MB) | Errors (WA/TLE/RTE/CE) |
|---|---|---|---|---|---|---|---|
| `hunyuan-turbos-latest/run_01.cpp` | ❌ CE | 0/0/32 | 0.0000 | 0.0000 | 0.00 | 0.00 | 0/0/0/32 |

### Model: `solution_bf.cpp`

| Run File | Status | Score | Avg Time (s) | Max Time (s) | Avg Mem (MB) | Max Mem (MB) | Errors (WA/TLE/RTE/CE) |
|---|---|---|---|---|---|---|---|
| `solution_bf.cpp` | ❌ FAIL | 22/32/32 | 0.0109 | 0.0200 | 3.27 | 3.38 | 0/0/10/0 |

### Model: `standard.cpp`

| Run File | Status | Score | Avg Time (s) | Max Time (s) | Avg Mem (MB) | Max Mem (MB) | Errors (WA/TLE/RTE/CE) |
|---|---|---|---|---|---|---|---|
| `standard.cpp` | ✅ PASS | 32/32/32 | 0.0125 | 0.0300 | 3.24 | 3.38 | 0/0/0/0 |

---

## Overall Model Comparison

| Model | Total Runs | Successful Runs | Failed Runs | Pass Rate |
|---|---|---|---|---|
| `hunyuan-t1-dev-20250822` | 6 | 5 | 1 | 83.3% |
| `hunyuan-t1-latest` | 1 | 0 | 1 | 0.0% |
| `hunyuan-turbos-latest` | 1 | 0 | 1 | 0.0% |
| `solution_bf.cpp` | 1 | 0 | 1 | 0.0% |
| `standard.cpp` | 1 | 1 | 0 | 100.0% |
