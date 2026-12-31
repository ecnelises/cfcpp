/* cf-test
purpose = "A second local declaration conflicts with the attributed one."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T n = arg;
  T n = arg; // cf-fail
  return n;
}
int main() { return f(42); }
