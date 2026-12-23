/* cf-test
purpose = "Permit omitted constructor arguments with defaults."
clauses = ["over.ics.list","over.match.viable"]
mode = "run"
result = 42
*/
struct A {
  A(int i, int j = 22) : n(i + j) {}
  int n;
};
struct B {
  B(int, int) {}
};
int f(A a) { return a.n; }
int f(B) { return 0; }
int main() { return f({20}); }
