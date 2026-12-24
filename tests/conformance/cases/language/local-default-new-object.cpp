/* cf-test
purpose = "A new-expression can supply a fresh object on each call"
clauses = ["dcl.fct.default", "expr.new", "basic.def.odr"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int consume(int *p = new int(21)) {
  int i = *p;
  delete p;
  return i;
}
int main() { return consume() + consume(); }
