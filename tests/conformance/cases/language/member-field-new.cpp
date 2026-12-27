/* cf-test
purpose = "Value-initialization of an array by a new-expression initializes the member pointers in every element."
clauses = ["expr.new", "dcl.init", "conv.mem"]
mode = "run"
result = 42
*/
struct S { int x; };
using P = int S::*;
struct Slot { P p; };
int test(int n) {
  P *a = new P[n]();
  Slot *b = new Slot[n]();
  bool ok = true;
  for (int i = 0; i < n; ++i)
    ok = ok && !a[i] && b[i].p == nullptr;
  delete[] b;
  delete[] a;
  return ok ? 42 : 1;
}
int main() { return test(7); }
