/* cf-test
purpose = "Permit an explicit callback constructor in direct initialization."
clauses = ["class.conv.ctor", "over.match.ctor"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  explicit C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  C c(f);
  return c.n;
}
