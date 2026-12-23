/* cf-test
purpose = "Discard an aggregate with fewer elements than the braced argument."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct B {
  int x;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({20, 22}); }
