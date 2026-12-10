#pragma once

#include <atomic>
#include <memory>
#include <string>

namespace sw { namespace redis { class Redis; } }

class LeaderElector {
 public:
  LeaderElector(const std::string& connection_uri,
                const std::string& election_key,
                const std::string& node_id,
                int ttl_seconds);
  ~LeaderElector();
  LeaderElector(const LeaderElector&) = delete;
  LeaderElector& operator=(const LeaderElector&) = delete;
  bool tryAcquireLeadership();
  bool renewLeadership();
  bool isLeader() const;

 private:
  std::unique_ptr<sw::redis::Redis> redis_;
  std::string election_key_;
  std::string node_id_;
  std::string lease_token_;
  int ttl_seconds_;
  std::atomic<bool> is_leader_;
  std::string renew_script_sha_;
};
