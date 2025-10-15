# Detailed Report for `hunyuan-turbos-latest/run_01.cpp`

**Overall Status:** ❌ COMPILATION ERROR
**Score:** 0 / 32 (0 tests executed)

**Compilation Command:** `g++ -std=c++20 -O2 -w -o executable solution.cpp`

## Test Case Results

| Test Case | Status | Time (s) | Memory (MB) |
|---|---|---|---|
| `N/A` | `COMPILATION_ERROR` | 0.0000 | 0.00 |

## Failure Details

### Test: `N/A`

**Status:** `COMPILATION_ERROR`

**Compiler Output:**
```
solution.cpp: In function 'll compute_min(ll, ll, ll, ll, ll, ll)':
solution.cpp:180:9: error: 'c' was not declared in this scope
  180 |         c = C - use_ac;
      |         ^
solution.cpp: In function 'int main()':
solution.cpp:435:9: error: 'c' was not declared in this scope
  435 |         c = C - use_bc;
      |         ^
In file included from /usr/local/include/c++/15.2.0/string:53,
                 from /usr/local/include/c++/15.2.0/bits/locale_classes.h:42,
                 from /usr/local/include/c++/15.2.0/bits/ios_base.h:43,
                 from /usr/local/include/c++/15.2.0/ios:46,
                 from /usr/local/include/c++/15.2.0/bits/ostream.h:43,
                 from /usr/local/include/c++/15.2.0/ostream:42,
                 from /usr/local/include/c++/15.2.0/iostream:43,
                 from solution.cpp:1:
/usr/local/include/c++/15.2.0/bits/stl_algobase.h: In instantiation of 'constexpr const _Tp& std::min(const _Tp&, const _Tp&, _Compare) [with _Tp = long long int; _Compare = long long int]':
solution.cpp:17:24:   required from here
   17 |         ll use_bc = min(b, c, Lbc);
      |                     ~~~^~~~~~~~~~~
/usr/local/include/c++/15.2.0/bits/stl_algobase.h:285:17: error: '__comp' cannot be used as a function
  285 |       if (__comp(__b, __a))
      |           ~~~~~~^~~~~~~~~~

```
