/* cf-test
purpose = "Apply single-order compare-exchange to an atomic reference and observe a failed relaxed update before a successful release."
clauses = ["atomics.ref.generic", "atomics.order"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    alignas(std::atomic_ref<int>::required_alignment) int value = 40;
    std::atomic_ref<int> x{value};
    int old = 0;
    if (x.compare_exchange_strong(old, 1, std::memory_order_release)) return 1;
    if (old != 40 || !x.compare_exchange_strong(old, 42, std::memory_order_acq_rel)) return 2;
    return x.load(std::memory_order_acquire);
}
