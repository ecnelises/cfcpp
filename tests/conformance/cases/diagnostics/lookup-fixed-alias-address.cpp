/* cf-test
purpose = "Reject a deleted overload after dereferencing a pointer named by a dependent alias."
clauses = ["temp.dep.expr", "temp.dep.candidate"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  using P = T *;
  P p = &r;
  return read(*p); // cf-fail
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f<N::R>(r);
}
