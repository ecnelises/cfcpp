#include <atomic>
#include <future>
#include <latch>
#include <thread>

namespace {
constexpr int workers = 4;
constexpr int rounds = 256;

int publish() {
  std::promise<int> providers[rounds];
  std::shared_future<int> values[rounds];
  for (int i = 0; i < rounds; ++i)
    values[i] = providers[i].get_future().share();
  std::atomic<int> errors(0);
  std::latch start(workers + 1);
  std::thread readers[workers];
  for (auto &reader : readers)
    reader = std::thread([&] {
      start.arrive_and_wait();
      for (int i = 0; i < rounds; ++i) {
        auto f = values[i];
        f.wait();
        try {
          if (f.get() != i || i % 4 == 0 || &f.get() != &values[i].get())
            ++errors;
        } catch (int n) {
          if (i % 4 != 0 || n != i)
            ++errors;
        }
      }
    });
  start.arrive_and_wait();
  for (int i = 0; i < rounds; ++i) {
    if (i % 4 == 0)
      providers[i].set_exception(std::make_exception_ptr(i));
    else
      providers[i].set_value(i);
    std::this_thread::yield();
  }
  for (auto &reader : readers)
    reader.join();
  return errors.load() ? 1 : 0;
}

int deferred() {
  std::atomic<int> calls(0), errors(0);
  std::shared_future<int> values[rounds];
  for (int i = 0; i < rounds; ++i)
    values[i] = std::async(std::launch::deferred, [&, i] {
                  ++calls;
                  std::this_thread::yield();
                  return i;
                }).share();
  std::latch start(workers);
  std::thread readers[workers];
  for (auto &reader : readers)
    reader = std::thread([&] {
      start.arrive_and_wait();
      for (int i = 0; i < rounds; ++i)
        if (values[i].get() != i)
          ++errors;
    });
  for (auto &reader : readers)
    reader.join();
  return calls.load() == rounds && !errors.load() ? 0 : 2;
}
} // namespace

int main() { return publish() + deferred(); }
