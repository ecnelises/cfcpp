/* cf-test
purpose = "Ignore designation order while forming the viable candidate set."
clauses = ["over.ics.list","dcl.init.list"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A {
  int x, y;
};
struct B {
  int y, x;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({.x = 20, .y = 22}); } // cf-fail
