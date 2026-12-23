/* cf-test
purpose = "Match designators to the member names of each candidate."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct B {
  int x, z;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({.x = 20, .y = 22}); }
