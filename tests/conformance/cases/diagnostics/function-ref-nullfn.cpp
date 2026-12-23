/* cf-test
purpose = "The wrapped constant function pointer must be non-null"
clauses = ["func.wrap.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.static_assert"
*/
#include <functional>
using F = int (*)();
int main() {
  std::function_ref<int()> f(std::cw<F{}>); // cf-fail
  return 1;
}
