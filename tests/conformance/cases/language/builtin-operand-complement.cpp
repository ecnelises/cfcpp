/* cf-test
purpose = "Complement an unsigned value supplied by a class."
clauses = ["over.built", "expr.unary.op"]
mode = "run"
result = 42
*/
struct C {
  operator unsigned() const { return ~42u; }
};
int main() { return ~C{}; }
