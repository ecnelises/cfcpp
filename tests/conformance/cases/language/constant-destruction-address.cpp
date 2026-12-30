/* cf-test
purpose = "Form an address without reading the mutable member."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  mutable int n;
  constexpr ~X() {
    if (&n == nullptr)
      outside();
  }
};
constexpr X x{42};
int main() { return 42; }
