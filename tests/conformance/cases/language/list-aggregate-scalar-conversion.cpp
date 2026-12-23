/* cf-test
purpose = "Check a scalar to pointer conversion after matching the first element."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct B {
  int x;
  const char *p;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); }
