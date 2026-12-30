/* cf-test
purpose = "A typedef can name the fixed type of a local."
clauses = ["temp.dep.expr", "dcl.typedef"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  typedef N::R Value;
  Value x;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
