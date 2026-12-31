/* cf-test
purpose = "Retain the type-id interpretation for a nonempty grouped operand."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct F {
  int operator()() const { return 42; }
  int operator()(int i) const { return i; }
};
int main() { return (F())(42); } // cf-fail
