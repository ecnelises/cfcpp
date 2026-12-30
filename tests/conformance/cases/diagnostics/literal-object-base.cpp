/* cf-test
purpose = "Reject a nonliteral base subobject."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() {}
};
struct Y : X {};
constexpr Y v{}; // cf-fail
int main() { return 42; }
