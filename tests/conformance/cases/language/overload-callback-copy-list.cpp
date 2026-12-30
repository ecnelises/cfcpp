/* cf-test
purpose = "Initialize a class from a braced overloaded function."
clauses = ["class.conv.ctor", "over.match.list"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  C c = {f};
  return c.n;
}
