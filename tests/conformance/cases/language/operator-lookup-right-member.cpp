/* cf-test
purpose = "Prefer the member with the better right operand conversion."
clauses = ["over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct X {
  int operator+(int) const { return 42; }
};
int operator+(const X &, long) { return 1; }
int main() {
  X x;
  return x + 1;
}
