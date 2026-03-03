#include <iostream>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <vector>
#include <chrono>
#include <random>
#include <fstream>
#include "../ConcurrentHashMap.h"

using namespace std;
using Clock = chrono::high_resolution_clock;

constexpr int NUM_KEYS = 100000;
constexpr int OPS_PER_THREAD = 200000;

// =======================
// Mutex Protected Map
// =======================

class MutexMap {
private:
    unordered_map<int, int> map_;
    mutex mtx_;

public:
    void insert(int key, int value) {
        lock_guard<mutex> lock(mtx_);
        map_[key] = value;
    }

    bool get(int key) {
        lock_guard<mutex> lock(mtx_);
        return map_.find(key) != map_.end();
    }
};

// =======================
// Benchmark Function
// =======================

template<typename MapType>
double run_benchmark(MapType& map, int num_threads) {

    auto start = Clock::now();

    vector<thread> threads;

    for (int t = 0; t < num_threads; ++t) {
        threads.emplace_back([&map]() {

            std::mt19937 gen(std::random_device{}());
            std::uniform_int_distribution<int> dist(1, NUM_KEYS);

            for (int i = 0; i < OPS_PER_THREAD; ++i) {

                int key = dist(gen);

                if (i % 5 == 0) {
                    map.insert(key, key);
                } else {
                    map.get(key);
                }
            }
        });
    }

    for (auto& th : threads) {
        th.join();
    }

    auto end = Clock::now();

    chrono::duration<double> duration = end - start;

    double total_ops = (double)num_threads * OPS_PER_THREAD;
    return total_ops / duration.count();  // ops per second
}

// =======================
// MAIN
// =======================

int main() {

    vector<int> thread_counts = {1, 2, 4, 8};
    ofstream csv("results.csv");
    csv << "Threads,ConcurrentHashMap,MutexMap\n";

    cout << "Running benchmarks...\n";

    for (int t : thread_counts) {

        ConcurrentHashMap<int, int> cmap;
        double c_throughput = run_benchmark(cmap, t);

        MutexMap mmap;
        double m_throughput = run_benchmark(mmap, t);

        csv << t << ","
            << c_throughput << ","
            << m_throughput << "\n";

        cout << "Threads: " << t
             << " | CHM: " << c_throughput/1e6
             << " M ops/sec"
             << " | Mutex: " << m_throughput/1e6
             << " M ops/sec\n";
    }

    csv.close();

    cout << "\nResults saved to results.csv\n";
    return 0;
}
