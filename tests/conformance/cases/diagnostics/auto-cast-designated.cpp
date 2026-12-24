/* cf-test
purpose = "Reject a designated initializer as an auto operand."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
int main() { return auto{.a = 42}; } // cf-fail
