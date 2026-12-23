/* cf-test
purpose = "The constant wrapper constructor can name a free function"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int answer() { return 42; }
int main() {
  std::function_ref<int()> f = std::cw<answer>;
  return f();
}
