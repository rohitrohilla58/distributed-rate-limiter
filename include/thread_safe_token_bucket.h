#pragma once

#include <mutex>
#include "token_bucket.h"

namespace ratelimiter {

class ThreadSafeTokenBucket {
 public:
  ThreadSafeTokenBucket(double capacity, double refill_rate_per_sec);
  bool tryAcquire(double tokens = 1.0);
  double peekTokens() const;

 private:
  mutable std::mutex mutex_;
  TokenBucket bucket_;
};

}  // namespace ratelimiter
