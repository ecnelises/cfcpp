/* cf-test
purpose = "Reject a cv-qualified placeholder conversion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
int main() { return const auto(42); } // cf-fail
