/* cf-test
purpose = "Traverse and index a transform view in constant evaluation."
clauses = ["range.transform.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
constexpr int f() {
  int a[] = {14, 15};
  auto r = a | std::views::transform([](int x) { return x * 3; });
  return r.end() - r.begin() == 2 && *r.begin() == 42 ? r[0] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
