/* cf-test
purpose = "Distinguish a local unscoped enumerator from an enclosing namespace constant."
clauses = ["dcl.enum", "basic.scope.block"]
mode = "run"
result = 42
*/
namespace N {
constexpr int A = 40;
int run() {
  enum E : int { A = 2, B = N::A + A };
  return B;
}
} // namespace N
int main() { return N::run(); }
