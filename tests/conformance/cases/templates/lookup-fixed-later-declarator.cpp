/* cf-test
purpose = "Assess the second declarator independently of a preceding initializer."
clauses = ["temp.dep.expr", "dcl.decl"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  N::R x, &q = x;
  return read(q);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
