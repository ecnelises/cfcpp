/* cf-test
purpose = "A nested fixed alias hides the dependent one only inside its block."
clauses = ["temp.dep.expr", "basic.scope.block"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  using A = T;
  {
    using A = N::R;
    A x;
    return read(x);
  }
  N::R x;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
