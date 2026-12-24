/* cf-test
purpose = "Reject auto as the destination of a static cast."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.conversion"
years = [23, 26]
*/
int main() { return static_cast<auto>(42); } // cf-fail
