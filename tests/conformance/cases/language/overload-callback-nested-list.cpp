/* cf-test
purpose = "Convert the argument in direct-list-initialization of an outer class."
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
struct D {
  int v;
  D(C c) : v(c.n) {}
};
int main() {
  D d{f};
  return d.v;
}
