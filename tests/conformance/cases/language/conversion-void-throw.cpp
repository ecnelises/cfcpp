/* cf-test
purpose = "Keep an unselected throw unevaluated opposite a void expression."
clauses = ["expr.type.conv", "expr.cond"]
mode = "run"
result = 42
*/
int main() {
  try {
    true ? void() : throw 3;
  } catch (...) {
    return 2;
  }
  return 42;
}
