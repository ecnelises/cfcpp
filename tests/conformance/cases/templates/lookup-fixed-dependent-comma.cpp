/* cf-test
purpose = "Preserve a shared dependent specifier for a reference after the comma."
clauses = ["temp.dep.expr", "dcl.decl"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  T x, &q = x;
  return read(q);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 17 ? 42 : 1;
}
