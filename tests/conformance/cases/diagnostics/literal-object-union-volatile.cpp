/* cf-test
purpose = "Require a nonvolatile literal variant for a nonempty aggregate union."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.constexpr"
*/
union Y {
  volatile int n;
  volatile long k;
};
constexpr Y v{42}; // cf-fail
int main() { return 42; }
