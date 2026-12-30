/* cf-test
purpose = "Diagnose destruction of a nested array element."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside(); // cf-fail
  }
};
constexpr X grid[2][2] = {{{42}, {42}}, {{1}, {42}}};
int main() { return 42; }
