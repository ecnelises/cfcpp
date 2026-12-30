/* cf-test
purpose = "Reject binding to the past-the-end subscript as a constant reference."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int a[] = {2, 3};
constexpr const int &r = a[2]; // cf-fail
int main() { return 0; }
