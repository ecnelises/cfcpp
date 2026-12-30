/* cf-test
purpose = "Reject a write to a mutable bit-field."
clauses = ["expr.const", "class.bit"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct B {
  mutable unsigned x : 4;
  unsigned y : 4;
  constexpr ~B() { x = 1; } // cf-fail
};
constexpr B b{5, 6};
int main() { return 42; }
