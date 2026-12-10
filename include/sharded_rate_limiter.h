#pragma once

#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include "thread_safe_token_bucket.h"

namespace ratelimiter {

class ShardedRateLimiter {
 public:
  ShardedRateLimiter(double capacity, double refill_rate_per_sec,
                     size_t num_shards = 16);
  bool tryAcquire(const std::string& key, double tokens = 1.0);

 private:
  struct Shard {
    std::mutex mutex;
    std::unordered_map<std::string, std::unique_ptr<ThreadSafeTokenBucket>> buckets;
  };
  size_t shardIndexFor(const std::string& key) const;
  double capacity_;
  double refill_rate_per_sec_;
  std::vector<std::unique_ptr<Shard>> shards_;
};

}  // namespace ratelimiter
