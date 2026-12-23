/* cf-test
purpose = "Use iterator subtraction and contiguous iterator address when member data has type void pointer"
clauses = ["range.prim.size","range.prim.data"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct R {
  int a[2];
  int *begin() noexcept { return a; }
  int *end() noexcept { return a + 2; }
  void *data();
};
int main() {
  R r{{42, 0}};
  static_assert(noexcept(std::ranges::size(r)));
  static_assert(noexcept(std::ranges::data(r)));
  return std::ranges::size(r) == 2 && std::ranges::ssize(r) == 2
             ? *std::ranges::data(r)
             : 0;
}
