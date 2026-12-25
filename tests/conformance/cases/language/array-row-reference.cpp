/* cf-test
purpose = "Bind a reference to the second row and decay it separately."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "run"
result = 42
*/
int main() {
  int a[2][2]{{1,40},{2,42}};
  int (&row)[2] = a[1];
  return *(row + 1);
}
