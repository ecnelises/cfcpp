/* cf-test
purpose = "Composed drop and take closures preserve application order"
clauses = ["range.take.overview","range.drop.overview","range.adaptor.object"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{99, 40, 2, 98};
  auto middle = std::views::drop(1) | std::views::take(2);
  auto v = a | middle;
  return v.front() + v.back();
}
