/* cf-test
purpose = "A placeholder variable initialized by a dependent expression remains dependent."
clauses = ["temp.dep.expr", "dcl.spec.auto"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f(T &t) {
  auto x = t;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f(r) == 17 ? 42 : 1;
}
