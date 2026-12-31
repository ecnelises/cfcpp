/* cf-test
purpose = "Evaluate the selected nonempty conversion exactly once."
clauses = ["expr.type.conv", "expr.cond"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  false ? void() : void(++n);
  if (n != 1)
    return 1;
  return 42;
}
