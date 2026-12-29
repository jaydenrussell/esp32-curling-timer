#include "doctest.h"

#include "../../external_components/web_editor/rate_limiter.h"

using esphome::web_editor::RateLimiter;

TEST_CASE ("RateLimiter allows up to MAX_REQUESTS per client per window") {
  RateLimiter rl;
  const double now = 1000.0;
  const std::string client = "10.0.0.1";

  // First 10 requests within the 1 s window are allowed
  for (int i = 0; i < RateLimiter::MAX_REQUESTS; i++)
    CHECK(rl.allowed(client, now));
  // 11th is blocked
  CHECK_FALSE(rl.allowed(client, now));
}

TEST_CASE ("RateLimiter tracks clients independently") {
  RateLimiter rl;
  const double now = 1000.0;

  // Exhaust client A's budget
  for (int i = 0; i < RateLimiter::MAX_REQUESTS; i++)
    CHECK(rl.allowed("10.0.0.1", now));
  CHECK_FALSE(rl.allowed("10.0.0.1", now));

  // Client B is unaffected
  CHECK(rl.allowed("10.0.0.2", now));
  CHECK(rl.allowed("10.0.0.2", now));
}

TEST_CASE ("RateLimiter window expires after WINDOW_SECONDS") {
  RateLimiter rl;
  const double now = 1000.0;
  const std::string client = "10.0.0.1";

  // Exhaust budget
  for (int i = 0; i < RateLimiter::MAX_REQUESTS; i++)
    CHECK(rl.allowed(client, now));
  CHECK_FALSE(rl.allowed(client, now));

  // Just inside the window: still blocked
  CHECK_FALSE(rl.allowed(client, now + RateLimiter::WINDOW_SECONDS - 0.1));

  // Just outside the window: old stamps pruned, allowed again
  CHECK(rl.allowed(client, now + RateLimiter::WINDOW_SECONDS + 0.1));
}

TEST_CASE ("RateLimiter evicts LRU when address table is full") {
  RateLimiter rl;
  const double now = 1000.0;

  // Fill all MAX_ADDRESSES slots with exhausted clients
  for (int i = 0; i < RateLimiter::MAX_ADDRESSES; i++) {
    const std::string ip = "10.0." + std::to_string(i / 256) + "." + std::to_string(i % 256);
    for (int j = 0; j < RateLimiter::MAX_REQUESTS; j++)
      rl.allowed(ip, now);
    CHECK_FALSE(rl.allowed(ip, now));
  }

  // A 33rd client evicts the LRU (10.0.0.0) and gets its own budget
  CHECK(rl.allowed("10.0.0.33", now));

  // The evicted client's slot is now reused; old client is no longer tracked
  // (its bucket was taken over). The new client is blocked after its own budget.
  for (int i = 0; i < RateLimiter::MAX_REQUESTS - 1; i++)
    CHECK(rl.allowed("10.0.0.33", now));
  CHECK_FALSE(rl.allowed("10.0.0.33", now));
}
