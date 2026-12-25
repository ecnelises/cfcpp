/* cf-test
purpose = "A relaxed read-modify-write continues the release sequence observed by an acquiring load."
clauses = ["intro.races", "atomics.order", "atomics.types.operations"]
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
        ready.store(1, std::memory_order_release);
    });
    int expected = 1;
    while (!ready.compare_exchange_strong(expected, 2, std::memory_order_relaxed)) {
        expected = 1;
        std::this_thread::yield();
    }
    int result = ready.load(std::memory_order_acquire) == 2 ? payload : 1;
    worker.join();
    return result;
}
