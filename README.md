# distributed_rate_limiter

**Author and maintainer:** Rohit Rohilla  
**Repository:** [rohitrohilla58/distributed-rate-limiter](https://github.com/rohitrohilla58/distributed-rate-limiter)

A C++17 implementation of local and distributed token-bucket rate limiting. The project demonstrates thread-safe request accounting, sharded in-memory state, Redis-backed shared limits, Lua atomic operations, and Redis lease-based leader election.

## Features

- Token bucket with configurable capacity and refill rate.
- Thread-safe wrapper protecting refill/check/decrement as one critical section.
- Per-key sharded limiter to reduce lock contention.
- Redis backend using a Lua script for atomic distributed token consumption.
- Redis-based leader election with TTL leases and token-checked renewal.
- CMake build, GoogleTest suite, concurrency demo, benchmarks, Docker Compose Redis, and GitHub Actions workflows.

## Architecture

```text
Clients / API instances
        |
        +---- Local token bucket
        |
        +---- Sharded per-key limiter
        |
        +---- Redis backend
                 |
                 +-- token_bucket.lua (atomic consume/refill)
                 +-- leader_renew.lua (lease renewal)
```

## Requirements

- C++17 compiler (GCC, Clang, or MSVC)
- CMake 3.25+
- Redis 7 (for Redis backend and leader-election tests)
- redis-plus-plus and hiredis
- vcpkg is supported for dependency installation

## Build (Linux)

```bash
cmake --preset linux-release
cmake --build --preset linux-release
ctest --preset linux-release
```

Start Redis for integration tests and demos:

```bash
docker compose up -d redis
```

## Configuration

Copy `.env.example` to `.env` and adjust values. Never commit real credentials or local secrets. Redis defaults to `tcp://127.0.0.1:6379`.

## Core concepts

### Token bucket
A bucket starts at capacity and lazily replenishes tokens based on elapsed monotonic time. A request is allowed only when enough tokens are available.

### Thread safety and sharding
The thread-safe wrapper serializes the compound bucket operation. The sharded limiter partitions keys across independent maps/locks so unrelated keys can proceed with less contention.

### Distributed limiting
The Redis backend runs refill, availability check, and token consumption inside one Lua execution. Redis server time is used for shared refill calculations, avoiding dependence on each application host's clock.

### Leader election
A Redis key represents a TTL lease. Each acquisition uses a distinct lease token, and renewal succeeds only when the stored token still matches, preventing an expired former leader from renewing a successor's lease.

## Benchmarks

The repository includes in-memory, Redis, and lock-contention benchmark executables. Results depend on compiler, hardware, Redis topology, and workload; measure on the target environment rather than treating sample results as guarantees.

## Author, attribution, and license

**Project owner and maintainer: Rohit Rohilla.** This repository is maintained under the GitHub account [rohitrohilla58](https://github.com/rohitrohilla58). The codebase incorporates work from the earlier [Dikshu015/distributed-rate-limiter](https://github.com/Dikshu015/distributed-rate-limiter) repository. The original MIT copyright and license notice is retained in `LICENSE`, as required by that license. Contributions and modifications made in this repository are maintained by Rohit Rohilla.

## Disclaimer

This project is an educational and engineering demonstration. Production deployments should define Redis failure behavior, key expiry policy, connection management, observability, and high-availability topology for their own requirements.
