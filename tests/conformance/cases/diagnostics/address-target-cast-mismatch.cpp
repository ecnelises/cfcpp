/* cf-test
purpose = "A cast cannot select a function with an incompatible return type."
clauses = ["over.over","expr.static.cast"]
mode = "diagnose"
code = "E.overload.address"
*/
int f(int);
long f(long);
int main() {
  auto p = static_cast<unsigned (*)(int)>(&f); // cf-fail
  return 0;
}
