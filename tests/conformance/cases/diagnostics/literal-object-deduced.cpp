/* cf-test
purpose = "Apply the literal requirement after auto deduction."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
constexpr auto v = X{}; // cf-fail
int main() { return 42; }
