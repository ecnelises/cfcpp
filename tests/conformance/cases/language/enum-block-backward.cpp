/* cf-test
purpose = "Resolve an ordinary backward jump."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  int x = 40;
again:
  if (++x < 42)
    goto again;
  return x;
}
