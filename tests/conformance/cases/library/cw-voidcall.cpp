/* cf-test
purpose = "Void function invocations forward their side effect"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int n;
void f(int x) { n = x; }
int main() {
  std::cw<f>(42);
  return n;
}
