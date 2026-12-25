/* cf-test
purpose = "An atomic flag clear cannot use acquire semantics."
clauses = ["atomics.flag"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <atomic>
int main() {
    std::atomic_flag ready{};
    ready.clear(std::memory_order_acquire); // cf-fail
    return 0;
}
