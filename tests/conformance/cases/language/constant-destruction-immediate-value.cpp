/* cf-test
purpose = "Keep immediate invocation separate from destruction of a runtime object."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside();
  }
};
consteval X build(int n) { return X{n}; }
X a = build(41);
int main() { return a.n + 1; }
