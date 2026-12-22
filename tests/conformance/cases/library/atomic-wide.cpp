/* cf-test
purpose = "A 64-bit atomic retains high bits through release, acquire and compare exchange."
clauses = ["atomics.types.int","atomics.fences"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    std::atomic<unsigned long long> a{0};
    a.store(0x123456780000002aULL, std::memory_order_release);
    std::atomic_thread_fence(std::memory_order_acquire);
    unsigned long long expected = 42;
    if (a.compare_exchange_strong(expected, 0)) return 1;
    return (expected >> 32) == 0x12345678 ? int(a.load() & 255) : 2;
}
