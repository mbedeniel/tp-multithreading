# TP – Multithreading and Python/C++ Interoperability

## 1. Project context

This project was developed progressively through four practical sessions. It starts with a numerical task in Python and evolves into a multiprocessing application whose computation can also be performed by a C++ worker.

- **TP 1 – Numerical computation:** a `Task` represents a linear system \(Ax=b\). NumPy is used to solve the system and measure the computation time. A unit test checks the solution with `numpy.testing.assert_allclose`.
- **TP 2 – Multiprocessing:** a `Boss` creates tasks and places them in a shared task queue. Several Python `Minion` processes retrieve and execute the tasks. Completed tasks are returned through a result queue, and the Boss verifies them.
- **TP 3 – JSON serialization:** the Python `Task` class gains `to_json()` and `from_json()` methods, together with equality comparison. A unit test checks that a task remains equal after serialization and deserialization.
- **TP 4 – C++ interoperability and performance:** an HTTP proxy connects the Python queues to a C++ Minion. The C++ implementation reconstructs tasks from JSON, solves the linear systems with Eigen, and sends the results back to Python.

The final workflow tested in TP 4 is:

```text
Python Boss -> QueueManager -> HTTP Proxy -> C++ Minion
             <- QueueManager <- HTTP Proxy <- C++ Minion
```

The Python implementation uses the shared queues directly. The C++ implementation communicates with the same queues through the HTTP proxy.

## 2. Main components

| File | Role |
|---|---|
| `src/tp_multithreading/task.py` | Python task, NumPy computation, JSON serialization and deserialization |
| `src/tp_multithreading/test_task.py` | Unit tests for the numerical solution and JSON round trip |
| `src/tp_multithreading/manager.py` | `QueueManager` server and `QueueClient` connection to the shared queues |
| `src/tp_multithreading/boss.py` | Creates tasks, collects results and verifies the solutions |
| `src/tp_multithreading/minion.py` | Python worker process |
| `src/tp_multithreading/proxy.py` | HTTP interface between the Python queues and C++ workers |
| `low_level.cpp` | C++ `Task` implementation and C++ Minion |
| `CMakeLists.txt` | C++ build configuration and dependencies |

## 3. Task and numerical computation

Each task contains an identifier, a matrix `a`, vectors `b` and `x`, a matrix size, and a computation time. The numerical problem is:

\[
Ax=b
\]

The Python implementation solves it with `numpy.linalg.solve`. The C++ implementation uses Eigen's `PartialPivLU` solver. The randomly generated matrix is made strictly diagonally dominant by adding its size to the diagonal; this ensures that the generated square matrix is invertible.

The Python and C++ implementations exchange the same JSON fields: `identifier`, `size`, `a`, `b`, `x`, and `time`. In the C++ workflow, the Python Boss creates the task; the C++ Minion reconstructs it from JSON, performs the computation, and returns the completed task through the proxy.

## 4. Build and execution

### 4.1. Build the C++ executable

The C++ code uses C++17 and the following libraries (versions pinned in the supplied CMake configuration):

- **Eigen 5.0.1** for matrices, vectors and linear-system solving;
- **nlohmann/json 3.12.0** for JSON serialization and deserialization;
- **CPR 1.15.1** for HTTP requests;
- **OpenMP** for Eigen's supported multithreaded operations.

Configure and compile from the project root:

```bash
uv run cmake -B build -S .
uv run cmake --build build
```

The resulting executable is `build/low_level`.

### 4.2. Run with Python Minions

Start the components in separate terminals. Start the manager and proxy first, then the required Python Minion processes, and finally the Boss.

```bash
# Terminal 1: manager
uv run ./src/tp_multithreading/manager.py

# Terminal 2: HTTP proxy
uv run ./src/tp_multithreading/proxy.py

# Terminal 3: Python Minion 1
OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 \
uv run ./src/tp_multithreading/minion.py

# Terminal 4: Python Minion 2
OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 \
uv run ./src/tp_multithreading/minion.py

# Terminal 5: Boss (example: 12 tasks, 2 Minions, size 1000)
NB_TASK=12 NB_MINION=2 TASK_SIZE=1000 WORKER_TYPE=python RANDOM_SEED=42 \
OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 \
uv run ./src/tp_multithreading/boss.py
```

