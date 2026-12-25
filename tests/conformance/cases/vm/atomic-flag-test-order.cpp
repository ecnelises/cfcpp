/* cf-test
purpose = "An atomic flag test only reads the current value and cannot use release semantics."
clauses = ["atomics.flag"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <atomic>
int main() {
    std::atomic_flag ready{};
    return ready.test(std::memory_order_acq_rel); // cf-fail
}
