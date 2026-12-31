/* cf-test
purpose = "Shift a value-initialized integer inside a conditional."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() { return (int()) >> 2 ? 0 : 42; }
