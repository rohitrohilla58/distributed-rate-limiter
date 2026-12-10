#pragma once

#include <chrono>

namespace ratelimiter {

// Non-thread-safe token bucket. Synchronization is provided by the wrapper.
class TokenBucket {
 public:
  TokenBucket(double capacity, double refill_rate_per_sec);
  bool tryAcquire(double tokens = 1.0);
  double peekTokens() const { return tokens_; }
  double capacity() const { return capacity_; }
  double refillRate() const { return refill_rate_per_sec_; }

 private:
  void refill();
  double capacity_;
  double refill_rate_per_sec_;
  double tokens_;
  std::chrono::steady_clock::time_point last_refill_;
};

}  // namespace ratelimiter
