#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using Clock = std::chrono::steady_clock;
static void work(std::chrono::microseconds delay) {
  const auto until = Clock::now() + delay;
  while (Clock::now() < until) {}
}
static double run(int threads, int requests, int keys, std::size_t shards,
                  std::chrono::microseconds delay) {
  std::vector<std::mutex> locks(shards);
  std::vector<std::thread> workers;
  const auto start = Clock::now();
  for (int t = 0; t < threads; ++t) workers.emplace_back([&, t] {
    for (int i = 0; i < requests; ++i) {
      const auto key = static_cast<std::size_t>((t * requests + i) % keys);
      std::lock_guard<std::mutex> guard(locks[key % shards]);
      work(delay);
    }
  });
  for (auto& worker : workers) worker.join();
  return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}
int main(int argc, char** argv) {
  const int threads = argc > 1 ? std::atoi(argv[1]) : 16;
  const int requests = argc > 2 ? std::atoi(argv[2]) : 200;
  const int keys = argc > 3 ? std::atoi(argv[3]) : 1000;
  const int delay = argc > 4 ? std::atoi(argv[4]) : 500;
  if (threads <= 0 || requests <= 0 || keys <= 0 || delay < 0) return 2;
  const auto duration = std::chrono::microseconds(delay);
  const double baseline = run(threads, requests, keys, 1, duration);
  const auto total = static_cast<std::size_t>(threads) * requests;
  std::cout << std::fixed << std::setprecision(2);
  for (std::size_t shards : {1u, 4u, 16u, 64u}) {
    const double elapsed = run(threads, requests, keys, shards, duration);
    std::cout << shards << " shards | " << elapsed << " ms | "
              << total / (elapsed / 1000.0) << " req/s | "
              << baseline / elapsed << "x vs one lock\n";
  }
}
