// Enumerates all n^n endofunctions f: {0, ..., n-1} -> {0, ..., n-1} and tallies:
//   - T_{n,k}: number of endofunctions whose iterated range collapses to size k
//              (Table 2 in the paper)
//   - L_{n,k}: number of endofunctions whose shortest cycle has length k
//              (Table 3 in the paper)
//   - M_{n,k}: number of endofunctions whose shortest cycle has length >= k
//              (Table 5 in the paper)
//
// Because the functional graph of an endofunction has outdegree 1 at every vertex,
// every connected component contains exactly one chordless directed cycle. The
// eventual range under iteration is the union of all cycle vertices.
//
// Usage:
//     g++ -O3 -std=c++17 src/endofunctions.cpp -o endofunctions
//     ./endofunctions [n]     (default: n = 7; n <= 8 supported)

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <vector>

using ll = long long;

// Returns {eventual_range_size, shortest_cycle_length} in O(n) time.
std::pair<int, int> analyseEndofunction(const std::vector<int>& f) {
    const int n = static_cast<int>(f.size());
    // state: 0 = unvisited, 1 = on current walk, 2 = finished
    std::vector<int> state(n, 0);
    std::vector<int> depth(n, 0);

    int range_size = 0;
    int min_cycle = n + 1;

    for (int i = 0; i < n; ++i) {
        if (state[i] != 0) continue;

        int curr = i;
        int d = 0;
        while (state[curr] == 0) {
            state[curr] = 1;
            depth[curr] = d++;
            curr = f[curr];
        }

        // If we hit a vertex on the current walk, we closed a new cycle.
        if (state[curr] == 1) {
            int cycle_len = d - depth[curr];
            range_size += cycle_len;
            min_cycle = std::min(min_cycle, cycle_len);
        }

        // Mark all vertices on this walk as finished.
        int x = i;
        while (state[x] == 1) {
            state[x] = 2;
            x = f[x];
        }
    }

    return {range_size, min_cycle};
}

int main(int argc, char* argv[]) {
    int n = (argc >= 2) ? std::atoi(argv[1]) : 7;
    if (n < 1 || n > 8) {
        std::cerr << "Error: n must be between 1 and 8.\n";
        return 1;
    }

    ll max_functions = 1;
    for (int i = 0; i < n; ++i) max_functions *= n;

    std::vector<ll> T(n + 1, 0);
    std::vector<ll> L(n + 1, 0);
    std::vector<int> func(n, 0);

    auto t1 = std::chrono::high_resolution_clock::now();

    for (ll id = 0; id < max_functions; ++id) {
        // Decode `id` in base n to obtain the function values f(0), ..., f(n-1).
        ll tmp = id;
        for (int i = n - 1; i >= 0; --i) {
            func[i] = static_cast<int>(tmp % n);
            tmp /= n;
        }

        auto [range_size, min_cycle] = analyseEndofunction(func);
        T[range_size]++;
        L[min_cycle]++;
    }

    auto t2 = std::chrono::high_resolution_clock::now();

    std::vector<ll> M(n + 2, 0);
    for (int k = n; k >= 1; --k) {
        M[k] = M[k + 1] + L[k];
    }

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();
    std::cout << "n = " << n << " | total endofunctions: " << max_functions
              << " | elapsed: " << ms << " ms\n";
    std::cout << "k\tT_{n,k}\t\tL_{n,k}\t\tM_{n,k}\n";
    for (int k = 1; k <= n; ++k) {
        std::cout << k << "\t" << T[k] << "\t\t" << L[k] << "\t\t" << M[k] << "\n";
    }
    return 0;
}