#include "token_bucket.h"
#include <chrono>
#include <thread>
#include <gtest/gtest.h>
namespace ratelimiter {
TEST(TokenBucket, StartsFullAndAllowsCapacity) {
  TokenBucket bucket(3, 0.0);
  EXPECT_TRUE(bucket.tryAcquire());
  EXPECT_TRUE(bucket.tryAcquire());
  EXPECT_TRUE(bucket.tryAcquire());
  EXPECT_FALSE(bucket.tryAcquire());
}
TEST(TokenBucket, RefillsAfterElapsedTime) {
  TokenBucket bucket(2, 20.0);
  EXPECT_TRUE(bucket.tryAcquire(2));
  EXPECT_FALSE(bucket.tryAcquire());
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
  EXPECT_TRUE(bucket.tryAcquire());
}
TEST(TokenBucket, RejectsInvalidAmounts) {
  TokenBucket bucket(2, 0.0);
  EXPECT_FALSE(bucket.tryAcquire(0));
  EXPECT_FALSE(bucket.tryAcquire(-1));
}
TEST(TokenBucket, RejectsInvalidCapacity) {
  EXPECT_THROW(TokenBucket(0, 1), std::invalid_argument);
}
}  // namespace ratelimiter
