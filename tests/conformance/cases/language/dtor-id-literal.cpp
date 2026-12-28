/* cf-test
purpose = "A qualified pseudo-destructor call accepts a scalar literal."
clauses = ["expr.prim.id.dtor", "expr.ref", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
using T = int;
int main() {
  0 .T::~T();
  return 42;
}
