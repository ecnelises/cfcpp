/* cf-test
purpose = "Assigning a function pointer rebinds the wrapper"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int a() { return 4; }
int b() { return 42; }
int main() {
  std::function_ref<int()> f = &a;
  f = &b;
  return f();
}
