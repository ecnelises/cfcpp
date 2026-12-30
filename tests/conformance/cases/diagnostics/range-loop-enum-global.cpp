/* cf-test
purpose = "Ignore global accessors outside the namespace of an enumeration."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.overload.none"
*/
namespace N {
enum class X { tag };
}
int a[2] = {20, 22};
int *begin(N::X) { return a; }
int *end(N::X) { return a + 2; }
int main() {
  int s = 0;
  for (int y : N::X::tag) // cf-fail
    s += y;
  return s;
}
