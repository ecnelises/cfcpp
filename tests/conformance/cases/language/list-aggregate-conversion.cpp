/* cf-test
purpose = "Permit a user-defined conversion to an aggregate member."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct X {
  int i;
  X(int n) : i(n) {}
};
struct A {
  X x;
  int y;
};
struct B {
  int *x;
};
int f(A a) { return a.x.i + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); }
