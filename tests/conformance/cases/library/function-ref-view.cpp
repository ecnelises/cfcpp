/* cf-test
purpose = "A compatible conversion copies the target independently of subsequent rebinding"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int a() noexcept { return 42; }
int b() noexcept { return 1; }
int main() {
  std::function_ref<int() const noexcept> f = &a;
  std::function_ref<int()> g = f;
  f = &b;
  return g();
}
