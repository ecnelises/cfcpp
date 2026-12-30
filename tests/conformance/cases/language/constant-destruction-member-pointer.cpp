/* cf-test
purpose = "Preserve a pointer into a member while exporting its original value."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int n = 42;
  int *p = &n;
  constexpr ~X() {
    if (p != &n || *p != 42)
      outside();
    *p = 7;
  }
};
constexpr X x{};
int main() { return *x.p; }
