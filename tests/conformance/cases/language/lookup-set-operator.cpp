/* cf-test
purpose = "Merge namespace operator candidates before argument-dependent lookup."
clauses = ["namespace.udir", "basic.lookup.unqual", "over.match.oper"]
mode = "run"
result = 42
*/
struct S {};
namespace x {
int operator+(S, long) { return 0; }
} // namespace x
namespace y {
int operator+(S, int) { return 42; }
} // namespace y
int main() {
  using namespace x;
  using namespace y;
  return S{} + 2;
}
