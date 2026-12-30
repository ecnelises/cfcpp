/* cf-test
purpose = "A deduced function template call with fixed arguments has a fixed result type."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> T &id(T &x) { return x; }
template<class T> int f(N::R &r) { return read(id(r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>(r) == 42 ? 42 : 1;
}
