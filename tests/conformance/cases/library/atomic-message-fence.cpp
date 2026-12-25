/* cf-test
purpose = "A relaxed store and load on one object can carry a publication between release and acquire fences."
clauses = ["atomics.fences", "atomics.order", "intro.races"]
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
    });
    while (ready.load(std::memory_order_relaxed) != 1)
        std::this_thread::yield();
    std::atomic_thread_fence(std::memory_order_acquire);
    int result = payload;
    worker.join();
    return result;
}
