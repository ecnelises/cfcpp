/* cf-test
purpose = "Diagnose a nonliteral constexpr static data member."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
struct Holder {
  static constexpr X x{}; // cf-fail
};
int main() { return Holder::x.n; }
