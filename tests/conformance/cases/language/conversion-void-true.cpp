/* cf-test
purpose = "Skip side effects in a discarded alternate branch."
clauses = ["expr.type.conv", "expr.cond"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  true ? void() : void(++n);
  if (n)
    return 1;
  return 42;
}
