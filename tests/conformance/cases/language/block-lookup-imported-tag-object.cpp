/* cf-test
purpose = "Hide an imported tag with an object."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  using lib::F;
  int F = 42;
  return 42;
}
