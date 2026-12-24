/* cf-test
purpose = "Check zero and negative counts and return the end of each constructed prefix."
clauses = ["uninitialized.construct.default", "uninitialized.construct.value", "uninitialized.fill", "uninitialized.copy", "uninitialized.move", "specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Item {
  int n = 21;
};
int main() {
  std::allocator<Item> alloc;
  Item *p = alloc.allocate(4);
  Item v{42};
  if (std::uninitialized_fill_n(p, 0, v) != p ||
      std::uninitialized_copy_n(&v, -1, p) != p)
    return 1;
  std::uninitialized_default_construct(p, p + 2);
  if (std::uninitialized_default_construct_n(p + 2, 2) != p + 4)
    return 2;
  if (std::destroy_n(p + 2, -1) != p + 2)
    return 3;
  std::destroy(p + 2, p + 4);
  if (std::uninitialized_move(p, p + 2, p + 2) != p + 4)
    return 4;
  int n = p[2].n + p[3].n;
  std::destroy(p, p + 4);
  std::uninitialized_value_construct(p, p + 1);
  std::uninitialized_fill(p + 1, p + 4, v);
  if (p->n != 21 || p[3].n != n)
    return 5;
  std::destroy_n(p, 4);
  alloc.deallocate(p, 4);
  return n;
}
