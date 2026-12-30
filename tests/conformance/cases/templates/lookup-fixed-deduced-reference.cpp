/* cf-test
purpose = "Preserve the dependence of a fixed lvalue when auto deduces a reference."
clauses = ["temp.dep.expr", "dcl.spec.auto"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) {
  auto &&x = r;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
