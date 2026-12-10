#include "sharded_rate_limiter.h"
#include <atomic>
#include <thread>
#include <vector>
#include <gtest/gtest.h>
TEST(ShardedRateLimiter, KeysHaveIndependentBudgets) {
  ratelimiter::ShardedRateLimiter limiter(2, 0.0, 4);
  EXPECT_TRUE(limiter.tryAcquire("alice"));
  EXPECT_TRUE(limiter.tryAcquire("alice"));
  EXPECT_FALSE(limiter.tryAcquire("alice"));
  EXPECT_TRUE(limiter.tryAcquire("bob"));
  EXPECT_TRUE(limiter.tryAcquire("bob"));
  EXPECT_FALSE(limiter.tryAcquire("bob"));
}
TEST(ShardedRateLimiter, ConcurrentCallsRespectCapacity) {
  constexpr int capacity = 20;
  ratelimiter::ShardedRateLimiter limiter(capacity, 0.0, 8);
  std::atomic<int> granted{0};
  std::vector<std::thread> threads;
  for (int t=0; t<8; ++t) threads.emplace_back([&] {
    for (int i=0; i<100; ++i) if (limiter.tryAcquire("shared")) ++granted;
  });
  for (auto& thread:threads) thread.join();
  EXPECT_EQ(granted.load(), capacity);
}
