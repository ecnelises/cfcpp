/* cf-test
purpose = "An all-constant call must not silently change the signature of a borrowed constant target"
clauses = ["func.wrap.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.static_assert"
*/
#include <functional>
constexpr int read(int i) { return i; }
int main() {
  using Input = std::integral_constant<int, 42>;
  std::function_ref<int(Input)> f(std::cw<&read>); // cf-fail
  return 0;
}
