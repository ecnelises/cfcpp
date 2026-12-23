/* cf-test
purpose = "Bind an overload set to a reference to a non-void function."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
int f(int n) { return n + 2; }
int f(long n) { return 1; }
struct A {
  int operator<<(int (&g)(int)) { return g(40); }
};
int main() { return A{} << f; }
