/* cf-test
purpose = "Discard a non-const member before selecting a viable free unary operator."
clauses = ["over.unary","over.match.oper"]
mode = "run"
result = 42
*/
struct X {
  int operator-() { return 1; }
};
int operator-(const X &) { return 42; }
int main() {
  const X x{};
  return -x;
}
