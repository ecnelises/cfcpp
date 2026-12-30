/* cf-test
purpose = "A local of a fixed class type keeps the overload visible at definition."
clauses = ["temp.dep.expr", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f() {
  N::R x;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>() == 42 ? 42 : 1;
}
