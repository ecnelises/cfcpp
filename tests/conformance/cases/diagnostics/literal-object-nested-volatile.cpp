/* cf-test
purpose = "Reject a volatile field nested inside a class member."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  struct Y {
    volatile int n = 42;
  };
  Y y;
};
constexpr X v{}; // cf-fail
int main() { return 42; }
