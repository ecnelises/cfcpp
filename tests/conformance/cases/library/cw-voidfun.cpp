/* cf-test
purpose = "A nullary void function is called at runtime"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int n;
void f() { n = 42; }
int main() {
  std::cw<f>();
  return n;
}
