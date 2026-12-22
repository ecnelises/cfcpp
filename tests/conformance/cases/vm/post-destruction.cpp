/* cf-test
purpose = "Reading through a pointer to a destroyed element is invalid even when its allocation remains live."
clauses = ["basic.life","specialized.destroy"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
int main() {
    std::allocator<int> a;
    auto p=a.allocate(1);
    std::construct_at(p,42);
    std::destroy_at(p);
    return *p; // cf-fail
}
