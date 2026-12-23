/* cf-test
purpose = "Discard nonconst list lvalue references before selecting a scalar overload."
clauses = ["over.ics.list","dcl.init.ref"]
mode = "run"
result = 42
*/
#include <initializer_list>
int f(std::initializer_list<int> &) { return 1; }
int f(int a) { return a; }
int main() { return f({42}); }
