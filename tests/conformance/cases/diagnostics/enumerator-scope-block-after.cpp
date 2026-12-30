/* cf-test
purpose = "Prevent a block-scope enumerator from escaping the function after definition."
clauses = ["dcl.enum", "basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace X {
int foo() {
  enum E : int { A = 40, B = E::A + 2 };
  return B;
}
} // namespace X
int main() { return X::B; } // cf-fail
