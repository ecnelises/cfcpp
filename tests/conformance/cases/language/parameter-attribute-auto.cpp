/* cf-test
purpose = "Deduce an abbreviated template with an annotated parameter."
clauses = ["temp.deduct.call", "dcl.attr.indet"]
mode = "run"
result = 42
years = [26]
*/
int f(auto x [[indeterminate]]) { return x; }
int main() { return f(42); }
