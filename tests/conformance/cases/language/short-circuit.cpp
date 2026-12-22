/* cf-test
purpose = "Built-in logical operators suppress evaluation of the right operand when the left decides the result."
clauses = ["expr.log.and","expr.log.or"]
mode = "run"
result = 0
*/
int main() {
    int n = 0;
    if (false && ++n) return 2;
    if (true || ++n) return n;
    return 3;
}
