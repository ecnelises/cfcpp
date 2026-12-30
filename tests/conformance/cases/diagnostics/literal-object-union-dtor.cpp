/* cf-test
purpose = "Reject a union with an ordinary user-provided runtime destructor."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
union Y {
  X x;
  int n;
  ~Y() {}
};
constexpr Y v{.n = 42}; // cf-fail
int main() { return 42; }
