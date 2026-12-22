/* cf-test
purpose = "A variant and its enclosing union have distinct lifetimes even when their address and size coincide."
clauses = ["basic.life","class.union","specialized.construct","specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Item {
    int n;
    explicit Item(int x) : n(x) {}
    ~Item() {}
};
union Storage {
    char c;
    Item item;
    Storage() : c() {}
    ~Storage() {}
};
int main() {
    std::allocator<Storage> a;
    auto p = a.allocate(1);
    std::construct_at(p);
    auto q = std::construct_at(&p->item,42);
    int result = q->n;
    std::destroy_at(q);
    std::destroy_at(p);
    a.deallocate(p,1);
    return result;
}
