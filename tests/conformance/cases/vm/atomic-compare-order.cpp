/* cf-test
purpose = "Reject release semantics for a failed compare-exchange on a scalar atomic."
clauses = ["atomics.types.operations", "atomics.order"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <atomic>
int main() {
    std::atomic<int> x{7};
    int guess = 0;
    auto order = std::memory_order_release;
    return x.compare_exchange_strong(guess, 42, std::memory_order_seq_cst, order); // cf-fail
}
