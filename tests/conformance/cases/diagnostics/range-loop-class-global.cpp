/* cf-test
purpose = "Ignore global accessors outside the namespace of the range class."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.overload.none"
*/
namespace N {
struct X {};
} // namespace N
int a[2] = {20, 22};
int *begin(N::X &) { return a; }
int *end(N::X &) { return a + 2; }
int main() {
  N::X x;
  int s = 0;
  for (int y : x) // cf-fail
    s += y;
  return s;
}
