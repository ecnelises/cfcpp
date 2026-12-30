/* cf-test
purpose = "Prefer an ordinary converting constructor over an equally good template."
clauses = ["temp.deduct.call", "class.conv.ctor"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();

struct C {
  int n;
  C(int (*)(int)) : n(42) {}
  template<class T> C(T (*p)(T)) : n(0) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
