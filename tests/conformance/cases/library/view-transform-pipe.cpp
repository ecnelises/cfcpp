/* cf-test
purpose = "Bind a unary projection and apply the closure in a pipeline."
clauses = ["range.transform.overview","range.adaptor.object"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {14, 19};
  auto r = a | std::views::transform([](int x) { return x * 3; });
  return *r.begin();
}
