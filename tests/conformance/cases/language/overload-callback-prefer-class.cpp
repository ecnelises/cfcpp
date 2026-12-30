/* cf-test
purpose = "Choose the class parameter when a competing pointer type matches no function."
clauses = ["over.ics.rank", "over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int g(double (*)(double)) { return 1; }
int main() { return g(f); }
