/* cf-test
purpose = "Prefer a matching function reference over a class conversion."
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
int g(C) { return 1; }
int g(int (&p)(int)) { return p(41); }
int main() { return g(f); }
