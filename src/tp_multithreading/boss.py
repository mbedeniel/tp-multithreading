import numpy as np

from manager import QueueClient
from task import Task

NB_TASK = 10
NB_MINION = 2

class Boss(QueueClient):

    def __init__(self):

        super().__init__()

        self.tasks = {}

        # Create NB_TASK tasks
        for i in range(NB_TASK):

            task = Task(identifier=i)

            self.tasks[i] = task

            self.task_queue.put(task)

            print(f"Boss: Task {i} created.")

        # Send termination signals to NB_MINION minions
        for _ in range(NB_MINION):

            self.task_queue.put(None)

        print("Boss: Waiting for results...")

        # Collect results
        results = {}

        for _ in range(NB_TASK):

            task = self.result_queue.get()

            results[task.identifier] = task

        # Verify results
        print("\nBoss: Verifying results...")

        for identifier, task in results.items():

            if np.allclose(task.a @ task.x, task.b):

                print(f"Task {identifier}: OK")

            else:

                print(f"Task {identifier}: FAILED")


if __name__ == "__main__":

    Boss()
