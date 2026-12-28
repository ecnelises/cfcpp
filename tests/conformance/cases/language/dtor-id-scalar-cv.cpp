/* cf-test
purpose = "Ignore cv-qualification when comparing scalar typedefs for destruction."
clauses = ["expr.prim.id.dtor", "expr.ref", "basic.lookup.qual"]
mode = "run"
result = 42
*/
using I = const int;
using J = volatile int;
int main() {
  int n = 42;
  int r = n;
  n.I::~J();
  return r;
}
