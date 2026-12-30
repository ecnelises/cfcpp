/* cf-test
purpose = "A pointer prvalue can initialize a named range used by reference."
clauses = ["stmt.ranged", "dcl.init.ref"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
int a[2] = {20, 22};
int *begin(X *&p) { return a; }
int *end(X *&p) { return a + 2; }
} // namespace N
int main() {
  int s = 0;
  for (int x : static_cast<N::X *>(nullptr))
    s += x;
  return s;
}
