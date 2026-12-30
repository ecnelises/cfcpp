/* cf-test
purpose = "Extend the lifetime of an indirectly bound callback temporary."
clauses = ["dcl.init.ref", "class.temporary"]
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
  const C &c = f;
  return c.n;
}
