/* cf-test
purpose = "Reject decltype auto as the conversion type."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
int main() { return decltype(auto)(42); } // cf-fail
