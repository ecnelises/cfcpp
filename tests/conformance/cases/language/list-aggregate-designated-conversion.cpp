/* cf-test
purpose = "Test conversion of each designated member initializer."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct B {
  int x;
  int *y;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({.x = 20, .y = 22}); }
