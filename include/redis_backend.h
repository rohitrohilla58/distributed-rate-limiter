#pragma once

#include <memory>
#include <mutex>
#include <string>

namespace sw { namespace redis { class Redis; } }

class RedisBackend {
 public:
  explicit RedisBackend(const std::string& connection_uri);
  ~RedisBackend();
  RedisBackend(const RedisBackend&) = delete;
  RedisBackend& operator=(const RedisBackend&) = delete;
  bool tryAcquire(const std::string& key, long capacity, double refill_rate);

 private:
  std::string loadScriptSha();
  std::string loadScriptText() const;
  std::unique_ptr<sw::redis::Redis> redis_;
  std::string script_sha_;
  std::string script_text_;
  mutable std::mutex script_mutex_;
};
