#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include "leader_elector.h"
#include "redis_backend.h"

int main(int argc, char** argv) {
  const std::string node = argc > 1 ? argv[1] : "node_default";
  const std::string redis_url = argc > 2 ? argv[2] : "tcp://127.0.0.1:6379";
  const long capacity = argc > 3 ? std::strtol(argv[3], nullptr, 10) : 10;
  const double refill = argc > 4 ? std::strtod(argv[4], nullptr) : 2.0;
  const int ttl = argc > 5 ? std::atoi(argv[5]) : 10;
  RedisBackend backend(redis_url);
  LeaderElector leader(redis_url, "ratelimiter:leader_lock", node, ttl);
  long request = 0;
  while (true) {
    if (!leader.isLeader()) leader.tryAcquireLeadership();
    else leader.renewLeadership();
    const bool allowed = backend.tryAcquire("client_demo", capacity, refill);
    std::cout << "[" << node << "] request #" << ++request << " -> "
              << (allowed ? "ALLOWED" : "DENIED")
              << " | leader=" << (leader.isLeader() ? "yes" : "no") << '\n';
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
}
