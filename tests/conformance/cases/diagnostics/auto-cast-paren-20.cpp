/* cf-test
purpose = "Require C++23 for auto with parentheses."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.version"
years = [20]
*/
int main() { return auto(42); } // cf-fail
