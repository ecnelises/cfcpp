/* cf-test
purpose = "Use distinct output bounds and stop before dereferencing the next input."
clauses = ["uninitialized.copy", "uninitialized.fill", "uninitialized.construct.value", "specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
namespace r = std::ranges;
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
int main() {
  int a[] = {21, 19, 6, 9};
  auto p = std::allocator<int>{}.allocate(5);
  auto x = r::uninitialized_copy_n(a, 4, p, End{p + 2});
  if (x.in != a + 2 || x.out != p + 2)
    return 1;
  auto y = r::uninitialized_fill(x.out, End{p + 4}, 1);
  if (y != p + 4 || r::uninitialized_value_construct(y, End{p + 5}) != p + 5)
    return 2;
  int n = p[0] + p[1] + p[2] + p[3] + p[4];
  if (r::destroy(p, End{p + 5}) != p + 5)
    return 3;
  std::allocator<int>{}.deallocate(p, 5);
  return n;
}
