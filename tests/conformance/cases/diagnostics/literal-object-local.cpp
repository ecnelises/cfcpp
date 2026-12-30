/* cf-test
purpose = "Reject a nonliteral constexpr variable in a non-constexpr function."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
int f() {
  struct X {
    int n = 42;
    ~X() {}
  };
  constexpr X x{}; // cf-fail
  return x.n;
}
constexpr int v = 42;
int main() { return f(); }
