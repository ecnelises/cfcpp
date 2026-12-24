/* cf-test
purpose = "Truncate negative quotients toward zero for signed power of two divisors."
clauses = ["intro.execution", "expr.mul"]
mode = "run"
result = 42
*/
int f(int n) { return n / 8 * 100 + n % 8; }
int main() { return f(-57) == -701 && f(-7) == -7 && f(69) == 805 ? 42 : 1; }
