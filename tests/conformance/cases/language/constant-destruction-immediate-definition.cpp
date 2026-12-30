/* cf-test
purpose = "Check the final object obtained from a consteval call."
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
constexpr X a = build(42);
int main() { return a.n; }
