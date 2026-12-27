/* cf-test
purpose = "A copy made with auto in a default argument does not introduce another template parameter."
clauses = ["dcl.fct", "dcl.spec.auto", "dcl.fct.default", "expr.type.conv"]
mode = "run"
result = 42
years = [23, 26]
*/
int sum(auto x, int y = auto(2)) { return x + y; }
int main() { return sum(40); }
