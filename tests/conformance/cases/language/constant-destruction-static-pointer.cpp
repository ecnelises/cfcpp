/* cf-test
purpose = "Read an external constant through a pointer."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
void outside() {}
constexpr int a = 42;
struct X {
  const int *p;
  constexpr ~X() {
    if (*p != 42)
      outside();
  }
};
constexpr X x{&a};
int main() { return *x.p; }
