"""Scratch helper from the earlier C4-free graph exploration:
checks whether an undirected adjacency matrix contains a 4-cycle.
"""

import numpy as np


def has_four_cycle(adj: np.ndarray) -> bool:
    """Return True if any pair of distinct vertices has >= 2 common neighbours."""
    common_neighbours = adj @ adj
    np.fill_diagonal(common_neighbours, 0)
    return bool(common_neighbours.max() >= 2)


if __name__ == "__main__":
    # Example: 5-cycle C5 has no 4-cycles; adding a chord creates one.
    c5 = np.array(
        [
            [0, 1, 0, 0, 1],
            [1, 0, 1, 0, 0],
            [0, 1, 0, 1, 0],
            [0, 0, 1, 0, 1],
            [1, 0, 0, 1, 0],
        ],
        dtype=np.uint32,
    )
    print("C5 has 4-cycle:", has_four_cycle(c5))