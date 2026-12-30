/* cf-test
purpose = "Bind a local rvalue reference to the selected class temporary."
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
  C &&c = f;
  return c.n;
}
