/* cf-test
purpose = "A named integer zero is not a null pointer constant."
clauses = ["expr.reinterpret.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
const int x = 0;
int main() {
  auto a = (decltype(nullptr))x; // cf-fail
  return 42;
}
