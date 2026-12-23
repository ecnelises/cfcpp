/* cf-test
purpose = "Prioritize a block using-declaration for a function."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct name {};
namespace N {
int name(int v) { return v; }
} // namespace N
int main() {
  using N::name;
  return name(42);
}
