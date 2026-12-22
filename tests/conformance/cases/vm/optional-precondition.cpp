/* cf-test
purpose = "Dereferencing an empty optional violates the observer precondition in the non-hardened library."
clauses = ["optional.observe"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <optional>
int main() {
    std::optional<int> x;
    return *x; // cf-fail
}
