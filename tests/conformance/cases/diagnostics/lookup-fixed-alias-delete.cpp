/* cf-test
purpose = "A dependent alias chain permits the better deleted overload."
clauses = ["temp.dep.expr", "dcl.typedef"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  using A = T;
  using B = A;
  B x;
  return read(x); // cf-fail
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f<N::R>(r);
}
