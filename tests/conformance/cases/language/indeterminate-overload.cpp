/* cf-test
purpose = "Match the attribute with an overload by parameter type."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int f(int);
int f(long x [[indeterminate]]) { return int(x); }
int main() { return f(42L); }
