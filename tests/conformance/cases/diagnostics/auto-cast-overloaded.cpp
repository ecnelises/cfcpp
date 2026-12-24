/* cf-test
purpose = "Reject deduction from an overload set."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
int f(int n) { return n; }
double f(double n) { return n; }
int main() { return auto(f)(42); } // cf-fail
