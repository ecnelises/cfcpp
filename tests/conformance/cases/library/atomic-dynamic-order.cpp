/* cf-test
purpose = "Supplying run-time memory orders to load, store, exchange and both compare-exchange outcomes preserves the desired value."
clauses = ["atomics.types.operations", "atomics.order", "atomics.fences", "atomics.flag"]
mode = "run"
result = 42
*/
#include <atomic>

int change(std::atomic<int>& object, std::memory_order success,
           std::memory_order failure) {
    int expected = 0;
    if (object.compare_exchange_strong(expected, 99, success, failure))
        return -1;
    if (expected != 40 || !object.compare_exchange_strong(expected, 42, success, failure))
        return -2;
    return object.exchange(1, success);
}

int main() {
    std::atomic<int> object{0};
    std::atomic_flag ready{};
    object.store(40, std::memory_order_relaxed);
    std::atomic_thread_fence(std::memory_order_release);
    if (ready.test_and_set(std::memory_order_release) ||
        !ready.test(std::memory_order_acquire)) return 1;
    ready.clear(std::memory_order_relaxed);
    std::atomic_signal_fence(std::memory_order_acquire);
    int old = change(object, std::memory_order_acq_rel, std::memory_order_acquire);
    return object.load(std::memory_order_acquire) == 1 ? old : 2;
}
