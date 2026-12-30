/* cf-test
purpose = "Reject a named static_cast from nullptr to an integer."
clauses = ["expr.reinterpret.cast", "expr.static.cast"]
mode = "diagnose"
code = "E.cast.static"
*/
using Word = unsigned long long;
int main() {
  auto u = static_cast<Word>(nullptr); // cf-fail
  return 42;
}
