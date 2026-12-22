/* cf-test
purpose = "When placement construction throws, the allocation can be used for a subsequent successful construction."
clauses = ["basic.life","except.ctor","expr.new","specialized.construct"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Entry {
    int value;
    Entry(int n) : value(n) { if (!n) throw 1; }
};
int main() {
    std::allocator<Entry> a;
    auto p = a.allocate(1);
    try {
        std::construct_at(p,0);
    } catch (int) {
        std::construct_at(p,42);
    }
    int result = p->value;
    std::destroy_at(p);
    a.deallocate(p,1);
    return result;
}
