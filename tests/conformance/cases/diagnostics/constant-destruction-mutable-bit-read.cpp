/* cf-test
purpose = "Detect the selected mutable bits in a shared storage unit."
clauses = ["expr.const", "class.bit"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  mutable unsigned n : 3;
  unsigned k : 4;
  constexpr ~X() {
    if (n != 5) // cf-fail
      outside();
  }
};
constexpr X x{5, 2};
int main() { return 42; }
