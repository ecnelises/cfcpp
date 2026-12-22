/* cf-test
purpose = "Reset ends the contained object lifetime even though the optional itself is still alive."
clauses = ["optional.mod","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <optional>
int main() {
    std::optional<int> x(42);
    int* p = &*x;
    x.reset();
    return *p; // cf-fail
}
