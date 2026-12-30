/* cf-test
purpose = "The type of a local can be fixed even when its copy initializer is dependent."
clauses = ["temp.dep.expr", "dcl.init"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f(T &t) {
  N::R x = t;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f(r) == 42 ? 42 : 1;
}
