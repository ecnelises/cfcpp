/* cf-test
purpose = "The same placement object cannot be explicitly destroyed twice in the absence of reconstruction."
clauses = ["basic.life","class.dtor"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
struct A { int value; A(int i) : value(i) {} ~A() {} };
int main() {
    std::allocator<A> alloc;
    auto p = alloc.allocate(1);
    std::construct_at(p,42);
    p->~A();
    p->~A(); // cf-fail
    alloc.deallocate(p,1);
}
