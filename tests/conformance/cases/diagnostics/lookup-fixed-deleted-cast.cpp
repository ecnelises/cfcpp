/* cf-test
purpose = "Select a better deleted overload through a cast to a dependent alias."
clauses = ["temp.dep.candidate", "expr.static.cast"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) {
  using A = T;
  return read(static_cast<A &>(r)); // cf-fail
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f<N::R>(r);
}
