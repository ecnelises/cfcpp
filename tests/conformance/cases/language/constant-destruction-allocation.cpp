/* cf-test
purpose = "Permit a transient allocation released inside the destructor."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr ~X() {
    if (n) {
      auto p = new int(n);
      n = *p + 1;
      delete p;
    }
  }
};
constexpr X x{42};
int main() { return x.n; }
