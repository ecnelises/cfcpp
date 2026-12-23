/* cf-test
purpose = "Keep array bounds when applying pointer arithmetic to unknown bindings."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
constexpr int f(int (&a)[2]) { return (a + 3) - a; } // cf-fail
void g(int (&a)[2]) { static_assert(f(a) == 3); } // cf-call
int main() { return 42; }
