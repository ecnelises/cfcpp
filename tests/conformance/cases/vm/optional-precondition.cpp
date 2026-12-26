/* cf-test
purpose = "Dereferencing an empty optional violates the observer precondition."
clauses = ["optional.observe"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <optional>
int main() {
    std::optional<int> x;
    return *x; // cf-fail
}
