#include <atomic>
#include <barrier>
#include <execution>
#include <stop_token>
#include <thread>
#include <tuple>
#include <utility>

using namespace std::execution;
using std::this_thread::sync_wait;

constexpr int extent = 257;
constexpr int rounds = 256;

bool batches(const parallel_scheduler &scheduler, int bias) {
  int slots[extent] = {};
  for (int pass = 0; pass < rounds; ++pass) {
    int n = (pass * 37 + bias) % (extent + 1);
    auto source = schedule(scheduler) | then([pass] { return pass; });
    auto pieces = source | bulk_chunked(par, n, [&](int b, int e, int &value) {
                    for (int i = b; i < e; ++i)
                      slots[i] += value + 1;
                  });
    auto items =
        std::move(pieces) |
        bulk_unchunked(par, n, [&](int i, int &value) { slots[i] -= value; });
    auto result = sync_wait(std::move(items));
    if (!result || std::get<0>(*result) != pass)
      return false;
    for (int i = 0; i < extent; ++i) {
      if (slots[i] != (i < n ? 1 : 0))
        return false;
      slots[i] = 0;
    }
  }
  return true;
}

bool failures(parallel_scheduler scheduler) {
  std::atomic<int> active{0};
  for (int pass = 0; pass < rounds; ++pass) {
    auto job = schedule(scheduler) | bulk_chunked(par, extent, [&](int b, int) {
                 active.fetch_add(1);
                 active.fetch_sub(1);
                 throw b;
               });
    try {
      sync_wait(std::move(job));
      return false;
    } catch (int i) {
      if (i < 0 || i >= extent || active.load() != 0)
        return false;
    }
    std::inplace_stop_source stop;
    stop.request_stop();
    auto cancelled = write_env(schedule(scheduler),
                               prop{std::get_stop_token, stop.get_token()});
    if (sync_wait(cancelled))
      return false;
  }
  return true;
}

int main() {
  auto scheduler = get_parallel_scheduler();
  std::thread::id ids[2];
  std::barrier gate(2);
  // Exercise simultaneous execution on two distinct pool workers.
  auto pair = schedule(scheduler) | bulk(par, 2, [&](int i) {
                ids[i] = std::this_thread::get_id();
                gate.arrive_and_wait();
              });
  if (!sync_wait(pair) || ids[0] == ids[1])
    return 1;
  bool first = false, second = false;
  std::thread a([&] { first = batches(scheduler, 0); });
  std::thread b([&] { second = batches(get_parallel_scheduler(), 23); });
  bool ok = failures(scheduler);
  a.join();
  b.join();
  if (!first || !second)
    return 2;
  if (!ok)
    return 3;
}
