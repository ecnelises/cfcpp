/* cf-test
purpose = "Retain a thrown exception from an otherwise discarded product."
clauses = ["intro.execution", "expr.mul", "except.throw"]
mode = "run"
result = 42
*/
int fail() { throw 42; }
int main() {
  try {
    return 0 * fail();
  } catch (int v) {
    return v;
  }
}
