# TP2

## Execution and Results

### 1. Execution

The program was executed using four separate terminals.

**Terminal 1 – Manager**
```bash
uv run ./src/tp_multithreading/manager.py
```

Output:
```text
QueueManager started.
```

**Terminal 2 – Minion 1**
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

**Terminal 3 – Minion 2**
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

**Terminal 4 – Boss**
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

### 2. Results Summary

| Metric | Result |
|---|---:|
| Tasks created | 10 |
| Tasks completed | 10 |
| Minions | 2 |
| Tasks processed by Minion 1 | 5 |
| Tasks processed by Minion 2 | 5 |
| Tasks successfully verified | 10 |
| Failed tasks | 0 |

#### Task Distribution

| Minion | Completed tasks |
|---|---|
| Minion 1 | 0, 3, 5, 7, 9 |
| Minion 2 | 1, 2, 4, 6, 8 |

### 3. Final Result

All 10 tasks were successfully executed and returned to the Boss.

The Boss successfully verified every result using the numerical condition:

\[
Ax \approx b
\]

**All tasks passed verification (10/10). No failures were reported.**
