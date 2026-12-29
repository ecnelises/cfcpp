/* cf-test
purpose = "The class key selects a class with the same name as a function template."
clauses = ["basic.lookup.elab", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
struct M {
  int a;
};
template<class T> int M(T) { return 0; }
} // namespace N
int main() {
  struct N::M t{42};
  return t.a;
}
