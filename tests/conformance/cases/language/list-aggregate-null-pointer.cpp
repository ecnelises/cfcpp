/* cf-test
purpose = "Use a pointer field for a null pointer literal."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct B {
  int x;
  int *p;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({20, nullptr}) + 42; }
