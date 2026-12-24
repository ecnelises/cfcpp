/* cf-test
purpose = "Allow a parameter annotation to be omitted on a subsequent declaration."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int f(int x [[indeterminate]]);
int f(int n) { return n; }
int main() { return f(42); }
