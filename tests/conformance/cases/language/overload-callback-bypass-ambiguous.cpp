/* cf-test
purpose = "Ignore an ambiguous callback constructor choice on the losing candidate."
clauses = ["over.ics.rank", "over.match.best"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(void (*)());
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C) { return 1; }
int g(int (*p)(int)) { return p(41); }
int main() { return g(f); }
