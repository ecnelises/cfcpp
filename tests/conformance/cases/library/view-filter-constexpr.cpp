/* cf-test
purpose = "Postincrement the forward iterator during constant evaluation."
clauses = ["range.filter.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
constexpr int f() {
  int a[] = {1, 20, 3, 22};
  auto v = std::views::filter(a, [](int i) { return i > 10; });
  auto b = v.begin();
  auto i = b++;
  return *i + *b;
}
static_assert(f() == 42);
int main() { return f(); }
