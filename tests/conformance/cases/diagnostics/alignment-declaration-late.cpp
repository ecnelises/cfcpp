/* cf-test
purpose = "Diagnose a later declaration used by a non-dependent alignment expression."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f() {
  alignas(future(0)) int v = 42; // cf-fail
  return v;
}
constexpr int future(int) { return 8; }
int main() { return 42; }
