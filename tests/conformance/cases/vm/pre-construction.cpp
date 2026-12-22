/* cf-test
purpose = "Allocating raw space for an array does not begin the lifetime of individual class elements."
clauses = ["basic.life","allocator.members"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
struct Object { int n; Object() : n(1) {} };
int main() {
    std::allocator<Object> a;
    auto p=a.allocate(1);
    return p->n; // cf-fail
}
