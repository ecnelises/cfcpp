/* cf-test
purpose = "A block static declared with a fixed type keeps its original overload set."
clauses = ["temp.dep.expr", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f() {
  static N::R x{};
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>() == 42 ? 42 : 1;
}
