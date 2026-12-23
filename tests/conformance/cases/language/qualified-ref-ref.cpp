/* cf-test
purpose = "Prefer a function lvalue reference when there is no pointer conversion"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
int f(int (&&g)()) { return 1; }
int f(int (&g)()) { return 42; }
int g() { return 0; }
int main() { return f(g); }
