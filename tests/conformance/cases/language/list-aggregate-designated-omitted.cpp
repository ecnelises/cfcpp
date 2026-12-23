/* cf-test
purpose = "Retain default initializers of members omitted from a designated list."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x = 20;
  int y = 22;
};
struct B {
  int x;
  int *y;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({.y = 22}); }
