#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <string>
#include <thread>
#include <vector>
#include "sharded_rate_limiter.h"
#include "thread_safe_token_bucket.h"
using Clock = std::chrono::steady_clock;
template<class Op> void run(const std::string& name, int threads, int count, Op op) {
  std::vector<std::thread> pool;
  std::vector<std::size_t> grants(threads, 0);
  const auto start = Clock::now();
  for (int t = 0; t < threads; ++t) pool.emplace_back([&, t] {
    for (int i = 0; i < count; ++i) if (op(t, i)) ++grants[t];
  });
  for (auto& thread : pool) thread.join();
  const double ms = std::chrono::duration<double, std::milli>(Clock::now()-start).count();
  const auto total = static_cast<std::size_t>(threads) * count;
  const auto allowed = std::accumulate(grants.begin(), grants.end(), std::size_t{0});
  std::cout << name << ": " << total << " requests, " << allowed
            << " allowed, " << total/(ms/1000.0) << " req/s (" << ms << " ms)\n";
}
int main(int argc, char** argv) {
  const int threads = argc > 1 ? std::atoi(argv[1]) : 16;
  const int count = argc > 2 ? std::atoi(argv[2]) : 10000;
  const int keys = argc > 3 ? std::atoi(argv[3]) : 1000;
  if (threads <= 0 || count <= 0 || keys <= 0) return 2;
  ratelimiter::ThreadSafeTokenBucket bucket(1e9, 1e9);
  run("single bucket", threads, count, [&](int, int) { return bucket.tryAcquire(); });
  for (std::size_t shards : {4u, 16u, 64u}) {
    ratelimiter::ShardedRateLimiter limiter(1e9, 1e9, shards);
    run(std::to_string(shards) + " shards", threads, count, [&](int t, int i) {
      return limiter.tryAcquire("key-" + std::to_string((t*count+i)%keys));
    });
  }
}
