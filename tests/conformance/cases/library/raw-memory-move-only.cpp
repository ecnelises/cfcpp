/* cf-test
purpose = "Transfer unique ownership into uninitialized storage."
clauses = ["uninitialized.move", "unique.ptr.single"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
namespace r = std::ranges;
int main() {
  using P = std::unique_ptr<int>;
  P a[] = {std::make_unique<int>(18), std::make_unique<int>(24)};
  auto p = std::allocator<P>{}.allocate(2);
  auto m = r::uninitialized_move(a, a + 2, p, p + 2);
  if (a[0] || a[1] || m.in != a + 2 || m.out != p + 2)
    return 1;
  int n = *p[0] + *p[1];
  r::destroy_n(p, 2);
  std::allocator<P>{}.deallocate(p, 2);
  return n;
}
