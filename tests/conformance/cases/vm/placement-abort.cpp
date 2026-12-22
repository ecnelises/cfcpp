/* cf-test
purpose = "A member value written before an enclosing constructor throws cannot be read through the unconstructed object."
clauses = ["basic.life","except.ctor","expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
struct Entry {
    int value;
    Entry() : value(42) { throw 1; }
};
int main() {
    std::allocator<Entry> a;
    auto p = a.allocate(1);
    try { std::construct_at(p); }
    catch (int) {
        return p->value; // cf-fail
    }
    return 0;
}
