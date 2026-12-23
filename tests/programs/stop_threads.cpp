#include <atomic>
#include <stop_token>
#include <thread>

namespace {
constexpr int count = 4;
constexpr int rounds = 256;

template <class Source> struct Round {
  Source source;
  std::atomic<int> ready, calls, late_calls, winners;
  std::atomic<bool> complete;
};

template <class Source> int exercise() {
  Round<Source> states[rounds];
  std::atomic<int> errors(0);
  std::thread workers[count];
  for (int i = 0; i < count; ++i)
    workers[i] = std::thread([&] {
      for (auto &r : states) {
        auto token = r.source.get_token();
        auto call = [&] {
          if (!token.stop_requested() || r.source.request_stop())
            ++errors;
          ++r.calls;
        };
#if __cplusplus >= 202603L
        using Registration =
            std::stop_callback_for_t<decltype(token), decltype(call)>;
#else
        using Registration = std::stop_callback<decltype(call)>;
#endif
        Registration registered(token, call);
        ++r.ready;
        while (r.ready.load() != count)
          std::this_thread::yield();
        if (r.source.request_stop()) {
          ++r.winners;
          if (r.calls.load() != count)
            ++errors;
          r.complete.store(true);
        }
        // Register again as soon as the request is visible. The second
        // invocation must be synchronous, even during the first callback.
        bool returned = false;
        auto late_call = [&] {
          ++r.late_calls;
          returned = true;
        };
#if __cplusplus >= 202603L
        std::stop_callback_for_t<decltype(token), decltype(late_call)> late(
            token, late_call);
#else
        std::stop_callback late(token, late_call);
#endif
        if (!returned)
          ++errors;
        while (!r.complete.load())
          std::this_thread::yield();
      }
    });
  for (auto &t : workers)
    t.join();
  if (errors.load())
    return 1;
  for (auto &r : states)
    if (r.winners.load() != 1 || r.calls.load() != count ||
        r.late_calls.load() != count)
      return 2;
  return 0;
}
} // namespace

int main() {
  int result = exercise<std::stop_source>();
#if __cplusplus >= 202603L
  if (!result)
    result = exercise<std::inplace_stop_source>();
#endif
  return result;
}
