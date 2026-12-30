/* cf-test
purpose = "Check all elements even when destruction uses an iteration loop."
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
constexpr X row[20] = {{42}};
int main() { return 42; }
