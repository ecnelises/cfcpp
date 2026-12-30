/* cf-test
purpose = "Follow a block alias of a fixed type."
clauses = ["temp.dep.expr", "dcl.typedef"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f() {
  using A = N::R;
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
