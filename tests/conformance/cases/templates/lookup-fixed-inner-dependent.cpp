/* cf-test
purpose = "Keep dependence through an inner call even if there is only one candidate."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R &id(N::R &x) { return x; }
template<class T> int f(T &r) { return read(id(r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f(r) == 17 ? 42 : 1;
}
