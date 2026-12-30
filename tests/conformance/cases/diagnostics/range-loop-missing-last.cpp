/* cf-test
purpose = "Require end even when a free begin is found."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.overload.none"
*/
namespace N {
int a[2] = {20, 22};
template<class T> struct R {};
int *begin(R<int> &) { return a; }
} // namespace N
int read(N::R<int> &r) {
  int s = 0;
  for (int x : r) // cf-fail
    s += x;
  return s;
}
int main() {
  N::R<int> r{};
  return read(r);
}