For a different number of Python Minions, start that many Minion processes and set `NB_MINION` to the same value in the Boss command.

### 4.3. Run with C++ Minions

Start a fresh manager and proxy. Then start the required C++ Minion processes and finally the Boss. The first argument to `low_level` is the number of tasks handled by that process; the second argument is the number of Eigen threads.

Example: 12 tasks, 2 C++ Minions, 6 tasks per Minion and 1 Eigen thread per Minion.

```bash
# Terminal 1: manager
uv run ./src/tp_multithreading/manager.py

# Terminal 2: HTTP proxy
uv run ./src/tp_multithreading/proxy.py

# Terminal 3: C++ Minion 1
./build/low_level 6 1

# Terminal 4: C++ Minion 2
./build/low_level 6 1

# Terminal 5: Boss
NB_TASK=12 NB_MINION=2 TASK_SIZE=1000 WORKER_TYPE=cpp RANDOM_SEED=42 \
uv run ./src/tp_multithreading/boss.py
```

For each new run, restart the manager and proxy so that the queues are empty. The C++ workers are started before the Boss and wait for tasks to become available. Do not start the Python Minions during a C++ run, because all workers would compete for tasks in the same queue.

### 4.4. Run the Python unit tests

```bash
uv run python -m unittest discover -s src
```

## 5. Performance experiments

### 5.1. Test environment

The tests were run on the following hardware. The exact processor model is intentionally not specified.

| Resource | Specification |
|---|---:|
| CPU cores | 10 |
| Logical processors | 12 |
| RAM | 16 GB |

### 5.2. Measurement method

The experiments varied the number of tasks, the number of Minion processes, and the matrix dimension. For the Python baseline, OpenBLAS/OMP/MKL thread counts were limited to one using environment variables. For C++, the Eigen thread count was passed as the second command-line argument to `low_level`.

The Boss used NumPy's random seed `42` to generate repeatable task data. For matching Python and C++ configurations, the Boss generated the input tasks in Python in both cases; only the worker implementation changed.

Two timing measurements are reported:

