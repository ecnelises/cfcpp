/* cf-test
purpose = "Allow a parenthesized parameter name in a function definition"
clauses = ["dcl.ambig.res","dcl.fct"]
mode = "run"
result = 42
hosted = false
*/
int f(int(x)) { return x + 2; }
int main() { return f(40); }
