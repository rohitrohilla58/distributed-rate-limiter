#include <atomic>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <sw/redis++/redis++.h>
#include "leader_elector.h"
#include "redis_backend.h"
#include "sharded_rate_limiter.h"
#include "thread_safe_token_bucket.h"

int main() {
  constexpr int threads_count = 16;
  constexpr int attempts = 100;
  constexpr int capacity = 50;
  try {
    ratelimiter::ThreadSafeTokenBucket bucket(capacity, 0.0);
    std::atomic<int> local_grants{0};
    std::vector<std::thread> workers;
    for (int t = 0; t < threads_count; ++t)
      workers.emplace_back([&] {
        for (int i = 0; i < attempts; ++i)
          if (bucket.tryAcquire()) ++local_grants;
      });
    for (auto& worker : workers) worker.join();
    std::cout << "Thread-safe bucket grants: " << local_grants << " (expected "
              << capacity << ")\n";

    ratelimiter::ShardedRateLimiter sharded(10, 0.0, 8);
    std::cout << "Sharded limiter: " << (sharded.tryAcquire("user-1") ? "allow" : "deny") << '\n';

    const std::string url = "tcp://127.0.0.1:6379";
    sw::redis::Redis redis(url);
    const std::string key = "demo:limiter:smoke";
    redis.del(key);
    RedisBackend backend(url);
    int grants = 0;
    for (int i = 0; i < 5; ++i) if (backend.tryAcquire(key, 3, 0.0)) ++grants;
    redis.del(key);
    std::cout << "Redis grants: " << grants << " (expected 3)\n";

    const std::string election_key = "demo:leader:smoke";
    redis.del(election_key);
    LeaderElector elector(url, election_key, "demo-node", 5);
    const bool elected = elector.tryAcquireLeadership();
    std::cout << "Leader lease acquired: " << (elected ? "yes" : "no") << '\n';
    redis.del(election_key);
    return local_grants == capacity && grants == 3 && elected ? 0 : 1;
  } catch (const std::exception& error) {
    std::cerr << "Demo failed: " << error.what() << '\n';
    return 2;
  }
}
