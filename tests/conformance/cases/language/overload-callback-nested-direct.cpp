/* cf-test
purpose = "Allow a converted callback argument in direct construction of another class."
clauses = ["class.conv.ctor", "over.match.ctor"]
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
  D d(f);
  return d.v;
}
