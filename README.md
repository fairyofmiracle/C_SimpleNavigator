# SimpleNavigator

Compact **C** project for experimenting with classic **graph algorithms** through a small console app: load a graph from a file, traverse it, compute shortest paths, build an MST, and solve TSP with several strategies.


## Highlights

- **Graph representation**: adjacency matrix (loaded from a text file)
- **Traversals**: DFS (iterative), BFS
- **Shortest paths**: Dijkstra (between two vertices), Floyd–Warshall (all pairs)
- **Minimum spanning tree**: Prim
- **TSP**:
  - Ant Colony Optimization (ACO)
  - Held–Karp (DP)
  - Nearest Neighbor (greedy)
- **CLI**: interactive menu for running algorithms and printing results
- **DOT export**: save a `.dot` file for visualization

## Build

From the repository root:

```bash
cd src
make
```

Common targets:
- `make` / `make all`
- `make test`
- `make clean`

## Run

After building:

```bash
./graph_cli
```

On Windows, depending on your toolchain, the binary may be `graph_cli.exe`.

## Input format (adjacency matrix)

- Vertices are numbered from **1**
- Weights are **positive integers**
- `0` means “no edge”

Example:

```text
0 2 0 1
2 0 3 0
0 3 0 4
1 0 4 0
```

Sample graphs live in `src/data/`.

## Project structure

- `src/graph/`: graph data structure + import/export
- `src/algorithm/`: algorithms implementation (traversals, paths, MST, TSP)
- `src/stack/`, `src/queue/`: small helpers used by traversals
- `src/cli/`: console interface + file processing
- `src/data/`: example graphs

## Authors

Team project by:
- Alёна
- Anton
- Maksim

## License

MIT — see `LICENSE`.

---

Made with patience, late-night debugging, and an adjacency matrix that eventually agreed to show the path.

