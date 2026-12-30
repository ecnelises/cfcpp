/* cf-test
purpose = "Reject a reference just past a row of a multidimensional array."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int x[][2] = {{1, 2}, {3, 4}};
constexpr const int &invalid = x[0][2]; // cf-fail
int main() { return 0; }
