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
