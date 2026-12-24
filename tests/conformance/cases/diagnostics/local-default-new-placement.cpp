/* cf-test
purpose = "A placement argument in a default argument still checks local uses"
clauses = ["dcl.fct.default", "expr.new", "basic.def.odr"]
mode = "diagnose"
code = "E.default.local"
*/
#include <new>
int main() {
  alignas(int) char slot[sizeof(int)];
  void f(int *p = new (slot) int(42)); // cf-fail
}
