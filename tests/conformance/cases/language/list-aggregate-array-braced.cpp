/* cf-test
purpose = "Check the element count of an explicitly initialized array member."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x[2];
};
struct B {
  int x[1];
};
int f(A a) { return a.x[0] + a.x[1]; }
int f(B) { return 0; }
int main() { return f({{20, 22}}); }
