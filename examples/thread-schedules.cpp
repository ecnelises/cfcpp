// Use the fixed VM services and request the thread-schedules/1 model.
#include <atomic>
#include <thread>

int main() {
  std::atomic<int> last{0};
  std::thread worker([&] { last.store(41); });
  std::this_thread::yield();
  last.store(42);
  worker.join();
  return last.load();
}
