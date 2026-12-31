/* cf-test
purpose = "Allow a class tag to be imported after a function."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  int F(int);
  using lib::F;
  return 42;
}
