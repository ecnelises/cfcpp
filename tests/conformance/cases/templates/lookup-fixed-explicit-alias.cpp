/* cf-test
purpose = "A dependent alias in a template-id leaves the outer call dependent."
clauses = ["temp.dep.candidate", "dcl.typedef"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R n;
template<class U> N::R &get() { return n; }
template<class T> int f(N::R &r) {
  using A = T;
  return read(get<A>());
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 17 ? 42 : 1;
}
