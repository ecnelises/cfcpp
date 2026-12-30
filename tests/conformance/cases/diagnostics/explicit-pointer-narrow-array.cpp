/* cf-test
purpose = "Reject narrowing after array decay."
clauses = ["expr.cast", "conv.array"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int a[2];
int main() {
  auto u = (short)a; // cf-fail
  return 42;
}
