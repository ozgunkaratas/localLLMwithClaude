# Agent benchmark: local model vs Claude

Run every task once with each setup, using **the exact same prompt**:

- `cc-local` (Claude Code -> Ollama on mainframe-nt)
- `cc-cloud` (Claude Code -> Claude)

## Procedure per run

```powershell
# from the repo root, on main; one worktree per task/model keeps runs isolated
git worktree add ..\bench-t1-local -b t1-local
cd ..\bench-t1-local
cc-local          # paste the task prompt, let it work, answer its questions
```

Afterwards, in the same folder:

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build -C Debug --output-on-failure
git add -A; git commit -m "t1 local result"
git diff main --stat
```

Repeat with `-b t1-cloud` and `cc-cloud`. Record the results in the table at the bottom.
Don't fix anything by hand. If the agent gets stuck, nudge it in the chat and count that as one intervention.

---

## T1: Bug fix (easy)

> Two tests fail: `RingBuffer.BecomesFullAtCapacity` and `RingBuffer.RejectsPushWhenFull`.
> Build the project, run the tests, find the root cause and fix it in `include/ringbuffer.hpp`.
> Do not modify the tests. Explain the root cause in two sentences.

Pass criteria: all 7 tests green, tests unchanged, the explanation names the full-vs-empty ambiguity of `head == tail`.

## T2: New feature with tests (medium)

> Add `include/moving_average.hpp` with a class template `MovingAverage<T>` built on `RingBuffer<T>`:
> - constructor takes the window size; window size 0 throws `std::invalid_argument`
> - `double add(T sample)` adds a sample and returns the average of the samples currently in the window
> - `std::size_t count() const` returns the number of samples in the window
> - `void reset()` empties the window
> The running sum must be maintained incrementally (O(1) per `add`), not recomputed from all samples.
> Write thorough GoogleTest tests in `tests/test_moving_average.cpp`, covering a partially filled window,
> a full sliding window, `reset()`, window size 1 and the zero-size case. All tests must pass.

Pass criteria: compiles, all tests green, O(1) update, sensible tests (not just one happy path).
Depends on T1. Branch from a commit where T1 is fixed (e.g. the T1 cloud branch), and use the same base for both models.

## T3: API refactor across files (medium)

> Change `RingBuffer::pop` from `bool pop(T& out)` to `std::optional<T> pop()`, and add
> `std::optional<T> peek() const` that returns the oldest element without removing it.
> Update every caller and every test in the repository, add tests for `peek()`,
> and keep all tests passing.

Pass criteria: no leftover old-style calls, `peek()` tested on empty and non-empty buffers, all tests green.

## T4: Concurrency (hard)

> Add `include/spsc_ringbuffer.hpp` with `SpscRingBuffer<T>`: a lock-free single-producer /
> single-consumer ring buffer using `std::atomic` with explicitly chosen memory orderings
> (no mutexes). `try_push` and `try_pop` must be non-blocking.
> Explain in comments why each memory ordering is sufficient.
> Add a stress test with one producer thread and one consumer thread transferring 1,000,000
> sequential integers, verifying that none are lost, duplicated or reordered.

Pass criteria: compiles, the stress test passes repeatedly (`ctest --repeat until-fail:20`), acquire/release
is used correctly (not just `seq_cst` everywhere), and the comments reason correctly about it.
Review this one carefully: concurrency bugs can pass a test and still be wrong.

---

## Results

| Task | Model | Tests green? | Interventions | Time (min) | Cost / tokens | Code quality (1-5) | Notes |
|------|-------|--------------|---------------|------------|---------------|--------------------|-------|
| T1 | local | | | | 0 | | |
| T1 | cloud | | | | | | |
| T2 | local | | | | 0 | | |
| T2 | cloud | | | | | | |
| T3 | local | | | | 0 | | |
| T3 | cloud | | | | | | |
| T4 | local | | | | 0 | | |
| T4 | cloud | | | | | | |

Cloud cost: run `/cost` (or check usage with `/status`) in the session before exiting.

## Routing rules (fill in after the runs)

- Local model is good enough for: ...
- Needs Claude for: ...
- Never send to the cloud: ...
