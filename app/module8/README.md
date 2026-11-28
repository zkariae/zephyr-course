# Module 8 — Unit tests (ztest), coverage

Module under test: `app/module8/ring_buf` (circular FIFO, `rb_` API).
Tests: `app/module8/tests/ring_buf` (spec in `TEST_SPEC.md`), run on `native_sim`.

## Task 1 — Ring buffer tests (tag `l8-task1`)

### Assignment
Fill in the 7 stub ZTEST bodies of `tests/ring_buf/src/test_ring_buf.c`
according to `TEST_SPEC.md`.

| Suite | Tests |
|---|---|
| `ring_buf_init` | fresh state (provided), reinit clears state |
| `ring_buf_push_pop` | single push/pop, FIFO order, push past capacity (`-ENOSPC`) |
| `ring_buf_boundaries` | peek does not consume, `pop(NULL)` (`-EINVAL`), is_full after fill |

### Run
```
west twister -T app/module8/tests/ring_buf -p native_sim -O app/module8/twister-out
```

### Result
```
SUITE PASS - 100.00% [ring_buf_boundaries]: pass = 3, fail = 0, skip = 0, total = 3
SUITE PASS - 100.00% [ring_buf_init]: pass = 2, fail = 0, skip = 0, total = 2
SUITE PASS - 100.00% [ring_buf_push_pop]: pass = 3, fail = 0, skip = 0, total = 3
INFO - 8 of 8 executed test cases passed (100.00%)
```

## Task 2 — Coverage report (tag `l8-task2`)

### Run
```
west twister -T app/module8/tests/ring_buf -p native_sim -O app/module8/twister-out \
    --coverage --coverage-tool gcovr --gcov-tool gcov --coverage-basedir app/module8/ring_buf
```

Report: [twister-out/coverage/index.html](twister-out/coverage/index.html)

### Result (`ring_buf.c`)
| Lines | Functions | Branches |
|---|---|---|
| 81.4 % (35/43) | 100.0 % (7/7) | 64.3 % (9/14) |

### Uncovered paths and the tests that would cover them
| Lines | Path | Missing test |
|---|---|---|
| 24–25 | `rb_init` with invalid capacity | `rb_init(0)`, `rb_init(RING_BUF_MAX_CAPACITY + 1)` -> `-EINVAL` |
| 57–58 | `rb_pop` on an empty buffer | `pop(&v)` right after init -> `-ENODATA` |
| 71–72 | `rb_peek(NULL)` | `rb_peek(NULL)` -> `-EINVAL` |
| 75–76 | `rb_peek` on an empty buffer | `peek(&v)` right after init -> `-ENODATA` |

The spec only covers the happy paths plus `-ENOSPC` and `pop(NULL)`.
