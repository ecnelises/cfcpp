/* cf-test
purpose = "The left operand can make built-in disjunction better."
clauses = ["over.match.oper", "expr.log.or"]
mode = "run"
result = 42
*/
struct D {};
int operator||(long, D) { return 0; }
struct X {
  operator D() const { return {}; }
  explicit operator bool() const { return true; }
};
int main() { return false || X{} ? 42 : 0; }
