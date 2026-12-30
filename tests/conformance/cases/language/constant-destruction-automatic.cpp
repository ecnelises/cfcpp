/* cf-test
purpose = "Permit evaluation of a local object created inside the destructor."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    int m = n;
    int *p = &m;
    ++*p;
    if (*p != 43)
      outside();
  }
};
constexpr X x{42};
int main() { return x.n; }
