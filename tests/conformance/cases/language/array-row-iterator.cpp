/* cf-test
purpose = "Iterate over rows using a pointer to an array."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "run"
result = 42
*/
int main() {
  int a[2][2]{{1,40},{2,42}};
  auto row = &a[0];
  return row[0][1] + row[1][0];
}
