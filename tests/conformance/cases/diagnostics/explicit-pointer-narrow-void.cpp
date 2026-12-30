/* cf-test
purpose = "Reject functional truncation of a void pointer."
clauses = ["expr.cast", "expr.type.conv"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
void *p;
int main() {
  auto u = int(p); // cf-fail
  return 42;
}
