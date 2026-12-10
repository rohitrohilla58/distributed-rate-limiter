#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <string>
#include <thread>
#include <vector>
#include <sw/redis++/redis++.h>
#include "redis_backend.h"
using Clock = std::chrono::steady_clock;
int main(int argc, char** argv) {
  const std::string url = argc > 1 ? argv[1] : "tcp://127.0.0.1:6379";
  const int threads = argc > 2 ? std::atoi(argv[2]) : 8;
  const int per_thread = argc > 3 ? std::atoi(argv[3]) : 1000;
  if (threads <= 0 || per_thread <= 0) return 2;
  sw::redis::Redis redis(url);
  const std::string key = "bench:rate-limiter:" +
      std::to_string(Clock::now().time_since_epoch().count());
  redis.del(key);
  RedisBackend backend(url);
  std::vector<std::thread> pool;
  std::vector<std::size_t> grants(threads, 0);
  const auto start = Clock::now();
  for (int t = 0; t < threads; ++t) pool.emplace_back([&, t] {
    for (int i = 0; i < per_thread; ++i)
      if (backend.tryAcquire(key, threads*per_thread, 0.0)) ++grants[t];
  });
  for (auto& thread : pool) thread.join();
  const double seconds = std::chrono::duration<double>(Clock::now()-start).count();
  const auto total = static_cast<std::size_t>(threads)*per_thread;
  const auto allowed = std::accumulate(grants.begin(), grants.end(), std::size_t{0});
  std::cout << "Redis URL: " << url << "\nrequests: " << total
            << "\ngranted: " << allowed << "\nthroughput: "
            << total/seconds << " req/s\nelapsed: " << seconds*1000 << " ms\n";
  redis.del(key);
  return 0;
}
