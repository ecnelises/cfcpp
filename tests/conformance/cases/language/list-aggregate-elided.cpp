/* cf-test
purpose = "Descend into an aggregate with elided braces before counting clauses."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct X {
  int i;
};
struct A {
  X x;
  int y;
};
struct B {
  X x;
};
int f(A a) { return a.x.i + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); }
