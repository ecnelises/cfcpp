/* cf-test
purpose = "A dependent typedef is distinct from a fixed alias of the eventual type."
clauses = ["temp.dep.expr", "dcl.typedef"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  typedef T Value;
  Value x;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 17 ? 42 : 1;
}
