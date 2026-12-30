/* cf-test
purpose = "The right operand can make built-in conjunction better."
clauses = ["over.match.oper", "expr.log.and"]
mode = "run"
result = 42
*/
struct D {};
int operator&&(D, long) { return 0; }
struct X {
  operator D() const { return {}; }
  explicit operator bool() const { return true; }
};
int main() { return X{} && true ? 42 : 0; }
