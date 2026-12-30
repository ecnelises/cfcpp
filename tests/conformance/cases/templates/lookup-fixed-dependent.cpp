/* cf-test
purpose = "A type parameter permits the better overload at the point of instantiation."
clauses = ["temp.dep.expr", "temp.dep.candidate"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f() {
  T x;
  return read(x);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>() == 17 ? 42 : 1;
}
