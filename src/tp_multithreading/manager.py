import queue
from multiprocessing.managers import BaseManager


HOST = "localhost"
PORT = 5000
AUTHKEY = b"password"


class QueueManager(BaseManager):

    task_queue = queue.Queue()
    result_queue = queue.Queue()


# Register methods on the server
QueueManager.register(
    "get_task_queue",
    callable=lambda: QueueManager.task_queue
)

QueueManager.register(
    "get_result_queue",
    callable=lambda: QueueManager.result_queue
)


class QueueClient(BaseManager):

    def __init__(self):

        super().__init__(
            address=(HOST, PORT),
            authkey=AUTHKEY
        )

        self.connect()

        self.task_queue = self.get_task_queue()
        self.result_queue = self.get_result_queue()


# Register methods on the client
QueueClient.register("get_task_queue")
QueueClient.register("get_result_queue")


if __name__ == "__main__":

    manager = QueueManager(
        address=(HOST, PORT),
        authkey=AUTHKEY
    )

    print("QueueManager started.")

    manager.get_server().serve_forever()
