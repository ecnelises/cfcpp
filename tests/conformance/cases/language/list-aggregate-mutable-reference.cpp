/* cf-test
purpose = "Check binding of a reference member to a list element."
clauses = ["over.ics.list","dcl.init.ref"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct B {
  int &x;
  int y;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); }
