/* cf-test
purpose = "Convert nullptr_t for object and function handlers while keeping an integer zero distinct."
clauses = ["except.handle", "conv.ptr", "except.throw"]
mode = "run"
result = 42
*/
int main() {
  int score = 0;
  try {
    throw nullptr;
  } catch (int *&) {
    return 1;
  } catch (int *const &p) {
    if (!p)
      score += 10;
  }
  try {
    throw nullptr;
  } catch (int (*p)()) {
    if (!p)
      score += 11;
  }
  try {
    throw 0;
  } catch (int *) {
    return 2;
  } catch (int n) {
    score += 21 + n;
  }
  return score;
}
