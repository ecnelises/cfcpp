/* cf-test
purpose = "Keep candidates viable when the final member has a default initializer."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A {
  int x, y;
};
struct B {
  int x;
  int y;
  int z = 1;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); } // cf-fail
