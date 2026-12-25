/* cf-test
purpose = "A release fence can publish through an RMW following its relaxed store."
clauses = ["intro.races", "atomics.fences", "atomics.order"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <thread>
int main() {
    int payload = 0;
    std::atomic<int> ready{0};
    std::thread worker([&] {
        payload = 42;
        std::atomic_thread_fence(std::memory_order_release);
        ready.store(1, std::memory_order_relaxed);
        ready.exchange(2, std::memory_order_relaxed);
    });
    while (ready.load(std::memory_order_acquire) != 2)
        std::this_thread::yield();
    int result = payload;
    worker.join();
    return result;
}
