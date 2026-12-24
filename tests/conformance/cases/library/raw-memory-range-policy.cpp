/* cf-test
purpose = "Dispatch a bounded transfer and counted construction under execution policies."
clauses = ["algorithms.parallel.overloads", "uninitialized.copy", "uninitialized.move", "uninitialized.construct.value", "specialized.destroy"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <memory>
#include <span>
namespace r = std::ranges;
namespace ex = std::execution;
int main() {
  std::allocator<int> alloc;
  int *p = alloc.allocate(7);
  int a[] = {13, 3, 5, 8};
  auto t = r::uninitialized_copy(ex::unseq, a, std::span<int>(p, 3));
  auto m = r::uninitialized_move_n(ex::par, p, 3, t.out, p + 6);
  if (t.in != a + 3 || m.in != p + 3 || m.out != p + 6)
    return 1;
  auto q = r::uninitialized_value_construct_n(ex::seq, m.out, 1);
  int n = p[0] + p[1] + p[2] + p[3] + p[4] + p[5] + p[6];
  if (r::destroy_n(ex::par_unseq, p, 7) != q)
    return 2;
  std::uninitialized_fill(ex::seq, p, q, 42);
  std::destroy(ex::par, p, q);
  alloc.deallocate(p, 7);
  return n;
}
