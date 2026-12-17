// Enumerates all N! permutations of {0, ..., N-1} and counts them by cycle type.
//
// Each cycle type (c_1, c_2, ..., c_N), where c_L is the number of cycles of
// length L, is packed into a single 64-bit integer in base (N + 1):
//     key = sum_{L=1}^{N} c_L * (N + 1)^(L - 1).
// Because c_L <= N for all L, digits never carry. This replaces an O(N log p(N))
// std::map<std::array<int, N>, int> lookup from an earlier version with an O(1)
// integer hash in std::unordered_map.
//
// Usage:
//     g++ -O3 -std=c++17 src/cycle_types.cpp -o cycle_types
//     ./cycle_types [N] [output.csv]      (defaults: N = 10, output.csv)

#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using ll = long long;

template <int N>
ll getCycleDecomposition(const std::array<int, N>& arr,
                         const std::array<ll, N>& Np1_pow) {
    std::bitset<N> used;
    ll cycles = 0;
    for (int i = 0; i < N; ++i) {
        if (used.test(i)) continue;
        used.set(i);
        int acc = 0;  // cycle length - 1
        int curr = arr[i];
        while (curr != i) {
            used.set(curr);
            curr = arr[curr];
            ++acc;
        }
        cycles += Np1_pow[acc];
    }
    return cycles;
}

template <int N>
void run(const std::string& out_path) {
    std::array<ll, N> Np1_pow;
    Np1_pow[0] = 1;
    for (int i = 1; i < N; ++i) {
        Np1_pow[i] = Np1_pow[i - 1] * (N + 1);
    }

    auto t1 = std::chrono::high_resolution_clock::now();

    std::unordered_map<ll, ll> counts;
    std::array<int, N> arr;
    for (int i = 0; i < N; ++i) arr[i] = i;

    do {
        counts[getCycleDecomposition<N>(arr, Np1_pow)]++;
    } while (std::next_permutation(arr.begin(), arr.end()));

    auto t2 = std::chrono::high_resolution_clock::now();

    // Sort by encoded key so output.csv is deterministic across runs.
    std::vector<std::pair<ll, ll>> rows(counts.begin(), counts.end());
    std::sort(rows.begin(), rows.end());

    // Derive E_{N,k} (shortest cycle == k) and D_{N,k} (shortest cycle >= k).
    std::array<ll, N + 1> E{};
    std::ofstream outfile(out_path);
    for (int i = 1; i <= N; ++i) outfile << "c" << i << ",";
    outfile << "count\n";

    for (const auto& [key, freq] : rows) {
        ll num = key;
        int min_cycle = 0;
        for (int i = 1; i <= N; ++i) {
            ll c = num % (N + 1);
            num /= (N + 1);
            if (c > 0 && min_cycle == 0) min_cycle = i;
            outfile << c << ",";
        }
        outfile << freq << "\n";
        E[min_cycle] += freq;
    }

    std::array<ll, N + 2> D{};
    for (int k = N; k >= 1; --k) {
        D[k] = D[k + 1] + E[k];
    }

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();
    std::cout << "N = " << N << " | distinct cycle types: " << rows.size()
              << " | elapsed: " << ms << " ms\n";
    std::cout << "k\tE_{N,k} (min cycle = k)\tD_{N,k} (min cycle >= k)\n";
    for (int k = 1; k <= N; ++k) {
        std::cout << k << "\t" << E[k] << "\t\t\t" << D[k] << "\n";
    }
    std::cout << "Wrote cycle-type histogram to " << out_path << "\n";
}

int main(int argc, char* argv[]) {
    int n = (argc >= 2) ? std::atoi(argv[1]) : 10;
    std::string out_path = (argc >= 3) ? argv[2] : "output.csv";

    switch (n) {
        case 1:  run<1>(out_path);  break;
        case 2:  run<2>(out_path);  break;
        case 3:  run<3>(out_path);  break;
        case 4:  run<4>(out_path);  break;
        case 5:  run<5>(out_path);  break;
        case 6:  run<6>(out_path);  break;
        case 7:  run<7>(out_path);  break;
        case 8:  run<8>(out_path);  break;
        case 9:  run<9>(out_path);  break;
        case 10: run<10>(out_path); break;
        case 11: run<11>(out_path); break;
        case 12: run<12>(out_path); break;
        default:
            std::cerr << "Error: N must be between 1 and 12.\n";
            return 1;
    }
    return 0;
}