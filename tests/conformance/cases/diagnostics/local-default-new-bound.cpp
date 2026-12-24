/* cf-test
purpose = "A runtime local cannot supply an array bound inside a default argument"
clauses = ["dcl.fct.default", "expr.new", "basic.def.odr"]
mode = "diagnose"
code = "E.default.local"
*/
#include <new>
int main() {
  int n = 2;
  void f(int *p = new int[n]); // cf-fail
}
