/* cf-test
purpose = "A namespace qualifier identifies the declaration of a global object."
clauses = ["temp.dep.expr", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
namespace G {
N::R x;
}
template<class T> int f() { return read(G::x); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>() == 42 ? 42 : 1;
}
