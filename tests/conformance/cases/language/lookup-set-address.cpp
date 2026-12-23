/* cf-test
purpose = "Select an overloaded function by target type across using-directives."
clauses = ["namespace.udir", "basic.lookup.unqual", "over.over"]
mode = "run"
result = 42
*/
namespace x {
int test(double) { return 0; }
} // namespace x
namespace y {
int test(int x) { return x; }
} // namespace y
int main() {
  using namespace x;
  using namespace y;
  int (*f)(int) = &test;
  return f(42);
}
