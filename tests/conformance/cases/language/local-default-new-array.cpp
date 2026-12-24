/* cf-test
purpose = "Use the allocation size of a default array argument without odr-using a local"
clauses = ["dcl.fct.default", "expr.new", "basic.def.odr"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int consume(int *p = new int[2]{20, 22}) {
  int i = p[0] + p[1];
  delete[] p;
  return i;
}
int main() { return consume(); }
