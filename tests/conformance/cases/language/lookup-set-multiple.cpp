/* cf-test
purpose = "Consider declarations from two directives in the same block."
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace a {
int pick(double) { return 1; }
} // namespace a
namespace b {
int pick(int) { return 42; }
} // namespace b
int main() {
  using namespace a;
  using namespace b;
  return pick(1);
}
