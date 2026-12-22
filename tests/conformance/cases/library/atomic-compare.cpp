/* cf-test
purpose = "A failed compare-exchange replaces expected, then a successful exchange leaves it unchanged."
clauses = ["atomics.types.operations","atomics.order"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    std::atomic<int> a{7};
    int expect = -1;
    if (a.compare_exchange_strong(expect, 42)) return 1;
    if (expect != 7 || a.load() != 7) return 2;
    if (!a.compare_exchange_strong(expect, 42, std::memory_order_acq_rel,
                                   std::memory_order_acquire)) return 3;
    return expect == 7 ? a.exchange(1, std::memory_order_relaxed) : 4;
}
