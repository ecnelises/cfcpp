/* cf-test
purpose = "Allow an explicit operator bool in logical negation."
clauses = ["over.match.oper", "expr.unary.op"]
mode = "run"
result = 42
*/
struct X {
  explicit operator bool() const { return false; }
};
int main() { return !X{} ? 42 : 0; }
