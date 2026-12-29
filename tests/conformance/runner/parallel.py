"""Ordered, bounded dispatch for preparation and execution."""
from collections import deque
from itertools import islice


def bounded_map(pool, func, items, limit):
    # Python 3.11's Executor.map eagerly submits the entire input. Keep a
    # second batch ready per worker while reporting in stable plan order.
    items = iter(items)
    pending = deque(pool.submit(func, item) for item in islice(items, limit))
    while pending:
        yield pending.popleft().result()
        for item in islice(items, 1):
            pending.append(pool.submit(func, item))
