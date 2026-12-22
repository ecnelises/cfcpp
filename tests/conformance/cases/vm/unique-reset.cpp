/* cf-test
purpose = "A borrowed pointer no longer denotes a live object after the owner resets."
clauses = ["unique.ptr.single.modifiers","basic.life","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
int main() {
    auto p = std::make_unique<int>(42);
    int* old = p.get();
    p.reset();
    return *old; // cf-fail
}
