-- Renew a lease only when the caller still owns its unique token.
-- KEYS[1] = election key; ARGV[1] = lease token; ARGV[2] = TTL seconds.
local key = KEYS[1]
local token = ARGV[1]
local ttl_seconds = tonumber(ARGV[2])
local current_token = redis.call("GET", key)
if current_token == token then
    redis.call("EXPIRE", key, ttl_seconds)
    return 1
else
    return 0
end
