/* cf-test
purpose = "Convert an object to int for unary plus."
clauses = ["over.built", "expr.unary.op"]
mode = "run"
result = 42
*/
struct C {
  operator int() const { return 42; }
};
int main() { return +C{}; }
