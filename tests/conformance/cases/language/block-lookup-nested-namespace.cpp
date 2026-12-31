/* cf-test
purpose = "Limit the namespace alias conflict to its own scope."
clauses = ["basic.scope.block"]
mode = "run"
result = 42
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  namespace F = lib;
  {
    int F(int);
  }
  return 42;
}
