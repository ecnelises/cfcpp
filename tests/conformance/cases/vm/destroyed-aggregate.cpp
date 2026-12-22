/* cf-test
purpose = "Trivial aggregate copies still require the complete source object to be alive."
clauses = ["basic.life","class.copy.ctor"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
struct Pair { int x, y; };
int main() {
    std::allocator<Pair> a;
    auto p = a.allocate(1);
    std::construct_at(p, Pair{20,22});
    std::destroy_at(p);
    Pair q = *p; // cf-fail
    a.deallocate(p,1);
    return q.x + q.y;
}
