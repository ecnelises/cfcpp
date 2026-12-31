/* cf-test
purpose = "Measure a parenthesized expression in a sizeof operand."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct F {
  int x = 42;
};
int main() { return sizeof((F())) == sizeof(F) ? 42 : 1; }
