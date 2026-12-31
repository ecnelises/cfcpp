/* cf-test
purpose = "Allow hiding of an imported tag in a nested block."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  using lib::F;
  {
    int F(int);
  }
  return 42;
}
