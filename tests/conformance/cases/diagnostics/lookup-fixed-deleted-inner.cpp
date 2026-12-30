/* cf-test
purpose = "Argument conversion in the inner call does not fix the outer call."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R &id(N::R &x) { return x; }
template<class T> int f(T &r) { return read(id(r)); } // cf-fail
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f(r);
}
