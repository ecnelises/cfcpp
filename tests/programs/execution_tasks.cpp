#include <atomic>
#include <execution>
#include <stop_token>
#include <thread>
#include <tuple>
#include <utility>

using namespace std::execution;
using std::this_thread::sync_wait;

struct Worker {
  run_loop loop;
  std::thread thread;
  Worker() : thread([this] { loop.run(); }) {}
  ~Worker() {
    loop.finish();
    thread.join();
  }
  auto scheduler() { return loop.get_scheduler(); }
  bool here() const { return thread.get_id() == std::this_thread::get_id(); }
};

// Frame parameters stay alive across every suspension, including those
// abandoned on cancellation. Check destruction from the receiving side.
struct Watch {
  std::atomic<int> *count;
  explicit Watch(std::atomic<int> &n) : count(&n) { ++*count; }
  Watch(Watch &&w) : count(std::exchange(w.count, nullptr)) {}
  ~Watch() {
    if (count)
      --*count;
  }
};

task<int> child(Worker &worker, int i, Watch lifetime) {
  auto start = std::this_thread::get_id();
  auto n =
      co_await (schedule(worker.scheduler()) | then([&] {
                  return worker.here() && lifetime.count->load() > 0 ? i : -1;
                }));
  co_return start == std::this_thread::get_id() ? n : -2;
}

task<int> combine(Worker &a, Worker &b, std::atomic<int> &live, int i) {
  auto values =
      co_await when_all(child(a, i, Watch(live)), child(b, i + 1, Watch(live)));
  co_return live.load() == 0 ? std::get<0>(values) + std::get<1>(values) : -1;
}

task<int> cancelled(Worker &worker, std::stop_source &source, Watch lifetime) {
  auto token = co_await read_env(std::get_stop_token);
  if (!token.stop_possible() || token.stop_requested())
    co_return -1;
  co_await (schedule(worker.scheduler()) |
            then([&] { source.request_stop(); }));
  if (!token.stop_requested() || lifetime.count->load() != 1)
    co_return -2;
  co_await schedule(worker.scheduler());
  co_return -3;
}

task<int> recover(Worker &worker, int i, Watch lifetime) {
  auto start = std::this_thread::get_id();
  try {
    co_await (schedule(worker.scheduler()) | then([&] { throw i; }));
  } catch (int n) {
    co_return start == std::this_thread::get_id() && lifetime.count->load() == 1
        ? n
        : -1;
  }
  co_return -2;
}

int main() {
  Worker a, b;
  std::atomic<int> live{0};
  for (int i = 0; i < 256; ++i) {
    auto pair = sync_wait(combine(a, b, live, i));
    if (!pair || std::get<0>(*pair) != 2 * i + 1 || live.load() != 0)
      return 1;
    std::stop_source source;
    auto job = write_env(cancelled(a, source, Watch(live)),
                         prop{std::get_stop_token, source.get_token()});
    if (sync_wait(std::move(job)) || !source.stop_requested() ||
        live.load() != 0)
      return 2;
    auto result = sync_wait(recover(b, i, Watch(live)));
    if (!result || std::get<0>(*result) != i || live.load() != 0)
      return 3;
  }
}
