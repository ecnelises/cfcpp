/* cf-test
purpose = "Preserve ambiguity through elision of nested braces."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A {
  int x, y;
};
struct B {
  A a;
  int *p;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); } // cf-fail
