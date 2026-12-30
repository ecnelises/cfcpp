/* cf-test
purpose = "Follow a namespace-scope alias in the function body."
clauses = ["temp.dep.expr", "dcl.typedef"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
using A = N::R;
template<class T> int f() {
  A x;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>() == 42 ? 42 : 1;
}
