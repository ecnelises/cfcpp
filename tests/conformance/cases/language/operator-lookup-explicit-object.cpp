/* cf-test
purpose = "Compare explicit object parameters with ADL non-member operands."
clauses = ["over.match.oper","dcl.fct"]
mode = "run"
result = 42
years = [23,26]
*/
struct X {
  int operator+(this const X &self, int) { return 1; }
  friend int operator+(X &, int) { return 42; }
};
int main() {
  X x;
  return x + 1;
}
