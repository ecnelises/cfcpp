/* cf-test
purpose = "Negating a literal zero does not produce an integer literal."
clauses = ["expr.reinterpret.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int main() {
  auto a = (decltype(nullptr))(-0); // cf-fail
  return 42;
}
