/* cf-test
purpose = "Reject a selected explicit callback constructor in copy-list-initialization."
clauses = ["class.conv.ctor", "over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  explicit C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  C c = {f}; // cf-fail
  return c.n;
}
