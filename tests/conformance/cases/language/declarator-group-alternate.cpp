/* cf-test
purpose = "Accept a parenthesized conversion at the end of the alternate branch."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() { return true ? 42 : (int()); }
