/* cf-test
purpose = "Bypass class-specific allocation operators in allocator."
clauses = ["allocator.members","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <cstdlib>
struct Item {
  int v;
  void *operator new(std::size_t) = delete;
  void operator delete(void *) = delete;
};
int main() {
  std::allocator<Item> a;
  auto p = a.allocate(1);
  std::construct_at(p, Item{42});
  int n = p->v;
  std::destroy_at(p);
  a.deallocate(p, 1);
  return n;
}
