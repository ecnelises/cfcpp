/* cf-test
purpose = "Accept a consistent parameter attribute on all declarations."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int f([[indeterminate]] int);
int f(int x [[indeterminate]]) { return x; }
int main() { return f(42); }
