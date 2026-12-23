/* cf-test
purpose = "Prefer the non-member with the better right operand conversion."
clauses = ["over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct X {
  int operator+(long) const { return 1; }
};
int operator+(const X &, int) { return 42; }
int main() {
  X x;
  return x + 1;
}
