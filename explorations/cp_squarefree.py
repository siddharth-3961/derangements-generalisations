"""Earlier exploration for the same competition (later scrapped):
maximise the number of edges in a C4-free (square-free) undirected graph on n
vertices using Google OR-Tools CP-SAT.
"""

from ortools.sat.python import cp_model


def main(n: int = 20, time_limit_s: float = 300.0) -> None:
    model = cp_model.CpModel()

    # Decision variables for the symmetric adjacency matrix.
    adjacency_matrix = {}
    for i in range(n):
        for j in range(i + 1, n):
            adjacency_matrix[i, j] = model.NewBoolVar(f"x_{i}_{j}")
            adjacency_matrix[j, i] = adjacency_matrix[i, j]

    # A graph is C4-free iff no two distinct vertices share >= 2 common neighbours.
    for i in range(n):
        for j in range(i + 1, n):
            common_neighbors = []
            for k in range(n):
                if k != i and k != j:
                    product = model.NewBoolVar(f"product_{i}_{j}_{k}")
                    model.AddMultiplicationEquality(
                        product, [adjacency_matrix[i, k], adjacency_matrix[j, k]]
                    )
                    common_neighbors.append(product)
            model.Add(sum(common_neighbors) <= 1)

    objective = sum(adjacency_matrix[i, j] for i in range(n) for j in range(i + 1, n))
    model.Maximize(objective)

    solver = cp_model.CpSolver()
    solver.parameters.max_time_in_seconds = time_limit_s
    solver.parameters.num_search_workers = 8

    status = solver.Solve(model)

    if status in (cp_model.OPTIMAL, cp_model.FEASIBLE):
        print("Solution found:")
        result_matrix = [[0] * n for _ in range(n)]
        acc = 0
        for i in range(n):
            for j in range(n):
                if i != j:
                    result_matrix[i][j] = solver.Value(adjacency_matrix[i, j])
                    acc += result_matrix[i][j]
        for row in result_matrix:
            print(row)
        print(f"Total number of vertices: {n}")
        print(f"Total number of edges: {acc // 2}")
    else:
        print("No solution found within the time limit.")


if __name__ == "__main__":
    main()