/* cf-test
purpose = "Select the deleted overload for the result of an alias-dependent template-id."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R n;
template<class U> N::R &get() { return n; }
template<class T> int f(N::R &r) {
  using A = T;
  return read(get<A>()); // cf-fail
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f<N::R>(r);
}
