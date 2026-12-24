/* cf-test
purpose = "Reject empty parentheses in a placeholder conversion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
int main() { return auto(); } // cf-fail
