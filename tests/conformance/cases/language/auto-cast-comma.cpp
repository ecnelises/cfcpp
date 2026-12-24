/* cf-test
purpose = "Deduce from one parenthesized comma expression and evaluate it once."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
int main() {
  int i = 0;
  int n = auto((++i, 40));
  return n + auto(++i);
}
