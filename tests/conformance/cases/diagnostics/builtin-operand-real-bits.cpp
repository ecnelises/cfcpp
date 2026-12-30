/* cf-test
purpose = "Complement requires an integral or unscoped enumeration operand."
clauses = ["over.built", "expr.unary.op"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  operator double() const { return 1; }
};
int main() { return ~C{}; } // cf-fail
