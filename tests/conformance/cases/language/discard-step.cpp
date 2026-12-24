/* cf-test
purpose = "Discard the result of a for-loop iteration expression while advancing the subscript."
clauses = ["expr.context", "stmt.for"]
mode = "run"
result = 42
*/
constexpr int test() {
  int x[2];
  int i = 0;
  for (; i != 2; x[i++]) {
  }
  return 40 + i;
}
static_assert(test() == 42);
int main() { return test(); }
