/* cf-test
purpose = "Permit implicit value initialization for remaining elements."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x;
  int y;
};
struct B {
  int *x;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({42}); }
