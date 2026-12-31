/* cf-test
purpose = "Allow a function to hide an imported class tag."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  using lib::F;
  int F(int);
  return 42;
}
