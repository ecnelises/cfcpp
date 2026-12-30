/* cf-test
purpose = "A namespace object visible at template definition supplies a fixed argument type."
clauses = ["temp.dep.expr", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R x;
template<class T> int f(T &t) { return read(x); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f(r) == 42 ? 42 : 1;
}
