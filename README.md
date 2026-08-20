# C++ Unit Test Automation — Quality Automation Project

A small, complete example of **unit test automation** in C++: a tiny library
(`BankAccount`, `string_utils`) paired with a fully automated **Google Test**
suite, wired into **GitHub Actions CI** so every push is verified automatically.

## What's being tested

| Module | What it does | Why it's a good test target |
|---|---|---|
| `BankAccount` | Deposit / withdraw / close, with strict business rules (no overdraft, no negative amounts, no actions on a closed account) | Stateful class — good for testing sequences of operations and exceptions |
| `string_utils` | `trim`, `toUpper`, `isPalindrome` | Pure functions — good for straightforward input/output edge cases |

The suite has **30 tests** covering:
- Normal / happy-path behavior
- Invalid input (zero, negative, empty)
- Boundary conditions (withdrawing exactly the full balance, empty strings)
- Error conditions (insufficient funds, operating on a closed account, double-close)

## Project structure

```
cpp-quality-automation/
├── include/               # Public headers
│   ├── bank_account.h
│   └── string_utils.h
├── src/                    # Implementation
│   ├── bank_account.cpp
│   └── string_utils.cpp
├── tests/                  # Google Test suites
│   ├── test_bank_account.cpp
│   └── test_string_utils.cpp
├── .github/workflows/ci.yml  # CI: builds + runs tests on every push
└── CMakeLists.txt          # Build config; fetches Google Test automatically
```

## How to build and run locally

Requires CMake ≥ 3.14 and a C++17 compiler. Google Test is downloaded and
built automatically via CMake's `FetchContent` — no manual install needed.

```bash
mkdir build && cd build
cmake ..
cmake --build . -j4
./run_tests
```

Or run via CTest (also used in CI):

```bash
ctest --output-on-failure
```

## Continuous Integration

`.github/workflows/ci.yml` runs the full build + test suite automatically on
every push and pull request to `main`. Push this repo to GitHub and the
"Actions" tab will show pass/fail status for every commit — no manual test
running required.

## Extending this project

Ideas to build on this as a portfolio piece:
- Add code coverage reporting with `gcov`/`lcov` and upload it as a CI artifact
- Add a `Transaction` class with a history log, and test ordering/rollback behavior
- Parameterize tests with `TEST_P` / `INSTANTIATE_TEST_SUITE_P` to cover many input combinations without duplicating test code
- Add a static analysis step (e.g. `cppcheck` or `clang-tidy`) to the CI workflow
