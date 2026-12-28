/* cf-test
purpose = "Evaluate a scalar prvalue once before a pseudo-destructor call."
clauses = ["expr.prim.id.dtor", "expr.ref", "expr.call"]
mode = "run"
result = 42
*/
using T = int;
int n;
int next() { return ++n; }
int main() {
  next().~T();
  return n + 41;
}
