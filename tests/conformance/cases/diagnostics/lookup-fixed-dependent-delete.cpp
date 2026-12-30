/* cf-test
purpose = "Reject a call when ADL at instantiation selects a deleted overload for a local."
clauses = ["temp.dep.expr", "temp.dep.candidate"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f(T &t) {
  T local = t;
  return read(local); // cf-fail
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f(r) == 42 ? 42 : 1;
}
