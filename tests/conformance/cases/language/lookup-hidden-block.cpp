/* cf-test
purpose = "Resolve a block-scope function declaration before class deduction."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct name {};
namespace N {
int name(int v) { return v; }
int f() {
  int name(int);
  return name(42);
}
} // namespace N
int main() { return N::f(); }
