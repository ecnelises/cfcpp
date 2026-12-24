/* cf-test
purpose = "Exercise each standard execution policy on the iterator overloads."
clauses = ["algorithms.parallel.overloads", "uninitialized.copy", "uninitialized.move", "uninitialized.fill", "uninitialized.construct.value", "specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <execution>
#include <memory>
int f() {
  int a[] = {9, 10, 2};
  std::allocator<int> alloc;
  int *p = alloc.allocate(6);
  auto q = std::uninitialized_copy(std::execution::seq, a, a + 3, p);
  auto r = std::uninitialized_move_n(std::execution::par, p, 3, q);
  int x = p[3] + p[4] + p[5];
  if (r.first != q || r.second != p + 6)
    return 1;
  std::destroy(std::execution::par, p, p + 6);
  std::uninitialized_value_construct_n(std::execution::unseq, p, 3);
  std::uninitialized_fill(std::execution::par_unseq, q, p + 6, 7);
  int n = p[0] + p[1] + p[2] + p[3] + p[4] + p[5] + x;
  std::destroy_n(std::execution::seq, p, 6);
  alloc.deallocate(p, 6);
  return n;
}
int main() { return f(); }
