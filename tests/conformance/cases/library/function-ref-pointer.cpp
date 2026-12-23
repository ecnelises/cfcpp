/* cf-test
purpose = "An explicit function pointer names the invoked target"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int answer() { return 42; }
int main() {
  std::function_ref<int()> f = &answer;
  return f();
}
