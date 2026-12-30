/* cf-test
purpose = "Ignore a deleted callback constructor on the losing candidate."
clauses = ["over.ics.rank", "over.match.best"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  C(int (*)(int)) = delete;
};
int g(C) { return 1; }
int g(int (*p)(int)) { return p(41); }
int main() { return g(f); }
