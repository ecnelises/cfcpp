/* cf-test
purpose = "A constant function pointer determines the signature by deduction"
clauses = ["func.wrap.ref.deduct","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int add(int x) noexcept { return x + 1; }
int main() {
  std::function_ref f = std::cw<&add>;
  return f(41);
}
