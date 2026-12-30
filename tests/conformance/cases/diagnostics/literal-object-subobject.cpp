/* cf-test
purpose = "Reject a nonliteral class member."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  struct Y {
    ~Y() {}
  } y;
};
constexpr X v{}; // cf-fail
int main() { return 42; }
