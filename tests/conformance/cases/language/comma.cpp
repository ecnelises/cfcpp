/* cf-test
purpose = "The left operand of the built-in comma operator is sequenced before the right operand."
clauses = ["expr.comma"]
mode = "run"
result = 42
*/
int main() {
    int n = 40;
    return (++n, ++n);
}
