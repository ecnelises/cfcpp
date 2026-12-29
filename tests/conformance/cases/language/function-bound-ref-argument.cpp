/* cf-test
purpose = "Bind a reference parameter directly to a function specialization."
clauses = ["over.over", "dcl.init.ref"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
int g(int (&f)()) { return f(); }
int main() { return g(f); }
