/* cf-test
purpose = "Changing a local function pointer does not change the target already bound by value"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int a() { return 42; }
int b() { return 7; }
int main() {
  auto p = &a;
  std::function_ref<int()> f = p;
  p = &b;
  return f();
}
