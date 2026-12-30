/* cf-test
purpose = "Follow a chain of fixed calls returning references."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R &id(N::R &x) { return x; }
template<class T> int f(N::R &r) { return read(id(id(r))); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>(r) == 42 ? 42 : 1;
}
