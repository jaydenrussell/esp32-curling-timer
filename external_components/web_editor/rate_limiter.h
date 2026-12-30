#pragma once

// Per-client fixed-window rate limiter for mutating API endpoints.
// Kept in its own header so host tests can exercise it without pulling in the
// ESPHome component headers (api.h / curling_engine.h).

#include <string>
#include <vector>

namespace esphome {
namespace web_editor {

class RateLimiter {
 public:
  static constexpr int MAX_CLIENTS = 32;
  static constexpr double WINDOW_SECONDS = 1.0;
  static constexpr int MAX_REQUESTS = 10;
  static constexpr int MAX_ADDRESSES = 32;

  bool allowed(const std::string &address, double now) {
    auto *bucket = find_or_create(address, now);
    if (bucket == nullptr)
      return false;  // all slots full and address unknown: deny, don't evict
    prune(*bucket, now);
    if (bucket->count >= MAX_REQUESTS) return false;
    bucket->stamps[bucket->count++] = now;
    return true;
  }

 private:
  struct Bucket {
    std::string address;
    double stamps[MAX_REQUESTS] = {};
    int count = 0;
    double last_used = 0.0;
  };
  Bucket buckets_[MAX_ADDRESSES]{};

  Bucket *find(const std::string &address) {
    for (auto &bucket : buckets_) {
      if (!bucket.address.empty() && bucket.address == address)
        return &bucket;
    }
    return nullptr;
  }

  Bucket *find_or_create(const std::string &address, double now) {
    if (auto *bucket = find(address)) {
      bucket->last_used = now;
      return bucket;
    }
    Bucket *slot = nullptr;
    for (auto &bucket : buckets_) {
      if (bucket.address.empty()) {
        slot = &bucket;
        break;
      }
    }
    if (slot == nullptr)
      return nullptr;  // all slots full: deny rather than evict a live bucket
    slot->address = address;
    slot->count = 0;
    slot->last_used = now;
    return slot;
  }

  static void prune(Bucket &b, double now) {
    const double cutoff = now - WINDOW_SECONDS;
    int drop = 0;
    while (drop < b.count && b.stamps[drop] < cutoff)
      drop++;
    for (int i = drop; i < b.count; i++)
      b.stamps[i - drop] = b.stamps[i];
    b.count -= drop;
  }
};

}  // namespace web_editor
}  // namespace esphome