/* cf-test
purpose = "Read a constant object through a reference member."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
void outside() {}
constexpr int a = 42;
struct X {
  const int &r;
  constexpr ~X() {
    if (r != 42)
      outside();
  }
};
constexpr X x{a};
int main() { return x.r; }
