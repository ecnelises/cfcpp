/* cf-test
purpose = "Keep subtraction and xor operations with a different register."
clauses = ["intro.execution", "expr.add", "expr.xor"]
mode = "run"
result = 42
*/
int f(int a, int b, int c) { return (a + b) - c; }
unsigned g(unsigned a, unsigned b, unsigned c) { return c ^ (b ^ a); }
int main() { return f(40, 3, 1) == 42 && g(40, 3, 1) == 42 ? 42 : 1; }
