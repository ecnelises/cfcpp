/* cf-test
purpose = "A pointer one past a row remains a legal subtraction operand."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "run"
result = 42
*/
int main() {
  int a[2][2]{{1,40},{2,42}};
  int* p = a[0];
  int* last = p + 2;
  return last - p + last[-1];
}
