/* cf-test
purpose = "atomic_ref compare-exchange rejects acquire-release ordering on failure."
clauses = ["atomics.ref.generic"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <atomic>
int main() {
    alignas(std::atomic_ref<int>::required_alignment) int value = 7;
    std::atomic_ref<int> x{value};
    int expected = 6;
    return x.compare_exchange_strong(expected, 42, std::memory_order_seq_cst, std::memory_order_acq_rel); // cf-fail
}
