/* cf-test
purpose = "Negate the result of a conversion function."
clauses = ["over.built", "expr.unary.op"]
mode = "run"
result = 42
*/
struct C {
  operator int() const { return -42; }
};
int main() { return -C{}; }
