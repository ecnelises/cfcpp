/* cf-test
purpose = "Reject an omitted reference when empty braces initialize an aggregate."
clauses = ["over.ics.list","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct A {
  int x = 20, y = 22;
};
struct B {
  int &x;
};
int f(A a) { return a.x + a.y; }
int f(B) { return 0; }
int main() { return f({}); }
