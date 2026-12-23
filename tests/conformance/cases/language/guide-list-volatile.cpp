/* cf-test
purpose = "Discard const volatile references that cannot bind a temporary list."
clauses = ["over.ics.list","dcl.init.ref"]
mode = "run"
result = 42
*/
#include <initializer_list>
int f(const volatile std::initializer_list<int> &) { return 1; }
int f(int a) { return a; }
int main() { return f({42}); }
