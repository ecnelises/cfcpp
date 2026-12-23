/* cf-test
purpose = "Include a direct base among the elements of an aggregate."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct X {
  int i;
};
struct A : X {
  int y;
};
struct B {
  int x;
};
int f(A a) { return a.i + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); }
