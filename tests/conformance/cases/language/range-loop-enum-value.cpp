/* cf-test
purpose = "Pass a named range bound to a temporary enumeration as an lvalue."
clauses = ["stmt.ranged", "dcl.init.ref"]
mode = "run"
result = 42
*/
namespace N {
int a[2] = {20, 22};
enum class E { all };
int *begin(E &) { return a; }
int *end(E &) { return a + 2; }
} // namespace N
int read() {
  int s = 0;
  for (int x : N::E::all)
    s += x;
  return s;
}
int main() { return read(); }
