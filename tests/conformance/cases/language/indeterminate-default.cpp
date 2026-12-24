/* cf-test
purpose = "Allow the attribute with a default argument."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int f(int n [[indeterminate]] = 42) { return n; }
int main() { return f(); }
