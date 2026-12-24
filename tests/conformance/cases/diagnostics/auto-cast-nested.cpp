/* cf-test
purpose = "Reject a braced initializer in parentheses."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
int main() { return auto({42}); } // cf-fail
