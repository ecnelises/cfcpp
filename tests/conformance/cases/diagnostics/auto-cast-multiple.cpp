/* cf-test
purpose = "Reject multiple parenthesized expressions."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
int main() { return auto(40, 2); } // cf-fail
