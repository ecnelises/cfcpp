/* cf-test
purpose = "A placement new expression can reuse the storage of an explicitly destroyed object."
clauses = ["new.delete.placement","basic.life","specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <memory>
struct Item { int n; };
int main() {
    std::allocator<Item> a;
    auto p=a.allocate(1);
    std::construct_at(p,Item{1});
    p->~Item();
    Item* q=::new (p) Item{42};
    int n=q==p ? p->n : 0;
    std::destroy_at(q);
    a.deallocate(p,1);
    return n;
}
