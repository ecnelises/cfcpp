/* cf-test
purpose = "Project a member from a parenthesized temporary."
clauses = ["expr.cast", "expr.ref"]
mode = "run"
result = 42
*/
struct F {
  int x = 42;
};
int main() { return (F()).x; }
