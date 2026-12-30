/* cf-test
purpose = "Later references to a substituted parameter keep their original dependence."
clauses = ["temp.dep.candidate", "expr.static.cast"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  (void)static_cast<N::R &>(r);
  return read(r); // cf-fail
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f<N::R>(r);
}