- **Average solve time:** the average of the per-task `time` values. This measures the numerical solve itself (`numpy.linalg.solve` or Eigen's `PartialPivLU::solve`).
- **Boss elapsed time:** the time measured by the Boss from the start of task creation until all results have been received. It includes task creation, queue operations, computation, and result transfer. It excludes starting the manager, proxy and worker processes, which were already running, and excludes the final numerical verification.

The C++ Minion also prints its own process duration. That value is not used in the comparison below because the C++ workers are started before the Boss and can spend time waiting for the first task. The Boss elapsed time is used consistently for the end-to-end comparison.

The configurations in the main comparison were measured once. The Eigen thread-count study was a separate run, with its own one-thread baseline. The figures are therefore useful observations from this machine, not statistical benchmarks; run-to-run variation may affect the exact values.

### 5.3. Python versus C++ results

For Experiments 1–5 and 7, each language used one numerical thread per worker. Experiment 6 used the same single-thread setting with a smaller matrix. The C++ thread-count experiment is reported separately in the next section.

| Experiment | Tasks | Matrix size | Minions | Python avg. solve (s) | C++ avg. solve (s) | Python Boss elapsed (s) | C++ Boss elapsed (s) |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 12 | 1000 × 1000 | 1 | 0.040809 | 0.081584 | 1.416742 | 28.829779 |
| 2 | 12 | 1000 × 1000 | 2 | 0.056114 | 0.092824 | 1.178503 | 21.437747 |
| 3 | 12 | 1000 × 1000 | 4 | 0.069586 | 0.094896 | 1.266932 | 21.537627 |
| 4 | 6 | 1000 × 1000 | 2 | 0.052494 | 0.104600 | 0.854761 | 10.985725 |
| 5 | 24 | 1000 × 1000 | 2 | 0.061064 | 0.094632 | 2.319750 | 43.274796 |
| 6 | 12 | 500 × 500 | 2 | 0.016449 | 0.012905 | 0.702587 | 12.150001 |
| 7 | 12 | 1500 × 1500 | 2 | 0.159128 | 0.305557 | 2.273950 | 41.602719 |

All tasks were successfully returned and verified in every experiment: the Boss reported 100% successful verification for both implementations.

### 5.4. Effect of Eigen internal multithreading

A separate experiment used 12 tasks of size 1500 × 1500 and 2 C++ Minion processes. Only the number of Eigen threads per Minion was changed. The one-thread row is a repeated baseline run for this experiment.

| Eigen threads per Minion | Total solve time (s) | Average solve time (s) | Boss elapsed time (s) |
|---:|---:|---:|---:|
| 1 | 3.661756 | 0.305146 | 40.638632 |
| 2 | 2.641061 | 0.220088 | 39.945676 |
| 4 | 1.982788 | 0.165232 | 40.565224 |

Increasing Eigen from 1 to 4 threads reduced the average solve time by approximately 45.9%. However, the Boss elapsed time remained around 40 seconds. This indicates that reducing the numerical computation time did not substantially reduce the total workflow time; the remaining time is spent outside the solver, notably in task handling and the HTTP/JSON communication path.

## 6. Discussion

### 6.1. Number of Minions

With 12 tasks of size 1000 × 1000, moving from one to two Minions reduced the Boss elapsed time in both implementations. Moving from two to four Minions did not provide a further improvement: Python increased slightly from 1.179 s to 1.267 s, while C++ remained almost unchanged at approximately 21.5 s. More worker processes therefore did not automatically produce better performance. CPU contention and the communication path can limit the benefit of adding workers.

### 6.2. Number of tasks

With two Minions and matrix size fixed at 1000 × 1000, the Boss elapsed time increased as the workload grew from 6 to 12 and then 24 tasks. The C++ elapsed times were approximately proportional to the number of tasks in these runs. This is consistent with the additional solve and data-transfer work required for each task.

### 6.3. Matrix dimension

Increasing the matrix dimension increased the average solve time in both implementations. At size 500, C++ had the lower average solve time (0.012905 s versus 0.016449 s). At size 1000 and 1500, Python had the lower average solve time with one numerical thread. The relative performance therefore depends on the matrix size and on the numerical libraries and solver implementations being compared; these results do not establish that one programming language is always faster than the other.

### 6.4. Computation time versus end-to-end time

The C++ workflow was substantially slower in Boss elapsed time in every paired experiment, even when its numerical solve time was competitive. This is not a pure comparison of Python and C++ execution speed: Python Minions access the manager queues directly, whereas C++ Minions transfer each task through HTTP and JSON using the Python proxy.

The current proxy uses Python's synchronous `HTTPServer`, and each task contains a matrix serialized as a JSON array. Serial request handling and JSON encoding/decoding are therefore plausible contributors to the measured overhead. In addition, the current Python `Task.from_json()` constructs a `Task` before replacing its generated arrays with the values from JSON; this means that the C++ result-return path performs an unnecessary temporary task initialization. These are potential contributors, not separately measured components: the experiments did not time each part of the communication pipeline, so their individual costs cannot be quantified from these results alone.

### 6.5. Eigen multithreading

Eigen's additional threads substantially reduced the measured solve time for the 1500 × 1500 matrices. The end-to-end time barely changed, which confirms that the solver is not the only important cost in the C++ workflow. Optimizing the numerical kernel alone is insufficient while data transfer and serialization dominate the overall execution time.

## 7. Conclusion

The project successfully progressed from a single Python numerical task to a multiprocessing application and then to a mixed Python/C++ implementation. JSON serialization made it possible to reconstruct the same task in C++, while the HTTP proxy connected the C++ Minions to the existing Python queues. All tested tasks were successfully processed and verified using \(Ax \approx b\).

The performance measurements show that the fastest solver and the fastest complete application are not necessarily the same. NumPy/OpenBLAS provided lower average solve times for the 1000 × 1000 and 1500 × 1500 cases in the single-thread comparisons, while Eigen was faster for the 500 × 500 case. Eigen multithreading improved the C++ solve time further, with four threads reducing the average solve time by about 45.9% compared with one thread in the 1500 × 1500 test.

Despite these solver improvements, the C++ end-to-end execution remained much slower because its tasks pass through the HTTP proxy and JSON serialization layer. The main lesson from the experiments is that application performance depends not only on the numerical algorithm, but also on data representation, serialization, communication and process coordination.

The measurements are single runs and should be interpreted as observations for this configuration rather than definitive benchmarks. A more optimized proxy or a more compact data-transfer format could reduce communication overhead, but those changes were outside the scope of the experiments reported here.
