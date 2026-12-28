/* cf-test
purpose = "Look up a qualifier and a destructor typedef despite a same-named variable."
clauses = ["basic.lookup.qual", "expr.prim.id.dtor"]
mode = "run"
result = 42
*/
struct S {};
using Val = S;
int main() {
  int Val = 0;
  S s;
  return noexcept(s.Val::~Val()) ? 42 + Val : 1;
}
