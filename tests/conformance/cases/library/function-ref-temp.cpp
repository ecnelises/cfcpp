/* cf-test
purpose = "A temporary closure lives through the call accepting a function_ref"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int consume(std::function_ref<int(int)> f) { return f(41); }
int main() {
  return consume([](int n) { return n + 1; });
}
