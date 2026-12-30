/* cf-test
purpose = "A deleted overload is visible through a dependent deduced local."
clauses = ["temp.dep.expr", "dcl.spec.auto"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f(T &t) {
  auto x = t;
  return read(x); // cf-fail
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f(r);
}
