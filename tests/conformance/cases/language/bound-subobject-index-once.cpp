/* cf-test
purpose = "Evaluate a subscript with side effects exactly once."
clauses = ["class.temporary", "expr.sub"]
mode = "run"
result = 42
*/
int calls = 0, destroyed = 0;
struct A {
  int n[3];
  ~A() { ++destroyed; }
};
int ix() { return ++calls; }
const int &r = A{{21, 42, 3}}.n[ix()];
int main() { return calls == 1 && !destroyed ? r : 1; }
