/* cf-test
purpose = "Follow transitive directives through namespaces containing other overloads."
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace x {
int pick(int) { return 42; }
} // namespace x
namespace y {
using namespace x;
int pick(double) { return 0; }
} // namespace y
namespace z {
using namespace y;
}
int main() {
  using namespace z;
  return pick(2);
}
