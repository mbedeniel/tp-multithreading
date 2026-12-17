# TP2 – Execution and Results

## 1. Execution

The program was executed using four separate terminals.

### Terminal 1 – Manager

```bash
uv run ./src/tp_multithreading/manager.py
```

Output:

```text
QueueManager started.
```

### Terminal 2 – Minion 1

```bash
uv run ./src/tp_multithreading/minion.py
```

Output:

```text
Minion connected. Waiting for tasks...
Minion: Working on task 0
Minion: Task 0 completed.
Minion: Working on task 3
Minion: Task 3 completed.
Minion: Working on task 5
Minion: Task 5 completed.
Minion: Working on task 7
Minion: Task 7 completed.
Minion: Working on task 9
Minion: Task 9 completed.
Minion: Stopping.
```

### Terminal 3 – Minion 2

```bash
uv run ./src/tp_multithreading/minion.py
```

Output:

```text
Minion connected. Waiting for tasks...
Minion: Working on task 1
Minion: Task 1 completed.
Minion: Working on task 2
Minion: Task 2 completed.
Minion: Working on task 4
Minion: Task 4 completed.
Minion: Working on task 6
Minion: Task 6 completed.
Minion: Working on task 8
Minion: Task 8 completed.
Minion: Stopping.
```

### Terminal 4 – Boss

```bash
uv run ./src/tp_multithreading/boss.py
```

Output:

```text
Boss: Task 0 created.
Boss: Task 1 created.
Boss: Task 2 created.
Boss: Task 3 created.
Boss: Task 4 created.
Boss: Task 5 created.
Boss: Task 6 created.
Boss: Task 7 created.
Boss: Task 8 created.
Boss: Task 9 created.
Boss: Waiting for results...

Boss: Verifying results...
Task 1: OK
Task 0: OK
Task 2: OK
Task 3: OK
Task 4: OK
Task 5: OK
Task 6: OK
Task 7: OK
Task 8: OK
Task 9: OK
```

## 2. Results Summary

| Metric | Result |
|---|---:|
| Tasks created | 10 |
| Tasks completed | 10 |
| Minions | 2 |
| Tasks processed by Minion 1 | 5 |
| Tasks processed by Minion 2 | 5 |
| Tasks successfully verified | 10 |
| Failed tasks | 0 |

### Task Distribution

| Minion | Completed tasks |
|---|---|
| Minion 1 | 0, 3, 5, 7, 9 |
| Minion 2 | 1, 2, 4, 6, 8 |

## 3. Final Result

All 10 tasks were successfully executed and returned to the Boss.

The Boss successfully verified every result using the numerical condition:

\[
Ax \approx b
\]

**All tasks passed verification (10/10). No failures were reported.**

---

# TP4 – Python/C++ Interoperability

## 1. Compilation

The C++ program was configured and compiled using CMake.

```bash
cmake -B build -S .
cmake --build build
```

The compilation completed successfully:

```text
[100%] Built target low_level
```

## 2. Execution

The program was executed using four separate terminals.

### Terminal 1 – Manager

```bash
uv run ./src/tp_multithreading/manager.py
```

Output:

```text
QueueManager started.
```

### Terminal 2 – Proxy

```bash
uv run ./src/tp_multithreading/proxy.py
```

Observed output:

```text
127.0.0.1 - - "GET / HTTP/1.1" 200 -
127.0.0.1 - - "POST / HTTP/1.1" 200 -
```

The same GET/POST sequence was repeated for all 10 tasks.

All HTTP requests returned status code 200.

### Terminal 3 – Boss

```bash
uv run ./src/tp_multithreading/boss.py
```

Output:

```text
Boss: Task 0 created.
Boss: Task 1 created.
Boss: Task 2 created.
Boss: Task 3 created.
Boss: Task 4 created.
Boss: Task 5 created.
Boss: Task 6 created.
Boss: Task 7 created.
Boss: Task 8 created.
Boss: Task 9 created.
Boss: Waiting for results...

Boss: Verifying results...
Task 0: OK
Task 1: OK
Task 2: OK
Task 3: OK
Task 4: OK
Task 5: OK
Task 6: OK
Task 7: OK
Task 8: OK
Task 9: OK
```

### Terminal 4 – C++ Minion

```bash
./build/low_level 10
```

Output:

```text
C++ Minion started.
Eigen threads: 12

Minion: Working on task 0
Minion: Task 0 completed in 0.389001 seconds.
Minion: Result 0 returned successfully.

Minion: Working on task 1
Minion: Task 1 completed in 0.543944 seconds.
Minion: Result 1 returned successfully.

Minion: Working on task 2
Minion: Task 2 completed in 0.76719 seconds.
Minion: Result 2 returned successfully.

Minion: Working on task 3
Minion: Task 3 completed in 0.0104304 seconds.
Minion: Result 3 returned successfully.

Minion: Working on task 4
Minion: Task 4 completed in 0.490818 seconds.
Minion: Result 4 returned successfully.

Minion: Working on task 5
Minion: Task 5 completed in 0.632299 seconds.
Minion: Result 5 returned successfully.

Minion: Working on task 6
Minion: Task 6 completed in 0.266964 seconds.
Minion: Result 6 returned successfully.

Minion: Working on task 7
Minion: Task 7 completed in 0.58815 seconds.
Minion: Result 7 returned successfully.

Minion: Working on task 8
Minion: Task 8 completed in 0.0826803 seconds.
Minion: Result 8 returned successfully.

Minion: Working on task 9
Minion: Task 9 completed in 0.0595013 seconds.
Minion: Result 9 returned successfully.

C++ Minion finished.
Tasks processed: 10
Total execution time: 88.948 seconds.
```

## 3. Results Summary

| Metric | Result |
|---|---:|
| Tasks created | 10 |
| Tasks processed by C++ Minion | 10 |
| Tasks successfully returned | 10 |
| Tasks successfully verified | 10 |
| Failed tasks | 0 |
| Eigen threads | 12 |
| Total execution time | 88.948 seconds |
| HTTP GET requests | 10 |
| HTTP POST requests | 10 |
| HTTP request failures | 0 |

### Individual Computation Times

| Task | Computation time (seconds) |
|---|---:|
| 0 | 0.389001 |
| 1 | 0.543944 |
| 2 | 0.767190 |
| 3 | 0.010430 |
| 4 | 0.490818 |
| 5 | 0.632299 |
| 6 | 0.266964 |
| 7 | 0.588150 |
| 8 | 0.082680 |
| 9 | 0.059501 |

## 4. Final Result

All 10 tasks were successfully retrieved, processed by the C++ Minion and returned to the Python Boss.

All HTTP requests completed successfully with status code 200.

The Boss verified all 10 returned results using:

\[
Ax \approx b
\]

**All tasks passed verification (10/10). No failures were reported.**
