/* cf-test
purpose = "Read a complete array subobject in the destructor."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int a[2];
  constexpr ~X() {
    if (a[0] + a[1] != 42)
      outside();
  }
};
constexpr X x{{21, 21}};
int main() { return x.a[0] + x.a[1]; }
