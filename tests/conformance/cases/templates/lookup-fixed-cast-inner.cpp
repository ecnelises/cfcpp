/* cf-test
purpose = "An explicit cast to a fixed reference fixes the inner and outer calls."
clauses = ["temp.dep.candidate", "expr.static.cast"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class U> U &id(U &x) { return x; }
template<class T> int f(T &r) { return read(id(static_cast<N::R &>(r))); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f(r) == 42 ? 42 : 1;
}
