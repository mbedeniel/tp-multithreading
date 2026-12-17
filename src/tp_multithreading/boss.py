import os
from time import perf_counter

import numpy as np

from manager import QueueClient
from task import Task


NB_TASK = int(os.getenv("NB_TASK", "10"))
NB_MINION = int(os.getenv("NB_MINION", "2"))
TASK_SIZE = int(os.getenv("TASK_SIZE", "1000"))
WORKER_TYPE = os.getenv("WORKER_TYPE", "python")
RANDOM_SEED = int(os.getenv("RANDOM_SEED", "42"))


class Boss(QueueClient):
    def __init__(self):

        super().__init__()

        if NB_TASK <= 0 or NB_MINION <= 0 or TASK_SIZE <= 0:
            raise ValueError("Task count, minion count and size must be positive")

        if WORKER_TYPE not in ("python", "cpp"):
            raise ValueError("WORKER_TYPE must be python or cpp")

        if WORKER_TYPE == "cpp" and NB_TASK % NB_MINION != 0:
            raise ValueError("NB_TASK must be divisible by NB_MINION")

        start = perf_counter()

        # Ensure reproducible tasks
        np.random.seed(RANDOM_SEED)

        self.tasks = {}

        # Create NB_TASK tasks
        for i in range(NB_TASK):

            task = Task(identifier=i, size=TASK_SIZE)

            self.tasks[i] = task

            self.task_queue.put(task)

            print(f"Boss: Task {i} created.")

        # Send termination signals only to Python minions
        if WORKER_TYPE == "python":

            for _ in range(NB_MINION):
                self.task_queue.put(None)

        print("Boss: Waiting for results...")

        # Collect results
        results = {}

        for _ in range(NB_TASK):

            task = self.result_queue.get()

            results[task.identifier] = task

        wall_time = perf_counter() - start

        # Verify results
        print("\nBoss: Verifying results...")

        for identifier, task in sorted(results.items()):

            if np.allclose(task.a @ task.x, task.b):
                print(f"Task {identifier}: OK (time: {task.time:.6f} s)")

            else:
                print(f"Task {identifier}: FAILED")

        # Performance summary
        computation_times = [task.time for task in results.values()]

        total_computation_time = sum(computation_times)

        average_computation_time = total_computation_time / NB_TASK

        print("\n--- Performance Summary ---")

        print(f"Tasks: {NB_TASK}")
        print(f"Minions: {NB_MINION}")
        print(f"Task size: {TASK_SIZE}")

        print(f"Total computation time: {total_computation_time:.6f} s")
        print(f"Average computation time: {average_computation_time:.6f} s")
        print(f"Total elapsed time: {wall_time:.6f} s")


if __name__ == "__main__":
    Boss()