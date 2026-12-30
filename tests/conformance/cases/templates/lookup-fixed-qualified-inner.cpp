/* cf-test
purpose = "A namespace-qualified call returning a fixed reference preserves the outer overload set."
clauses = ["temp.dep.candidate", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
namespace G {
N::R &id(N::R &x) { return x; }
} // namespace G
template<class T> int f(N::R &r) { return read(G::id(r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>(r) == 42 ? 42 : 1;
}
