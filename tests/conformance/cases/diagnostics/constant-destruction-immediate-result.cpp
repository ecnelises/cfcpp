/* cf-test
purpose = "Diagnose an invalid destructor after an immediate function returns an object."
clauses = ["dcl.constexpr", "expr.const"]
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
consteval X build(int n) { return X{n}; }
constexpr X a = build(41);
int main() { return 42; }
