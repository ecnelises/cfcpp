/* cf-test
purpose = "A compatible source specialization can be assigned to a different signature"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int a() noexcept { return 42; }
int b() { return 1; }
int main() {
  std::function_ref<int() const noexcept> f = &a;
  std::function_ref<int()> g = &b;
  g = f;
  return g();
}
