/* cf-test
purpose = "Ignore the spelling when it is part of a scoped vendor token."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
[[vendor::indeterminate]] int n = 42;
int main() { return n; }
