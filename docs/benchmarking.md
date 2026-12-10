# Benchmarking

The project provides in-memory, Redis, and lock-contention benchmarks.

## Metrics

- **Throughput:** completed attempts divided by elapsed seconds.
- **Average latency:** arithmetic mean of request durations.
- **P50/P95/P99:** latency percentiles.
- **Min/Max:** fastest and slowest observed request.

## Recommended procedure

Run each benchmark several times on an otherwise idle machine. Record CPU, OS, compiler, build mode, thread count, key count, Redis version, and Redis topology. Compare runs using the same workload and environment.

## Interpretation

The in-memory benchmark measures local synchronization. The Redis benchmark includes client/server communication and Lua execution. The contention benchmark intentionally keeps simulated work inside a lock; it demonstrates lock contention and is not a production request-latency model.

Never treat one machine's measurements as a universal performance guarantee.
