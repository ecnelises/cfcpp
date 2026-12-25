#include "ir/race.hpp"
#include <algorithm>

namespace cf::ir {
namespace {
bool acquire(MemoryOrder order) {
  return order == MemoryOrder::Acquire || order == MemoryOrder::Consume ||
         order == MemoryOrder::AcqRel || order == MemoryOrder::SeqCst;
}
bool release(MemoryOrder order) {
  return order == MemoryOrder::Release || order == MemoryOrder::AcqRel ||
         order == MemoryOrder::SeqCst;
}
} // namespace

ConflictRule ConflictRule::select(const Dialect &dialect, bool as_written) {
  // CWG 1953 was accepted as a defect report in November 2024.
  // N5050 already includes the lifetime conflict wording.
  if (dialect.year < 26 && !as_written)
    return {"CWG1953-20241108", true};
  return {dialect.draft(), dialect.year >= 26};
}

void RaceDetector::Clock::merge(const Clock &published, size_t count) {
  for (size_t i = 0; i < count; ++i)
    ticks[i] = std::max(ticks[i], published.ticks[i]);
}

void RaceDetector::stop(string reason) { report.limit = std::move(reason); }

// [thread.thread.constr] The child observes everything sequenced before
// its creation. Later parent operations belong to a new epoch.
void RaceDetector::fork(uint64_t parent, uint64_t child) {
  ++report.threads;
  if (!report.limit.empty())
    return;
  if (child > max_threads)
    return stop("thread-bound");
  if (threads.empty()) {
    threads.reserve(max_threads);
    threads.emplace_back().current.ticks[0] = 1;
  }
  auto &source = threads[parent - 1].current;
  auto &target = threads.emplace_back().current;
  target = source;
  target.ticks[child - 1] = 1;
  ++source.ticks[parent - 1];
}

// [thread.thread.member] Both a waiting joiner and a join of a thread
// that already finished must observe the completed thread.
void RaceDetector::join(uint64_t parent, uint64_t child) {
  if (active())
    threads[parent - 1].current.merge(threads[child - 1].current,
                                      threads.size());
}

// [atomics.fences] A pair of fences alone does not establish a
// synchronizes-with edge. A matching store and load carry the clock.
void RaceDetector::fence(uint64_t thread, MemoryOrder order) {
  if (!active())
    return;
  auto &state = threads[thread - 1];
  if (acquire(order))
    state.current.merge(state.observed, threads.size());
  if (release(order)) {
    state.release_fence = state.current;
    ++state.current.ticks[thread - 1];
  }
}

const RaceDetector::Clock *RaceDetector::read_from(uint64_t address,
                                                   uint64_t bytes) const {
  auto it = releases.find(address);
  if (it == releases.end() || it->second.bytes != bytes)
    return nullptr;
  // An intervening ordinary write, even through a byte alias, ends
  // this publication. Equal values need not be the same modification.
  for (uint64_t i = 0; i < bytes; ++i)
    if (history.at(address + i).last_atomic_write != it->second.step)
      return nullptr;
  return &it->second.clock;
}

MemoryAccess RaceDetector::Epoch::evidence() const {
  return {instruction->loc,
          instruction->op,
          thread,
          tick,
          step,
          address,
          bytes,
          write,
          string(service),
          lifetime};
}

[[noreturn]] void RaceDetector::conflict(const Epoch &first,
                                         const Epoch &second, uint64_t overlap,
                                         uint64_t visible) {
  report.race = DataRace{first.evidence(), second.evidence(), overlap, visible};
  auto action = [](const Epoch &entry) {
    auto kind = entry.lifetime == LifetimeEffect::Begin ? "lifetime start"
                : entry.lifetime == LifetimeEffect::End ? "lifetime end"
                : entry.write                           ? "write"
                                                        : "read";
    string description = kind;
    if (!entry.service.empty())
      description += " in " + string(entry.service);
    return description + " by thread " + to_string(entry.thread);
  };
  Error error(second.instruction->loc,
              action(second) + " conflicts with an unordered " + action(first),
              "E.vm.ub.data-race");
  error.notes.emplace_back(first.instruction->loc, "previous " + action(first));
  throw error;
}

void RaceDetector::access(const Inst &instruction, uint64_t step,
                          uint64_t thread, uint64_t address, uint64_t bytes,
                          bool write, MemoryOrder order, string_view service,
                          LifetimeEffect lifetime) {
  if (!active() || !bytes ||
      (!track_lifetimes && lifetime != LifetimeEffect::None))
    return;
  if (bytes > max_bytes)
    return stop("byte-bound");
  write |= lifetime != LifetimeEffect::None;
  auto &state = threads[thread - 1];
  auto &clock = state.current;
  bool synchronized = atomic(instruction.op);
  const Clock *previous_release = nullptr;
  if (synchronized && instruction.op != AtomicStore) {
    previous_release = read_from(address, bytes);
    if (previous_release) {
      state.observed.merge(*previous_release, threads.size());
      if (acquire(order))
        clock.merge(*previous_release, threads.size());
    }
  }
  ++report.accesses;
  Epoch current{&instruction, thread,  clock.ticks[thread - 1],
                step,         address, bytes,
                write,        service, lifetime};
  for (uint64_t offset = 0; offset < bytes; ++offset) {
    auto at = address + offset;
    if (history.size() == max_bytes && !history.contains(at))
      return stop("byte-bound");
    // [intro.races] Keep the last access of each kind per thread.
    // A later read must not hide an earlier conflicting write.
    auto &cell = history[at];
    Epoch *replace = nullptr;
    for (auto &previous : cell.epochs) {
      if (++checks > max_checks)
        return stop("comparison-bound");
      bool other_atomic = atomic(previous.instruction->op);
      if (previous.thread == thread) {
        if (previous.write == write && other_atomic == synchronized)
          replace = &previous;
        continue;
      }
      if ((!write && !previous.write) || (synchronized && other_atomic))
        continue;
      auto visible = clock.ticks[previous.thread - 1];
      if (previous.tick > visible)
        conflict(previous, current, at, visible);
    }
    if (replace)
      *replace = current;
    else {
      if (entries == max_entries)
        return stop("history-bound");
      cell.epochs.push_back(current);
      ++entries;
    }
    if (write)
      cell.last_atomic_write = synchronized ? step : 0;
  }
  if (synchronized && write) {
    if (releases.size() == max_atomics && !releases.contains(address))
      return stop("atomic-bound");
    // [intro.races] Only an RMW extends an earlier release sequence.
    // A relaxed store can still publish a preceding release fence.
    Publication next{release(order) ? clock : state.release_fence, step, bytes};
    if (previous_release)
      next.clock.merge(*previous_release, threads.size());
    releases[address] = next;
    if (release(order))
      ++clock.ticks[thread - 1];
  }
}
} // namespace cf::ir
