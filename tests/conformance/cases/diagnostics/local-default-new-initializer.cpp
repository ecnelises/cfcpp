/* cf-test
purpose = "A new-initializer in a default argument still checks local uses"
clauses = ["dcl.fct.default", "expr.new", "basic.def.odr"]
mode = "diagnose"
code = "E.default.local"
*/
#include <new>
int main() {
  int n = 2;
  void f(int *p = new int(n)); // cf-fail
}
