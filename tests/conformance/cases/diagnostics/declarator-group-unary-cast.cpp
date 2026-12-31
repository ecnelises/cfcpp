/* cf-test
purpose = "Prefer a cast to a function type when unary plus can begin its operand."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() { return (int()) + 42; } // cf-fail
