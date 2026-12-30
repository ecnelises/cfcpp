/* cf-test
purpose = "Introduce a scoped enum in a block that hides a class tag."
clauses = ["dcl.enum", "basic.scope.block"]
mode = "run"
result = 42
*/
struct E {};
int main() {
  enum class E;
  enum class E { v = 42 };
  return int(E::v);
}
