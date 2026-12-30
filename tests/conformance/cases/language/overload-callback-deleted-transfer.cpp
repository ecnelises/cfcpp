/* cf-test
purpose = "Initialize the class parameter directly despite deleted copy and move constructors."
clauses = ["over.match.copy", "class.conv.ctor"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(const C &) = delete;
  C(C &&) = delete;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
