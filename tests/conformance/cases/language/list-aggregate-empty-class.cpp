/* cf-test
purpose = "Reject excess initializers for a class without elements."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct B {};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); }
