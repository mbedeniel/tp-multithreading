from manager import QueueClient


class Minion(QueueClient):

    def __init__(self):

        super().__init__()

        self.task = None

        print("Minion connected. Waiting for tasks...")

        while True:

            # Retrieve a task
            self.task = self.task_queue.get()

            # Termination signal
            if self.task is None:

                print("Minion: Stopping.")
                break

            print(f"Minion: Working on task {self.task.identifier}")

            # Execute task
            self.task.work()

            # Send result to boss
            self.result_queue.put(self.task)

            print(f"Minion: Task {self.task.identifier} completed.")


if __name__ == "__main__":

    Minion()
