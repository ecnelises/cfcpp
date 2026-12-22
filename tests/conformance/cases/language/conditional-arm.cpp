/* cf-test
purpose = "The conditional expression selects exactly one operand and preserves a shared lvalue category."
clauses = ["expr.cond"]
mode = "run"
result = 42
*/
int main() {
    int a = 1, b = 2;
    (a < b ? a : b) = 40;
    return a + b;
}
