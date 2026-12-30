/* cf-test
purpose = "A reference to an array of unknown bound is not a usable range."
clauses = ["stmt.ranged", "dcl.array"]
mode = "diagnose"
code = "E.type.incomplete"
*/
int f(int (&a)[]) {
  int s = 0;
  for (auto &x : a) // cf-fail
    s += x;
  return s;
}
int main() {
  int a[2] = {20, 22};
  return f(a);
}
