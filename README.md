Handles ollama local LLM running on win11 with i9 14900kf / 64gb ram / rtx5080 + connecting to an ubuntu 22.04, connecting to a rpi3, all on the same network.


# agent-bench

A tiny C++ repo for comparing a local LLM (Ollama) and Claude, using the same coding agent (Claude Code).
It contains a fixed-capacity ring buffer with a deliberately planted bug: 2 of 7 tests fail on `main`.

See `TASKS.md` for the four benchmark tasks, the procedure and the results table.

Requirements: CMake 3.20+, a C++17 compiler (MSVC, GCC or Clang), Git, internet access on first configure.