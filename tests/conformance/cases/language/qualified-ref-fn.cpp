/* cf-test
purpose = "Prefer an rvalue reference when a function decays to a temporary function pointer"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
int f(int (*const &)()) { return 1; }
int f(int (*&&)()) { return 42; }
int g() { return 0; }
int main() { return f(g); }
