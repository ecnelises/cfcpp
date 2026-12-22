/* cf-test
purpose = "Free atomic functions update the aliased integral type using the requested orders."
clauses = ["atomics.nonmembers","atomics.alias"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    std::atomic_uint a{1};
    unsigned n = 1;
    bool success = std::atomic_compare_exchange_strong(&a, &n, 40u);
    auto prev = std::atomic_fetch_add_explicit(&a, 2u, std::memory_order_relaxed);
    return success && prev == 40u ? std::atomic_load(&a) : 1;
}
