/* cf-test
purpose = "Reject an explicit arithmetic conversion in unary plus."
clauses = ["over.built", "class.conv.fct"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  explicit operator int() const { return 42; }
};
int main() { return +C{}; } // cf-fail
