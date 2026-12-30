/* cf-test
purpose = "Keep a conditional expression on the range side of a colon."
clauses = ["stmt.pre", "stmt.ranged"]
mode = "run"
result = 42
*/
int main() {
  int a[2] = {20, 22}, b[2] = {0, 1};
  int n = 0;
  for (int v : true ? a : b)
    n += v;
  return n;
}
