/* cf-test
purpose = "Exclude explicit constructors during implicit copy-initialization."
clauses = ["class.conv.ctor", "over.match.copy"]
mode = "diagnose"
code = "E.type.conversion"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  explicit C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  C c = f; // cf-fail
  return c.n;
}
