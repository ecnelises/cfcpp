/* cf-test
purpose = "A load cannot release a value."
clauses = ["atomics.types.operations", "atomics.order"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <atomic>
int main() {
    std::atomic<int> value{42};
    return value.load(std::memory_order_release); // cf-fail
}
