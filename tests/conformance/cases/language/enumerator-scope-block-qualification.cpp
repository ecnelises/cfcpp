/* cf-test
purpose = "Qualify an earlier block-scope enumerator through its own enum."
clauses = ["dcl.enum", "basic.scope.block"]
mode = "run"
result = 42
*/
namespace Q {
int test() {
  enum E : int { A = 40, B = E::A + 2 };
  return B;
}
} // namespace Q
int main() { return Q::test(); }
