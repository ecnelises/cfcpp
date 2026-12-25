#pragma once
#include "ir/atomic.hpp"
#include <array>
#include <unordered_map>

namespace cf::ir {
// Lifetime transitions conflict like writes even when no byte changes.
enum class LifetimeEffect { None, Begin, End };

struct ConflictRule {
  string source;
  bool lifetimes;
  static ConflictRule select(const Dialect &dialect, bool as_written);
};

struct MemoryAccess {
  Loc location;
  Op operation;
  uint64_t thread, epoch, step, address, bytes;
  bool write;
  string service;
  LifetimeEffect lifetime;
};
struct DataRace {
  MemoryAccess first, second;
  uint64_t overlap, visible_epoch;
};
struct RaceReport {
  uint64_t accesses = 0, threads = 1, finished = 0;
  string limit;
  std::optional<DataRace> race;
};

// A detector belongs to one execution path. Only evidence copied into the
// report survives the module. Guest addresses are never reused by VM::alloc.
class RaceDetector {
public:
  static constexpr size_t max_threads = 128, max_bytes = 32768,
                          max_entries = 65536, max_atomics = 4096;
  static constexpr uint64_t max_checks = 4194304;
  RaceReport report;
  bool track_lifetimes = true;
  void fork(uint64_t parent, uint64_t child);
  void join(uint64_t parent, uint64_t child);
  void fence(uint64_t thread, MemoryOrder order);
  void access(const Inst &instruction, uint64_t step, uint64_t thread,
              uint64_t address, uint64_t bytes, bool write,
              MemoryOrder order = MemoryOrder::SeqCst, string_view service = {},
              LifetimeEffect lifetime = LifetimeEffect::None);

private:
  struct Clock {
    std::array<uint64_t, max_threads> ticks{};
    void merge(const Clock &published, size_t count);
  };
  struct Epoch {
    const Inst *instruction;
    uint64_t thread, tick, step, address, bytes;
    bool write;
    string_view service;
    LifetimeEffect lifetime;
    MemoryAccess evidence() const;
  };
  struct ThreadState {
    Clock current, observed, release_fence;
  };
  struct Publication {
    Clock clock;
    uint64_t step, bytes;
  };
  struct Cell {
    vector<Epoch> epochs;
    uint64_t last_atomic_write = 0;
  };
  vector<ThreadState> threads;
  std::unordered_map<uint64_t, Publication> releases;
  std::unordered_map<uint64_t, Cell> history;
  size_t entries = 0;
  uint64_t checks = 0;

  bool active() const { return !threads.empty() && report.limit.empty(); }
  const Clock *read_from(uint64_t address, uint64_t bytes) const;
  void stop(string reason);
  [[noreturn]] void conflict(const Epoch &first, const Epoch &second,
                             uint64_t overlap, uint64_t visible);
};
} // namespace cf::ir
