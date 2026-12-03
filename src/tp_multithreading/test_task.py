import unittest

import numpy as np
from task import Task


class TestWorkMethods(unittest.TestCase):
    def test_x(self):
        task = Task()
        task.work()
        np.testing.assert_allclose(task.a @ task.x, task.b)


if __name__ == "__main__":
    unittest.main()
