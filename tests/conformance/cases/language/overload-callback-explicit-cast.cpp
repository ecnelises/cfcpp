/* cf-test
purpose = "Select an explicit callback constructor in a named cast."
clauses = ["class.conv.ctor", "expr.static.cast"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  explicit C(int (*p)(int)) : n(p(41)) {}
};

int main() { return static_cast<C>(&f).n; }
