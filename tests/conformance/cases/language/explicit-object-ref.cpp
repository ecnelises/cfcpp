/* cf-test
purpose = "Write through an lvalue reference to the calling object"
clauses = ["dcl.fct","expr.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  void add(this S &self, int n) { self.x += n; }
};
int main() {
  S s{40};
  s.add(2);
  return s.x;
}
