/* cf-test
purpose = "A fixed reference variable keeps its declaration-time overloads."
clauses = ["temp.dep.expr", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f(N::R &r) {
  N::R &x = r;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>(r) == 42 ? 42 : 1;
}
