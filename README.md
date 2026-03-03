# ConcurrentHashMap – Scalability & Contention Analysis (C++17)

A thread-safe ConcurrentHashMap implementation in C++17 extended with a multi-threaded benchmarking framework and scalability analysis.

This project evaluates the performance trade-offs between:

- Fine-grained locking using `std::shared_mutex`
- Coarse-grained locking using `std::mutex`

---

## 🔧 Features Added

- Multi-threaded benchmark suite
- Throughput measurement (ops/sec)
- Mixed workload (80% reads, 20% writes)
- Comparison with `std::unordered_map + std::mutex`
- CSV result generation
- Automated scalability graph generation (Python)
- Performance analysis documentation

---

## 📊 Benchmark Configuration

- Keys: 100,000
- Operations per thread: 200,000
- Workload: 80% reads, 20% writes
- Thread counts tested: 1, 2, 4, 8
- Built using: C++17
- OS: Ubuntu Linux

---

## 🚀 Build Instructions

```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --parallel

./benchmark
pip3 install matplotlib pandas
python3 benchmarks/plot.py
